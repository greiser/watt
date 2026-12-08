#pragma once
// A wxHtmlWindow that never opens anything a page refers to: images, background images and other
// resources are blocked (data: URLs aside). The stock window would open them through wxFileSystem,
// whose file handler turns file://host/share/x.png (or \\host\share\x.png) into a UNC path:
// Windows then signs in to that host with the user's credentials (NTLM over SMB). Server HTML in
// the Preview, a Visualize page and workspace docs are all rendered this way.
#include <wx/html/htmlwin.h>

namespace watt::app {

class OfflineHtmlWindow : public wxHtmlWindow {
 public:
  using wxHtmlWindow::wxHtmlWindow;

  wxHtmlOpeningStatus OnOpeningURL(wxHtmlURLType, const wxString& url, wxString*) const override {
    return url.Lower().StartsWith("data:") ? wxHTML_OPEN : wxHTML_BLOCK;
  }
};

}  // namespace watt::app
