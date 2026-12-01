#include "app/grpc_editor_auth.h"

#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/wupdlock.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <mutex>
#include <thread>

#include "app/http_editor_inherit.h"
#include "app/http_editor_widgets.h"
#include "core/oauth2.h"

namespace watt::app {

using http_editor::CheckButton;
using http_editor::ChoiceButton;
using http_editor::FlatButton;
using http_editor::Theme;

namespace {

const char* grant_name(OAuth2Config::Grant g) {
  switch (g) {
    case OAuth2Config::Grant::Password: return "password";
    case OAuth2Config::Grant::AuthorizationCode: return "authorization code";
    default: return "client credentials";
  }
}

long long unix_now() {
  return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

}  // namespace

std::string grpc_inherit_note(const EffectiveSettings& eff) {
  const http_editor::InheritView v = http_editor::make_inherit_view(eff);
  if (const char* no = grpc_auth_unsupported(static_cast<int>(eff.auth.type)); *no)
    return std::string(no) + " from " + v.source +
           " answers HTTP challenges or signs the HTTP request: it is not used for gRPC, so the call goes "
           "without auth. Set OAuth 2.0 here, or an authorization row on the Metadata tab.";
  if (eff.auth.type == HttpAuth::Type::OAuth2) {
    const OAuth2Config& o = eff.auth.oauth2;
    std::string s = "OAuth 2.0 from " + v.source + ": " + grant_name(o.grant);
    if (!o.token_url.empty()) s += ", " + o.token_url;
    s += ". The token is sent as authorization metadata.";
    return s;
  }
  if (v.source.empty() || v.type == "No auth")
    return "No folder above this request sets auth, and neither does the collection: the call goes without auth.";
  std::string s = v.summary();
  if (v.type == "Basic auth") s += ". Sent as authorization metadata.";
  else s += ". Sent as metadata.";
  return s;
}

int grpc_auth_choice(const HttpAuth& a) {
  switch (a.type) {
    case HttpAuth::Type::Inherit: return 0;
    case HttpAuth::Type::OAuth2: return 2;
    default: return 1;
  }
}

struct GrpcAuthPanel::Alive {
  std::mutex m;
  GrpcAuthPanel* p = nullptr;
};

GrpcAuthPanel::GrpcAuthPanel(wxWindow* parent) : wxPanel(parent), alive_(std::make_shared<Alive>()) {
  alive_->p = this;
  build();
}

GrpcAuthPanel::~GrpcAuthPanel() {
  timer_.Stop();
  std::lock_guard lk(alive_->m);
  alive_->p = nullptr;
}

void GrpcAuthPanel::row(const char* label, wxWindow* field, std::vector<wxWindow*>* rows) {
  auto* l = new wxStaticText(oauth_, wxID_ANY, label);
  l->SetForegroundColour(Theme::get().fg);
  grid_->Add(l, 0, wxALIGN_CENTER_VERTICAL);
  // Text fields take the width; pickers and check boxes keep their own (as on the HTTP Auth tab).
  const bool text = dynamic_cast<wxTextCtrl*>(field) != nullptr;
  grid_->Add(field, text ? 1 : 0, text ? wxEXPAND : 0);
  if (rows) {
    rows->push_back(l);
    rows->push_back(field);
  }
}

wxTextCtrl* GrpcAuthPanel::text(const char* label, const char* hint, std::string* value, bool secret,
                                std::vector<wxWindow*>* rows) {
  const Theme& t = Theme::get();
  auto* f = new wxTextCtrl(oauth_, wxID_ANY, "", wxDefaultPosition, wxDefaultSize,
                           wxBORDER_SIMPLE | (secret ? wxTE_PASSWORD : 0));
  f->SetBackgroundColour(t.field);
  f->SetForegroundColour(t.fg);
  f->SetHint(hint);
  f->SetMinSize(wxSize(FromDIP(380), -1));
  f->Bind(wxEVT_TEXT, [this, f, value](wxCommandEvent&) {
    if (loading_) return;
    *value = f->GetValue().utf8_string();
    last_error_.clear();
    edited();
  });
  row(label, f, rows);
  return f;
}

void GrpcAuthPanel::build() {
  const Theme& t = Theme::get();
  SetBackgroundColour(t.bg);
  auto* top = new wxBoxSizer(wxVERTICAL);
  auto* head = new wxBoxSizer(wxHORIZONTAL);
  auto* al = new wxStaticText(this, wxID_ANY, "Type");
  al->SetForegroundColour(t.dim);
  type_ = new ChoiceButton(this, {"Inherit from parent", "No auth", "OAuth 2.0"});
  type_->SetToolTip("Inherit: the auth of the nearest folder that sets one, else the collection's");
  head->Add(al, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(10));
  head->Add(type_, 0, wxALIGN_CENTER_VERTICAL);
  top->Add(head, 0, wxTOP, FromDIP(8));
  hint_ = new wxStaticText(this, wxID_ANY, "");
  hint_->SetForegroundColour(t.dim);
  top->Add(hint_, 0, wxEXPAND | wxTOP, FromDIP(8));

  oauth_ = new wxPanel(this);
  oauth_->SetBackgroundColour(t.bg);
  auto* os = new wxBoxSizer(wxVERTICAL);
  grid_ = new wxFlexGridSizer(2, FromDIP(6), FromDIP(10));
  grid_->AddGrowableCol(1, 1);
  OAuth2Config& o = auth_.oauth2;
  grant_ = new ChoiceButton(oauth_, {"Client credentials", "Password", "Authorization code (browser)"});
  row("Grant", grant_, nullptr);
  token_url_ = text("Token URL", "https://auth.example.com/oauth/token", &o.token_url);
  auth_url_ = text("Auth URL", "https://auth.example.com/authorize", &o.auth_url, false, &code_rows_);
  redirect_ = text("Redirect URI", "empty: http://127.0.0.1:<any free port>/callback", &o.redirect_uri, false, &code_rows_);
  redirect_->SetToolTip("Register this exact URI with the provider. It must be http:// on 127.0.0.1, localhost or "
                        "[::1]; give a fixed port (http://127.0.0.1:8765/callback) when the provider needs an exact "
                        "match. Empty: a free port on 127.0.0.1 each time.");
  redirect_err_ = new wxStaticText(oauth_, wxID_ANY, "");
  redirect_err_->SetForegroundColour(t.js_error);
  row("", redirect_err_, &redirect_err_rows_);
  pkce_ = new CheckButton(oauth_, "Use PKCE (S256 code challenge)");
  pkce_->SetToolTip("Send a code_challenge with the sign-in and its verifier with the code (RFC 7636). Turn off only "
                    "for a server that rejects it.");
  row("", pkce_, &code_rows_);
  client_id_ = text("Client ID", "{{client_id}}", &o.client_id);
  secret_ = text("Client secret", "{{client_secret}}", &o.client_secret, true);
  user_ = text("Username", "{{username}}", &o.username, false, &password_rows_);
  pass_ = text("Password", "{{password}}", &o.password, true, &password_rows_);
  scope_ = text("Scope", "read write (optional)", &o.scope);
  audience_ = text("Audience", "optional (Auth0 and others)", &o.audience);
  client_auth_ = new ChoiceButton(oauth_, {"Basic auth header", "In the request body"});
  row("Client auth", client_auth_, nullptr);
  prefix_ = text("Token prefix", "Bearer", &o.header_prefix);
  prefix_->SetToolTip("Sent as  authorization: <prefix> <token>");
  refresh_ = new CheckButton(oauth_, "Refresh with the refresh token when the access token expired");
  row("", refresh_, nullptr);
  os->Add(grid_, 0, wxEXPAND);
  oauth_->SetSizer(os);
  top->Add(oauth_, 0, wxEXPAND | wxTOP, FromDIP(10));

  // Token buttons and state: an own OAuth 2.0 or an inherited one.
  auto* br = new wxBoxSizer(wxHORIZONTAL);
  get_ = new FlatButton(this, "Get new token", FlatButton::Style::Primary);
  get_->SetToolTip("Fetch a new access token now (a worker thread; the authorization code grant opens your browser)");
  clear_ = new FlatButton(this, "Clear token", FlatButton::Style::Subtle);
  clear_->SetToolTip("Forget the cached token of this request");
  br->Add(get_, 0, wxALIGN_CENTER_VERTICAL);
  br->Add(clear_, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(8));
  top->Add(br, 0, wxTOP, FromDIP(12));
  status_ = new wxStaticText(this, wxID_ANY, "");
  status_->SetForegroundColour(t.dim);
  top->Add(status_, 0, wxEXPAND | wxTOP, FromDIP(6));
  SetSizer(top);

  type_->on_select = [this](int i) {
    const HttpAuth::Type ty = i == 0 ? HttpAuth::Type::Inherit : i == 2 ? HttpAuth::Type::OAuth2 : HttpAuth::Type::None;
    if (auth_.type == ty) return;
    auth_.type = ty;
    last_error_.clear();
    edited();
    refresh();
  };
  grant_->on_select = [this](int i) {
    auth_.oauth2.grant = static_cast<OAuth2Config::Grant>(std::clamp(i, 0, 2));
    last_error_.clear();
    edited();
    show_rows();
  };
  client_auth_->on_select = [this](int i) {
    auth_.oauth2.client_auth = i == 1 ? OAuth2Config::ClientAuth::Body : OAuth2Config::ClientAuth::BasicHeader;
    edited();
  };
  pkce_->on_change = [this] {
    auth_.oauth2.pkce = pkce_->value();
    edited();
  };
  refresh_->on_change = [this] {
    auth_.oauth2.auto_refresh = refresh_->value();
    edited();
  };
  get_->on_click = [this] { get_token(); };
  clear_->on_click = [this] {
    const Workspace* ws = workspace ? workspace() : nullptr;
    if (ws && request) oauth2_forget(*ws, request());
    last_error_.clear();
    update_status();
  };
  timer_.SetOwner(this);
  Bind(wxEVT_TIMER, [this](wxTimerEvent&) {
    if (IsShownOnScreen()) update_status();
  });
  timer_.Start(15000);
  // The texts wrap to the page width (never cut).
  Bind(wxEVT_SIZE, [this](wxSizeEvent& e) {
    e.Skip();
    const int w = std::max(FromDIP(300), e.GetSize().x - FromDIP(16));
    if (w == wrap_) return;
    wrap_ = w;
    CallAfter([this] {
      for (wxStaticText* s : {hint_, status_}) {
        wxString raw = s->GetLabel();
        raw.Replace("\n", " ");
        s->SetLabel(raw);
        s->Wrap(wrap_);
      }
      Layout();
    });
  });
  set(auth_);
}

void GrpcAuthPanel::set(const HttpAuth& a) {
  loading_ = true;
  auth_ = a;
  const OAuth2Config& o = auth_.oauth2;
  type_->set_selection(grpc_auth_choice(auth_));
  grant_->set_selection(static_cast<int>(o.grant));
  client_auth_->set_selection(static_cast<int>(o.client_auth));
  for (auto [f, v] : {std::pair{token_url_, &o.token_url}, {auth_url_, &o.auth_url}, {redirect_, &o.redirect_uri},
                      {client_id_, &o.client_id}, {secret_, &o.client_secret}, {user_, &o.username},
                      {pass_, &o.password}, {scope_, &o.scope}, {audience_, &o.audience}, {prefix_, &o.header_prefix}})
    f->ChangeValue(wxString::FromUTF8(*v));
  pkce_->set_value(o.pkce);
  refresh_->set_value(o.auto_refresh);
  last_error_.clear();
  loading_ = false;
  refresh();
}

void GrpcAuthPanel::edited() {
  if (loading_) return;
  show_rows();
  update_status();
  if (on_change) on_change();
}

// The type's explanation (Inherit: what applies from above) and which rows show.
void GrpcAuthPanel::refresh() {
  const Workspace* ws = workspace ? workspace() : nullptr;
  std::string hint;
  switch (auth_.type) {
    case HttpAuth::Type::Inherit:
      if (!ws) {
        hint = "Reading the folder settings\xE2\x80\xA6";
      } else {
        SavedRequest r = request ? request() : SavedRequest{};
        r.auth.type = HttpAuth::Type::Inherit;
        hint = "Inherit: " + grpc_inherit_note(ws->effective_settings(r));
      }
      break;
    case HttpAuth::Type::OAuth2:
      hint = "OAuth 2.0: the access token is fetched off the UI thread, cached in memory per workspace and "
             "environment (never written to disk), refreshed when it expires, and sent as  authorization: Bearer "
             "<token>  metadata on the call and its reflection. Put secrets in {{secret}} environment variables.";
      break;
    case HttpAuth::Type::None:
      hint = "No auth: a folder's or the collection's auth is not applied. Add an authorization row on the Metadata "
             "tab for a fixed token.";
      break;
    default:
      hint = std::string(grpc_auth_unsupported(static_cast<int>(auth_.type))) +
             " (set while this was an HTTP request) is not used for gRPC: the call goes without auth. Pick OAuth 2.0 "
             "or Inherit.";
      break;
  }
  wxString h = wxString::FromUTF8(hint);
  wxString shown = hint_->GetLabel();
  shown.Replace("\n", " ");
  if (shown != h) {
    hint_->SetLabel(h);
    hint_->Wrap(wrap_ > 0 ? wrap_ : FromDIP(560));
  }
  show_rows();
  update_status();
}

void GrpcAuthPanel::show_rows() {
  wxWindowUpdateLocker lock(this);
  const OAuth2Config& o = auth_.oauth2;
  const bool own = auth_.type == HttpAuth::Type::OAuth2;
  oauth_->Show(own);
  const bool code = o.grant == OAuth2Config::Grant::AuthorizationCode;
  for (wxWindow* w : code_rows_) w->Show(code);
  for (wxWindow* w : password_rows_) w->Show(o.grant == OAuth2Config::Grant::Password);
  std::string err;
  if (own && code && o.redirect_uri.find("{{") == std::string::npos) {
    std::string uri = o.redirect_uri;
    uri.erase(0, uri.find_first_not_of(" \t"));
    uri.erase(uri.find_last_not_of(" \t") + 1);
    if (!oauth2_redirect_ok(uri, &err) && !err.empty())
      err[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(err[0])));
  }
  redirect_err_->SetLabel(err.empty() ? wxString() : wxString::FromUTF8(err + "."));
  for (wxWindow* w : redirect_err_rows_) w->Show(!err.empty());
  // The token row: an own OAuth 2.0, or an inherited one.
  bool oauth = own;
  if (auth_.type == HttpAuth::Type::Inherit && workspace && request) {
    if (const Workspace* ws = workspace()) {
      SavedRequest r = request();
      r.auth.type = HttpAuth::Type::Inherit;
      oauth = ws->effective_settings(r).auth.type == HttpAuth::Type::OAuth2;
    }
  }
  get_->Show(oauth);
  clear_->Show(oauth);
  status_->Show(oauth);
  Layout();
  if (GetParent()) GetParent()->Layout();
}

// "Token valid for 54 min" from the core cache, as the HTTP editor's Auth tab.
void GrpcAuthPanel::update_status() {
  if (!status_->IsShown() && !busy_) return;
  const Workspace* ws = workspace ? workspace() : nullptr;
  wxString st;
  bool warn = false;
  if (busy_) {
    st = listening_.empty() ? wxString::FromUTF8("Getting a token\xE2\x80\xA6")
                            : wxString::FromUTF8("Waiting for the browser to come back to " + listening_ + "\xE2\x80\xA6");
  } else if (!ws || !request) {
    st = "The workspace is still opening.";
  } else {
    const SavedRequest r = request();
    const SavedRequest eff = ws->resolved(r);
    const bool code = eff.auth.oauth2.grant == OAuth2Config::Grant::AuthorizationCode;
    const auto tok = oauth2_cached_token(*ws, r);
    const long long now = unix_now();
    if (tok && tok->valid(now, 0)) {
      if (tok->expires_at == 0) {
        st = "Token cached (no expiry given by the server).";
      } else {
        const long long left = tok->expires_at - now;
        st = left >= 120 ? wxString::Format("Token valid for %lld min", left / 60) : wxString::Format("Token valid for %lld s", left);
      }
      if (!tok->scope.empty()) st += wxString::FromUTF8(" \xC2\xB7 scope " + tok->scope);
      if (!tok->refresh_token.empty()) st += wxString::FromUTF8(" \xC2\xB7 refresh token");
    } else if (tok) {
      st = !tok->refresh_token.empty() && eff.auth.oauth2.auto_refresh
               ? "Token expired: the next call refreshes it first (off the UI thread)."
           : code ? "Token expired: Get new token to sign in again."
                  : "Token expired: the next call gets a new one first (off the UI thread).";
      warn = code && tok->refresh_token.empty();
    } else {
      st = code ? "No token: Get new token opens the sign-in page in your browser."
                : "No token yet: the next call gets one first (off the UI thread), or Get new token now.";
      warn = code;
    }
    if (!last_error_.empty()) {
      st = wxString::FromUTF8("\xE2\x9A\xA0 " + last_error_);
      warn = true;
    }
  }
  const Theme& t = Theme::get();
  status_->SetForegroundColour(warn ? t.var_bad : t.dim);
  if (status_->GetLabel() != st) {
    status_->SetLabel(st);
    status_->Wrap(wrap_ > 0 ? wrap_ : FromDIP(560));
    Layout();
  }
  get_->Enable(!busy_);
}

void GrpcAuthPanel::get_token() {
  const Workspace* ws = workspace ? workspace() : nullptr;
  if (!ws || !request || busy_) return;
  auto req = std::make_shared<SavedRequest>(request());
  auto wsc = std::make_shared<Workspace>(*ws);
  busy_ = true;
  last_error_.clear();
  listening_.clear();
  update_status();
  std::thread([alive = alive_, req, wsc] {
    OAuth2Hooks hooks;
    hooks.interactive = true;  // the authorization code grant opens the system browser
    hooks.on_listening = [alive](const std::string& uri) {
      std::lock_guard lk(alive->m);
      if (GrpcAuthPanel* p = alive->p)
        p->CallAfter([p, uri] {
          if (!p->busy_) return;
          p->listening_ = uri;
          p->update_status();
        });
    };
    const OAuth2Result res = oauth2_get_token(*wsc, *req, hooks, true);
    std::lock_guard lk(alive->m);
    if (GrpcAuthPanel* p = alive->p)
      p->CallAfter([p, ok = res.ok, err = res.error] {
        p->busy_ = false;
        p->listening_.clear();
        p->last_error_ = ok ? std::string() : (err.empty() ? std::string("no token") : err);
        p->update_status();
      });
  }).detach();
}

}  // namespace watt::app
