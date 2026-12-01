#pragma once
// The gRPC editor's Auth tab. A gRPC request either inherits the auth of its folders and the
// collection, sends none, or gets an OAuth 2.0 token of its own; the token (and an inherited
// Basic auth) goes out as "authorization" metadata on the call and its reflection (see
// grpc_apply_auth in core/oauth2.h). Bearer tokens and API keys are plain metadata rows.
#include <wx/panel.h>
#include <wx/timer.h>

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "core/model.h"

class wxFlexGridSizer;
class wxStaticText;
class wxTextCtrl;

namespace watt::app {

namespace http_editor {
class CheckButton;
class ChoiceButton;
class FlatButton;
}  // namespace http_editor

// The line the Inherit choice shows for what applies from above: "OAuth 2.0 from api: client
// credentials, https://id/token", or why it does not reach a gRPC call ("NTLM from api answers
// HTTP challenges: not used for gRPC, the call goes without auth"). Pure, for tests.
std::string grpc_inherit_note(const EffectiveSettings& eff);
// The type picker's index for an auth (0 Inherit, 1 No auth, 2 OAuth 2.0) and back.
int grpc_auth_choice(const HttpAuth& a);

class GrpcAuthPanel : public wxPanel {
 public:
  explicit GrpcAuthPanel(wxWindow* parent);
  ~GrpcAuthPanel() override;

  void set(const HttpAuth& a);
  const HttpAuth& get() const { return auth_; }
  // Re-reads what is inherited and the token state (the workspace opened, the env changed, ...).
  void refresh();

  std::function<const Workspace*()> workspace;
  std::function<SavedRequest()> request;  // the request as edited (its id / file key the token cache)
  std::function<void()> on_change;

 private:
  struct Alive;
  void build();
  void show_rows();
  void update_status();
  void get_token();
  void edited();
  wxTextCtrl* text(const char* label, const char* hint, std::string* value, bool secret = false,
                   std::vector<wxWindow*>* rows = nullptr);
  void row(const char* label, wxWindow* field, std::vector<wxWindow*>* rows);

  HttpAuth auth_{HttpAuth::Type::Inherit};
  bool loading_ = false;
  bool busy_ = false;
  int wrap_ = 0;  // the width the texts wrap to
  std::string last_error_, listening_;
  std::shared_ptr<Alive> alive_;
  wxTimer timer_;

  http_editor::ChoiceButton* type_ = nullptr;
  wxStaticText* hint_ = nullptr;     // what the chosen type does (Inherit: what applies)
  wxPanel* oauth_ = nullptr;         // the OAuth 2.0 fields, token buttons and status
  wxFlexGridSizer* grid_ = nullptr;
  http_editor::ChoiceButton *grant_ = nullptr, *client_auth_ = nullptr;
  http_editor::CheckButton *pkce_ = nullptr, *refresh_ = nullptr;
  wxTextCtrl *token_url_ = nullptr, *auth_url_ = nullptr, *redirect_ = nullptr, *client_id_ = nullptr,
             *secret_ = nullptr, *scope_ = nullptr, *audience_ = nullptr, *user_ = nullptr, *pass_ = nullptr,
             *prefix_ = nullptr;
  wxStaticText* redirect_err_ = nullptr;
  std::vector<wxWindow*> code_rows_, password_rows_, redirect_err_rows_;
  http_editor::FlatButton *get_ = nullptr, *clear_ = nullptr;
  wxStaticText* status_ = nullptr;
};

}  // namespace watt::app
