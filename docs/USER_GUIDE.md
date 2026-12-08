# watt User Guide

**Web API Testing Toolkit (watt) 1.0.3 for Windows**

watt is a fast, native Windows desktop tool for calling and testing web APIs: REST over HTTP/1.1
and HTTP/2, gRPC (including gRPC-Web), WebSocket, Server-Sent Events and GraphQL. It runs as a
single small process, opens in a fraction of a second, and shows how long every response took,
broken down phase by phase.

This guide covers everything the application can do. The screenshots were taken from watt 1.0.0
running against a small demo API.

![The watt main window](images/overview.png)

## Contents

1. [Getting started](#1-getting-started)
2. [The main window](#2-the-main-window)
3. [Workspaces](#3-workspaces)
4. [Organizing requests in the sidebar](#4-organizing-requests-in-the-sidebar)
5. [Environments and variables](#5-environments-and-variables)
6. [HTTP requests](#6-http-requests)
7. [Reading responses](#7-reading-responses)
8. [Tests: assertions, captures and scripts](#8-tests-assertions-captures-and-scripts)
9. [Folder and collection settings](#9-folder-and-collection-settings)
10. [gRPC](#10-grpc)
11. [WebSocket](#11-websocket)
12. [Server-Sent Events](#12-server-sent-events)
13. [The collection runner](#13-the-collection-runner)
14. [Running from the command line](#14-running-from-the-command-line)
15. [Mock server](#15-mock-server)
16. [Importing and exporting](#16-importing-and-exporting)
17. [Cookies](#17-cookies)
18. [Security and approvals](#18-security-and-approvals)
19. [Keyboard shortcuts](#19-keyboard-shortcuts)
20. [Where watt stores things](#20-where-watt-stores-things)
21. [Troubleshooting](#21-troubleshooting)

---

## 1. Getting started

### Requirements

- Windows 10 or Windows 11, 64-bit.
- The HTML preview uses the Microsoft Edge WebView2 runtime. It is part of Windows 11 and of
  current Windows 10 installations. Without it, watt shows a simpler HTML view.

### Installing

watt is portable: there is no installer.

1. Download `watt-1.0.3-windows-x64.zip`.
2. Unzip it to any folder.
3. Run `watt.exe`. Keep the DLL files next to it.

To uninstall, delete the folder. To also remove your personal settings, delete
`%APPDATA%\watt` and the registry key `HKEY_CURRENT_USER\Software\watt`.

### First start

When you start watt without arguments, it opens the workspace you used last. The first time, it
creates and opens a workspace at `Documents\watt`. You can open or create other workspaces at any
time (see [Workspaces](#3-workspaces)).

The window opens with an empty request tab and the cursor in the URL field, so you can type a URL
and press **Ctrl+Enter** straight away.

### Your first request

1. Type a URL, for example `https://httpbin.org/get`, into the URL field.
2. Press **Ctrl+Enter**, **Enter** in the URL field, or click **Send**.
3. The response appears on the right with its status, time, size and a timing waterfall.
4. Press **Ctrl+S** to save the request into the workspace. watt asks for a name and a folder.

You can also paste a whole `curl` command into the URL field. watt turns it into a request,
with its method, headers, body and options.

---

## 2. The main window

watt has no menu bar or toolbar. Everything is reachable from the sidebar, the tab strip, the
editors, context menus and keyboard shortcuts.

| Area | What it holds |
|---|---|
| **Sidebar** (left) | The workspace and environment pickers, the request tree, API specs, mock servers and the history of sent requests. |
| **Tab strip** (top) | One tab per open request, runner or mock server. |
| **Request editor** (middle) | The request: URL, method, parameters, body, headers, auth, scripts, tests and options. |
| **Response view** (right) | The status, timing waterfall, body and everything else about the response. |

### Tabs

- **Ctrl+T** or **Ctrl+N** opens a new HTTP tab, **Ctrl+Shift+T** a new gRPC tab and
  **Ctrl+Alt+T** a new WebSocket tab. Double-clicking the empty part of the tab strip or clicking
  **+** also opens an HTTP tab.
- **Ctrl+Tab** and **Ctrl+Shift+Tab** move between tabs. Drag a tab to reorder it.
- **Ctrl+W** (or **Ctrl+F4**, or a middle-click) closes a tab. Closing the last tab opens a fresh
  empty one.
- The button at the right end of the strip lists every tab. With more than 16 tabs it shows a
  list you can filter by typing.
- A tab whose request has unsaved changes shows **●** after its name.

**Preview tabs.** A single click on a request in the sidebar or the history opens it in a
*preview* tab, shown in italics. The next single click replaces it. Double-click the request, edit
it or send it to keep the tab.

Right-click a tab for more:

![Tab context menu](images/tab-menu.png)

- **Close others**, **Close to the right**, **Close unchanged tabs** and **Close all**. When
  several of the tabs have unsaved changes, watt asks once for all of them.
- **Duplicate** opens an unsaved copy of the request next to the original.
- **Reveal in sidebar** selects the saved request in the tree.

When you close a tab with unsaved changes, watt asks whether to save them:

![Save changes prompt](images/save-changes.png)

Press **S** to save, **N** to discard, or **Esc** to cancel.

### Sessions

When you quit, watt keeps your open tabs, unsaved edits, last responses, loaded gRPC schemas,
runner tabs and mock server tabs. The next start restores them. Unsaved edits come back as drafts,
so quitting never asks about them. Restored runner tabs do not start a run, and restored gRPC tabs
connect only when you work in them.

### Dark and light mode

watt follows the Windows app color setting (Settings > Personalization > Colors) at startup.
Restart watt after you change it.

---

## 3. Workspaces

A workspace is a folder that holds your requests as plain JSON files, one file per request. Because
they are ordinary files, a workspace works well with git: you can commit it, review changes and
share it with your team.

Click the workspace name at the top of the sidebar for the workspace menu:

![Workspace menu](images/menu-workspace.png)

- **Open workspace folder...** opens an existing workspace. If the folder is not a workspace yet,
  watt offers to make it one. That adds `watt.json`, `.gitignore` and `.gitattributes` and does
  not touch existing files.
- **New workspace...** creates a workspace in an empty folder.
- **Recent** lists the last 8 workspaces. **Remove from Recent** removes one entry or clears the
  list.
- **Cookies...** opens the [cookie jar](#17-cookies).
- **Reveal workspace in File Explorer** opens the folder.
- **Reload from disk** reads the workspace again.

You can also start watt with a folder: `watt.exe "C:\work\my-api"`.

### One window per workspace

Starting watt again on a workspace that is already open brings its window to the front. To open a
second window on the same workspace anyway, start watt with `--new-instance`. watt warns you that
saving the same request in both windows overwrites one with the other.

### Changes made outside watt

watt watches the workspace folder. When files change on disk, for example after a `git pull`:

- Added, removed and renamed requests and folders appear in the tree.
- Changed environments, `watt.json` and `.env` are reloaded.
- Changed folder settings apply to open tabs.
- An open tab without unsaved edits reloads silently. If the tab has unsaved edits, watt tells
  you the file changed. **Ctrl+S** keeps your version; closing the tab without saving takes the
  version on disk.

### What goes into git

watt creates a `.gitignore` that keeps personal data out of git:

| Path | In git | Contents |
|---|---|---|
| `*.req.json` | yes | One request per file. |
| `folder.json` | yes | Folder or collection settings. |
| `environments\*.json` | yes | Environment variables, without secret values. |
| `watt.json` | yes | Workspace globals. |
| `run-order.json` | yes | Custom order for the runner. |
| `.env` | no | Personal values for `{{process.env.NAME}}`. |
| `.watt\` | no | History, secret values, cookies, examples, session and other personal data. |

The request files are written so that a one-line change in the app is a one-line change in git.

---

## 4. Organizing requests in the sidebar

### The collection tree

The **COLLECTION** section shows the workspace's folders and requests. Each request has a badge
for its method (`GET`, `POST`, ...), `gRPC` or `WS`. Folders show how many requests they hold.

- **Click** a request to open it in a preview tab. **Double-click** or press **Enter** to open it
  in a permanent tab. Arrow keys move through the tree and preview as you go.
- **Click** a folder, or press **Left** and **Right**, to collapse and expand it.
- Hover a row and click **…** for its actions, or right-click it.
- Drag a request or folder onto a folder to move it. Drag it between siblings to reorder.
  To reorder folders among each other, hold **Alt** while you drag.
- Drag a collection file (Postman, Insomnia, OpenAPI, HAR) from File Explorer onto the tree to
  import it.

The **+** button next to COLLECTION creates a new HTTP, gRPC or WebSocket request or a folder in
the selected folder, or imports something.

#### Item actions

Right-click a request, a folder or the empty area below the tree (the collection):

![Folder context menu](images/menu-folder.png)

| Action | Shortcut | What it does |
|---|---|---|
| Open in tab | Enter | Opens the request. |
| Run folder / Run collection | | Opens the [collection runner](#13-the-collection-runner). |
| Start mock server | | Starts a [mock server](#15-mock-server) for the folder. |
| New HTTP request, gRPC request, WebSocket, folder | | Creates the item and lets you name it. |
| Import here | | Imports into this folder. |
| Rename | F2 | Renames the item. |
| Duplicate | Ctrl+D | Makes a copy named "... copy". |
| Copy / Paste | Ctrl+C / Ctrl+V | Copies an item and pastes it into a folder. |
| Delete | Del | Moves the item to the Recycle Bin. **Ctrl+Z** in the tree brings it back (up to 20 deletes). |
| Folder settings / Collection settings | | Opens the [settings](#9-folder-and-collection-settings) that requests below inherit. |
| Folder contents and item order... | | Renames the folder and chooses its order: as dragged, or A to Z. |
| Copy as cURL / Copy as grpcurl | | Copies the request as a command line, with variables filled in. |
| Generate code (copy) | | Copies an HTTP request as code in one of eight languages. |
| Copy folder as cURL | | Copies every request in the folder as curl commands. |
| Export as Postman collection... | | Saves the folder as a Postman v2.1 collection. |
| Info... | | Shows the file, size, dates and id. |
| Copy path, Reveal in File Explorer, Open in Terminal | | Work with the files on disk. |
| Collapse all, Sort by name | | Tidy up the tree. |

Requests are saved as `name.req.json` using lower-case, dash-separated file names. Open tabs follow
a rename or a move.

### Filtering

Type in the filter box at the top of the sidebar to narrow both the tree and the history. Every
word must appear in the request's name, URL, folder or method. Matched letters are underlined and
the best match is shown in bold.

- **Down** moves to the best match, **Enter** opens it and **Esc** clears the filter.
- **Ctrl+Shift+E** focuses the filter from anywhere. **Ctrl+Shift+F** does too, except while the
  response body has the focus (there it filters the body).

### Quick open

Press **Ctrl+P** to find any saved request by a fuzzy match on its folder and name. Start with a
method (`get`, `post`, `grpc`, ...) to narrow the list. With an empty query, recently opened
requests come first.

![Quick open](images/quick-open.png)

### History

The **HISTORY** section at the bottom lists every request you sent, newest first, grouped by day.
Each row shows the name, status, the target as sent, the time it took and when you sent it.
Repeats of the same request on the same day fold into one row with a **×N** chip. Click the chip,
or press **Right**, to unfold them.

- **Click** an entry to see the request exactly as it was sent, with its stored response.
- **Double-click** it, or press **Enter**, to open it in a permanent tab.
- **Expand** gives the history the full height of the sidebar. Drag the splitter to resize it.

Right-click an entry for more:

![History context menu](images/history-menu.png)

The history keeps the newest 10,000 entries per workspace and stores up to 64 KB of each response
body. It lives in the workspace's private `.watt` folder and never goes into git.

### Hiding the sidebar

Press **Ctrl+B**, or click **«**, to fold the sidebar into a narrow rail of icons. It folds by itself
when the window is narrower than about 1,200 pixels and comes back when it is wider.

---

## 5. Environments and variables

### Using variables

Write `{{name}}` anywhere in a request: the URL, parameters, headers, body, auth fields, gRPC
address, metadata and message, WebSocket messages, proxy URL and certificate paths. watt replaces
it with the variable's value when it sends the request.

In the editors, a variable is shown in green when it is defined and in red when it is not. Hover
it to see its value (secret values stay hidden). Typing `{{` lists every variable you can use,
with its value and where it comes from:

![Variable autocomplete](images/variable-autocomplete.png)

### Where values come from

When the same name is defined in several places, the first match in this list wins:

1. **Runtime variables**: set by captures and scripts. They last until watt closes and are never
   written to disk.
2. **Folder variables**: from the request's folder, then its parent folders.
3. **The active environment.**
4. **Collection variables**: from the collection settings.
5. **Globals**: workspace-wide, stored in `watt.json`.
6. **`.env` values**: `{{process.env.NAME}}` reads `NAME` from the `.env` file in the workspace.
7. **Windows environment variables**: `{{process.env.NAME}}` or `{{$env.NAME}}`. watt asks you
   once per workspace before it reads one (see [Security](#18-security-and-approvals)).
8. **Dynamic variables**, which get a new value every time:

| Variable | Value |
|---|---|
| `{{$guid}}`, `{{$uuid}}`, `{{$randomUUID}}` | A new UUID. |
| `{{$timestamp}}` | Seconds since 1970 (Unix time). |
| `{{$isoTimestamp}}` | The current UTC time in ISO 8601 format. |
| `{{$randomInt}}` | A random number from 0 to 1000. |

Variables can refer to other variables, up to 8 levels deep. A variable that refers to itself is
left as written.

**Encoding.** Add `|q`, `|f` or `|p` to encode a value for a query string, a form body or a URL
path: `{{search|q}}`.

**The `.env` file** holds `KEY=value` lines. `#` starts a comment, `export ` in front of a line is
allowed, and values can be quoted. watt adds `.env` to `.gitignore`.

### Undefined variables

If a request uses a variable that is not defined, watt does not send it. A banner above the request
names the missing variables and offers **Send as written**, which sends the text `{{name}}`
literally. Define the variable in the environment, or send anyway.

### Environments

An environment is a named set of variables, for example *Local*, *Staging* and *Production*.
Pick the active one from the environment button below the workspace name. It shows `● Local`, or
**No environment**. The choice is stored in the workspace's private `.watt` folder, so switching
never changes a file in git.

Click the gear button (⚙) to edit environments and globals:

![Environments dialog](images/environments.png)

- The list shows **Globals**, the session's **Runtime** variables and every environment. Use
  **New**, **Duplicate** and **Delete** to manage environments.
- Edit variables in the grid. The last row is always blank, for a new variable. Select rows and
  press **Del** to delete them.
- Tick **Secret** to keep a value secret. Secret values are shown as dots unless you tick
  **Show secret values**.
- **Save** writes your changes. **Cancel** or **Esc** asks before throwing changes away.

**Secrets.** Secret values are never written to `environments\*.json`. They are encrypted for your
Windows account (DPAPI) and stored in the workspace's private `.watt\secrets.json`, so they stay out
of git. They can only be decrypted by the same Windows user on the same computer. When a secret
cannot be decrypted, for example after you copied the workspace to another PC, the sidebar shows a
warning. Click it and enter the value again.

**Runtime variables** appear in the dialog as *Runtime (this session only)*. You can edit them
there; changes last until watt closes.

---

## 6. HTTP requests

### The URL bar

- **Method.** Click the method button, or press **Alt+Down** in the URL field, to pick GET, POST,
  PUT, PATCH, DELETE, HEAD or OPTIONS. Type any other method name (for example `PROPFIND`) and
  press Enter to use it. **Ctrl+Up** and **Ctrl+Down** in the URL field step through the methods.
- **URL.** Type or paste the URL. Typing `{{` inserts `}}` and lists the variables. Line breaks
  in pasted text are removed.
- **Paste a curl command** into the URL field and watt imports it: method, headers, body, auth,
  cookies and options. It understands curl commands copied from browsers in bash and in cmd
  format. Files referenced with `@file` are read when the request is sent, not at import.
- **Send** (or **Ctrl+Enter**, or **Enter** in the URL field) sends the request. While it runs,
  the button turns into **Cancel**; **Esc** cancels too.
- **Save** shows **Save…** for a new request, **Save** when there are changes and **Saved**
  otherwise. **Ctrl+S** saves.

Above the URL, the breadcrumb shows the request's folder and name.

The request editor has nine tabs. A count or a dot on a tab means it holds something.

### Params

**Query parameters** are kept in sync with the URL as you type, in both directions. The
**Sent as** line shows the URL with the variables filled in and the query encoded.

**Path variables** appear when the URL has `/:name` segments, for example `/users/:id`. Fill in a
value for each; it is URL-encoded on send.

All key/value tables in watt work the same way:

- Tick or untick the box at the left to send a row or not. Unticked rows are kept.
- **Description** is a note for you. It is saved but never sent.
- **Tab** moves to the next cell, **Enter** commits and moves on, **Del** or **Ctrl+Backspace**
  removes a row, **Ctrl+Z** and **Ctrl+Y** undo and redo.
- **Bulk Edit** turns the table into text, one `key: value` per line. A line starting with `//` is
  kept but not sent. Click **Key-Value Edit** to go back.

### Body

![Request body](images/request-body.png)

Choose the body type:

| Type | Content-Type set | Notes |
|---|---|---|
| None | | No body. |
| JSON | `application/json` | Editor with syntax colors, folding, error marks and auto-closing brackets. `//` and `/* */` comments are allowed. |
| Text | `text/plain` and others | Choose Plain text, HTML, JavaScript, YAML, CSV, EDN or SPARQL. |
| XML | `application/xml` | Editor with syntax colors and folding. |
| URL-encoded | `application/x-www-form-urlencoded` | A key/value table. |
| Multipart | set with its boundary when sent | A table where each row is **Text** or **File**. Files are read when the request is sent. |
| File | `application/octet-stream` | The bytes of one file. Relative paths start at the workspace folder. |
| GraphQL | `application/json` | A query editor and a variables editor. |

watt never overwrites a Content-Type header you set yourself. Choosing a body type on a GET request
switches it to POST, because most servers ignore a GET body.

**JSON tools.** **Beautify** (or **Ctrl+B** or **Ctrl+Shift+F** while the body has the focus)
re-indents the JSON and keeps `{{variables}}` as written. Pasting a long one-line JSON document
formats it, and **Ctrl+Z** undoes the paste and the formatting together. **Send compact** sends the
body on one line while you edit it formatted.

**GraphQL.** Click **Fetch schema** to load the server's schema through introspection. The URL,
headers and auth of the request are used. With a schema, **Ctrl+Space** completes fields, arguments,
enum values and variables, unknown names are underlined, and **Explore** lets you browse the types
and insert fields. The query and variables are sent as `{"query": ..., "variables": ...}`.

**Find and replace.** In the body and script editors, **Ctrl+F** finds and **Ctrl+H** replaces.
**Enter** or **F3** goes to the next match, **Shift+Enter** or **Shift+F3** to the previous one.

### Headers

![Request headers with auto headers](images/request-headers.png)

Add headers in the table. watt suggests common header names and values as you type, such as
Content-Type and Accept media types.

**Auto headers** lists the headers watt adds when it sends the request: Host, User-Agent, Accept,
Accept-Encoding, Content-Type, Content-Length, the Authorization header from the Auth tab, and the
headers inherited from folders and the collection (with where each one comes from). A header of the
same name in your table replaces the automatic one. Click an automatic header to copy it into the
table so you can change it.

### Auth

![Auth types](images/auth-types.png)

| Type | What is sent |
|---|---|
| **Inherit from parent** | The auth of the nearest folder that sets one, else the collection's. This is the default for new requests. The tab shows which auth applies and where it comes from. |
| **No auth** | No Authorization header, even if a folder sets one. |
| **Bearer token** | `Authorization: Bearer <token>`. |
| **Basic auth** | `Authorization: Basic base64(user:password)`. |
| **API key** | A key and value, sent as a header (default `X-API-Key`) or as a query parameter. |
| **OAuth 2.0** | An access token from a token URL, sent as a header or query parameter. |
| **Digest** | User name and password, answering the server's challenge. |
| **NTLM** | Windows challenge and response. Leave user and password empty to sign in as yourself. |
| **Negotiate (Kerberos)** | Kerberos or SPNEGO. Leave user and password empty to use your Windows logon. |
| **AWS Signature v4** | Signs the request with an access key, secret key, optional session token, region and service. |

#### OAuth 2.0

![OAuth 2.0 with the authorization code grant](images/auth-oauth2.png)

**OAuth 2.0** supports the client credentials, password and authorization code grants. Each grant
shows only the fields it uses:

| Field | Meaning |
|---|---|
| **Grant** | Client credentials, Password, or Authorization code (browser). |
| **Token URL** | The provider's token endpoint. |
| **Auth URL** | The sign-in page (authorization code only). |
| **Redirect URI** | Where the provider sends your browser back after you sign in (authorization code only). See below. |
| **Use PKCE** | Sends an S256 code challenge (RFC 7636). On by default; turn it off only for a server that rejects it. |
| **Client ID**, **Client secret** | The app registered with the provider. The secret may be empty for a public client that uses PKCE. |
| **Username**, **Password** | The password grant only. |
| **Scope**, **Audience** | Optional. Audience is used by Auth0 and some other providers. |
| **Client auth** | How the client ID and secret reach the token URL: a Basic auth header or form fields in the body. |
| **Add token to** | A header (with the **Header prefix**, `Bearer` by default) or a query parameter. |
| **Refresh** | Use the refresh token when the access token has expired. |

**Get new token** fetches a token now; **Clear token** forgets it. The line under the buttons says
whether a token is cached and for how long it is valid. Tokens are kept in memory only, per
workspace and environment, and are refreshed automatically when they expire. Sending a request
gets a token first when there is none; the authorization code grant is the exception, because it
needs you to sign in: click **Get new token** first.

**The redirect URI.** For the authorization code grant, watt opens the sign-in page in your
browser and listens on your own computer for the provider to send the browser back with a code.
The redirect URI must therefore be a loopback `http://` address: `127.0.0.1`, `localhost` or
`[::1]`, with an optional port and path, such as `http://127.0.0.1:8765/callback`.

- **Empty** (the default): watt listens on `http://127.0.0.1:<a free port>/callback`, a different
  port each time. Providers that follow RFC 8252 and accept any loopback port, such as Microsoft
  Entra ID and Google, work this way.
- **A fixed port:** most other providers (Auth0, Okta, Keycloak, GitHub and many in-house servers)
  accept only the exact redirect URI registered for the app. Enter that URI here and register the
  same one with the provider.

While watt waits for the browser, the status line shows the exact redirect URI it is listening
on, so you can copy it into the provider's settings. A redirect URI that cannot be received here
is flagged as you type, and the sign-in does not start:

![A redirect URI that cannot be received](images/oauth-redirect-error.png)

Keep passwords, tokens and keys in secret environment variables, for example `{{apiToken}}`.

### Scripts tab

The **Scripts** tab holds what runs *before* the request is sent:

- **Variables** computes values just before each send, without writing JavaScript. For example
  `hmacSha256({{secret}}, req.method + req.url + {{ts}})` signs the request. The **Value now**
  column shows the current result, and **Scope** decides whether the value lasts for the session
  (runtime) or is saved in the environment or the globals. Expressions can use text, numbers,
  `{{variables}}`, `req.method`, `req.url`, `req.body`, `req.headers.<name>` and functions such as
  `sha256`, `hmacSha256`, `base64`, `urlencode`, `lower`, `replace`, `now()`, `uuid()`,
  `randomInt(lo, hi)` and `jsonPath(json, "$.a.b")`.
- **Script** is a pre-request script in JavaScript. See [Scripts](#scripts) below.

### Tests tab

The **Tests** tab holds what runs *after* the response arrives: assertions, captures and a
post-response script. See [Tests](#8-tests-assertions-captures-and-scripts).

### Cookies

Lists the cookies sent with this request: from the Cookie header and from the workspace's cookie
jar. **Add cookie** adds one to the Cookie header; **Manage cookies…** opens the jar. Untick
**Use the cookie jar for this request** to send no cookies from the jar.

### Options

![Request options](images/request-options.png)

| Option | Default | Meaning |
|---|---|---|
| Timeout | 30000 ms | 0 means no timeout. |
| HTTP version | Auto | Auto uses HTTP/2 over TLS when the server offers it, else HTTP/1.1. You can force HTTP/1.1, HTTP/2, or HTTP/2 without TLS (h2c). |
| Follow redirects | on | Follow 3xx responses. |
| Verify TLS certificates | on | Turn off only for test servers. |
| Fresh connection | off | Opens a new connection every time, so DNS, connect and TLS are measured each time. |
| Use the cookie jar | on | Send matching cookies from the jar. |
| Max redirects | 30 | 0 to 100. |
| Method on redirect | switch to GET | Or keep the method and body on 301, 302 and 303. 307 and 308 always keep them. |
| Credentials on redirect | original host only | Or also send Authorization to other hosts. |
| Encode URL | encode | Or send the path and query exactly as typed. |
| Minimum TLS | Windows default | TLS 1.0, 1.1, 1.2 or 1.3. |
| Client certificate | none | A PEM certificate and key, or a `.pfx` or `.p12` file with a passphrase, for mutual TLS. |
| CA certificate | Windows roots | A PEM file of CA certificates to trust instead. |
| Proxy | inherit | Environment variables (`HTTPS_PROXY`, `NO_PROXY`), the Windows system proxy, no proxy, or a custom proxy URL (http, https, socks5h) with a bypass list. |

The settings under **Redirects, URL and TLS**, **Client certificate**, **Server certificate** and
**Proxy** can also be set for a folder or the whole collection. A request shows the inherited
value as **Inherit: ...**. Passphrases are stored encrypted in the private `.watt` folder. The
Windows system proxy uses the fixed proxy and bypass list only; proxy auto-configuration (PAC)
files are not evaluated.

### Docs

Notes about the request in Markdown, saved with it. Switch between **Edit** and **Preview** with
**Ctrl+Shift+V**. Words starting with `#` in the docs, such as `#smoke`, are tags for the
[runner's filter](#13-the-collection-runner).

### Copy as code

**Copy as** copies the request in one of 11 forms:

![Copy as menu](images/copy-as.png)

curl for bash, cmd.exe or PowerShell; Python (requests); JavaScript (fetch); HTTPie; Node.js
(axios); Go (net/http); Java (HttpClient); C# (HttpClient); PowerShell (Invoke-RestMethod). Tick
**Resolve {{variables}}** to fill in the values, or untick it to keep the variable names. Scripts
do not run and disabled rows are left out. If a shell cannot carry the request exactly (for
example, cmd.exe and line breaks), watt says so.

---

## 7. Reading responses

The response view has four parts: the status strip, the timing waterfall, the tabs and the page.

### The status strip

The strip at the top summarizes the response:

- The **status** badge, for example `200 OK`, in green, amber or red. `Failed`, `Canceled` and
  `Error` appear when there is no response.
- The **total time**, and how it splits into server time and client time.
- The **size** of the body.
- The **protocol**, for example `HTTP/2 · TLSv1.3`. Click it for the
  [connection details](#connection-details).
- **vs previous**: how much faster or slower this run was than the previous run of the same
  request. Green is faster, red is slower, and changes under 1 ms or 10% are dimmed.
- **tests** passed out of total. Click it to open the Tests tab.

While the request runs, the strip shows a live clock, then the bytes received.

### Timing

Every response shows how long it took, phase by phase. The phases add up exactly to the total.

![Timing waterfall](images/timing-waterfall.png)

| Phase | Meaning |
|---|---|
| Pre-script | The pre-request script, before the request was built. |
| Auth / token | Getting an OAuth 2.0 token (cached, refreshed or requested), for HTTP and gRPC. |
| Prepare | watt's own setup of the request. |
| Queue | From your click to the start of network activity. |
| Redirects | Every followed redirect. Click the row to see each hop. |
| DNS | Looking up the host name. |
| Socket | Creating the socket. |
| Connect | The TCP handshake. |
| TLS | The TLS handshake. `n/a` for plain `http://`. |
| Send | Writing the request line, headers and body. |
| Wait (TTFB) | Waiting for the first byte of the response: server time plus one network round trip. |
| Download | From the first to the last byte of the response. |
| Process | Handing the connection back and collecting the result. |
| Post-script | The post-response script. It is not part of the total. |

On a reused connection, DNS, socket, connect and TLS show **reused**. The line under the waterfall
splits the total into **server wait**, **network** and **client** time. Click **Timing** to fold the
waterfall into one bar; the choice is remembered.

When you send the same request again, a **vs previous** column shows the change in each phase:

![Timing compared with the previous run](images/timing-compare.png)

### Connection details

Click the connection pill next to **Timing** (for example **reused connection**), or the protocol in
the status strip:

![Connection details](images/connection-popover.png)

It shows the protocol and how it was negotiated, whether the connection was new or reused, the
remote and local addresses and the proxy. For HTTPS it also shows the TLS version, cipher, ALPN,
certificate verification, the server certificate (subject, alternative names, issuer, validity,
serial number, SHA-256 fingerprint), the certificate chain and each redirect. Click a row to copy
it, or **Copy all**.

### Body

The Body tab shows the response body. The buttons on its bar:

| Button | What it does |
|---|---|
| **Pretty** | Indented and colored JSON, XML or HTML. |
| **Raw** | The bytes exactly as received (after decompression). |
| **Hex** | A hex dump (the first 64 MB). Binary bodies open here. |
| **Preview** | HTML rendered like a browser page. No scripts run and nothing is fetched. |
| **Table** | A JSON array of objects as a table. Click a column header to sort. **Ctrl+C** copies the selected rows. |
| **Visualize** | The template a post-response script set with `pm.visualizer.set()`. |
| **JSON ▾** | Show the body as JSON, XML, HTML or text when the server sent the wrong Content-Type. |
| **Wrap**, **Fold**, **Unfold** | Wrap long lines, fold everything below the top level, unfold all. |
| **Filter** | Filter JSON with a JSONPath expression (**Ctrl+Shift+F**). |
| **Find** | Search the body (**Ctrl+F**, then **F3** and **Shift+F3**). |
| **Copy** | Copy the whole body. |
| **Save** | Save the body to a file, byte for byte. |

watt remembers the view you pick, so the next response of the same kind opens the same way.

![Table view](images/response-table.png)

![HTML preview](images/response-preview.png)

**Filtering JSON.** Click **Filter** or press **Ctrl+Shift+F** and type a JSONPath expression:

![JSONPath filter](images/response-filter.png)

`$` is the body, `.key` a member, `[0]` or `[-1]` an element, `[1:3]` a slice, `[*]` every element,
`..key` a key at any depth, and `[?(@.price < 10 && @.name =~ /^a/i)]` the elements a condition
holds for. Click **?** for the full syntax. The filter is kept with the request and also applies to
the Table view; **Copy** and **Save** then take the filtered result. **Close** or **Esc** removes
it.

**Right-click a JSON value** to copy it, copy its path (`res.body.items[0].id`) or JSONPath, **add
an assertion** for it, or **capture it into a variable** on every response.

**Large bodies** are formatted in the background, so watt stays responsive while a multi-megabyte
response is prepared. Very long lines are broken for display only; Copy and Save keep the exact
bytes.

### Headers, Cookies and Request

- **Headers** lists the response headers. Right-click to copy one, a value, or all.
- **Cookies** lists the cookies the response set, with their domain, path, expiry, flags and what
  the jar did with each (stored, deleted, or ignored and why). **Manage cookies…** opens the jar.
- **Request** shows what was actually sent: the request line, every header (headers added by the
  HTTP stack are dimmed), the body and the redirects.

### Tests

The Tests tab shows the result of every check on this response: the request's own assertions,
those inherited from folders, script tests and captures. See
[Tests](#8-tests-assertions-captures-and-scripts).

![Response Tests tab](images/response-tests.png)

### Log

A `curl -v` style transcript: the connection and TLS details, the request and response headers,
the timing, the bytes on the wire, the scripts' console output and test results, and the captured
variables.

![Response Log tab](images/response-log.png)

### Earlier responses

Each tab keeps its last 10 responses. When there are two or more, the **Latest of N ▾** chip at the
right of the tab row lists them. Pick one to look at it again. Its "vs previous" figures compare
with the run before it.

![Earlier responses](images/response-history.png)

When you open a saved request, watt shows its last response from the history, marked
**last run · <when>**.

### Examples

An example is a saved response you can look at later, compare with, and serve from the
[mock server](#15-mock-server). Click **Examples ▾** and choose **Save this response as example…**:

![Examples menu](images/examples-menu.png)

Saved examples appear in the same menu. Examples are personal: they are stored in the workspace's
private `.watt\examples` folder, since a response may contain tokens.

### Canceled and failed requests

- Press **Esc** or click **Cancel** to cancel a request in flight. The status shows **Canceled**
  and how long it ran. If part of the body had arrived, watt shows it.
- When a request fails, the body says what went wrong and in which phase: DNS, connecting, the TLS
  handshake, sending, or receiving.
- When watt is waiting for your answer to a question (for example an approval), the status shows
  **Waiting**. The time you take is not counted.

---

## 8. Tests: assertions, captures and scripts

watt checks responses in three ways. Assertions and captures need no code. Scripts use JavaScript
with the Postman (`pm.*`) and Bruno (`bru.*`) APIs, so scripts from those tools usually run
unchanged.

![Request Tests tab](images/request-tests.png)

### Assertions

An assertion is a **target**, an **operator** and an **expected** value, for example
`res.status == 200` or `res.body.items isArray`. Assertions are saved with the request and
checked on every response, in the background.

Add them on the request's **Tests** tab, or on the response's Tests tab with **+ Add** (Insert).
The response's Tests tab also suggests checks from the current response, such as **status 2xx**,
**time < N ms**, **Content-Type** and **body is JSON**. You can also right-click a value in the
response body and choose **Add assertion**.

**Targets**

| Target | Value |
|---|---|
| `res.status` | The HTTP status code. For gRPC, the status code or its name (`OK`, `NOT_FOUND`). |
| `res.statusText` | The reason phrase, or the gRPC status name. |
| `res.statusMessage` | The gRPC status message. |
| `res.responseTime` | The total time in milliseconds. |
| `res.timing.<phase>` | One phase: `dns`, `connect`, `tls`, `send`, `ttfb`, `download`, `total` and others. |
| `res.size` | The body size in bytes. |
| `res.headersSize` | The size of the response headers. |
| `res.url` | The final URL. |
| `res.headers.<name>` | A response header, any case. Use `res.headers["X-Name"]` for names with dots. |
| `res.body` | The whole body: the JSON value, or the text. |
| `res.body.items[0].id` | A path into a JSON body. `[-1]` counts from the end; `.length` is a size. |
| `res.messages`, `res.messages[i]...` | gRPC: every message, or one message and a path into it. |
| `res.trailers.<name>`, `res.metadata.<name>` | gRPC trailing and initial metadata. |

**Operators**

| Group | Operators |
|---|---|
| Compare | `==` (eq), `!=` (neq), `<`, `<=`, `>`, `>=`, `between lo, hi`, `in a, b, c`, `not in` |
| Text | `contains`, `not contains`, `starts with`, `ends with`, `matches /regex/i`, `not matches`, `length` |
| Type | `is string`, `is number`, `is boolean`, `is array`, `is JSON` |
| Presence | `exists`, `not exists`, `is null`, `is empty`, `is not empty`, `is truthy`, `is falsy` |

Expected values can be numbers, `true`, `false`, `null`, quoted text, unquoted text, JSON objects
or arrays (compared by content) and `{{variables}}`. Regular expressions use RE2 syntax.

The response's Tests tab shows every check with **✓ pass** or **✗ FAIL** and the **actual** value.
Click a failed row to see the value in the body. A request without any checks still fails in the
runner if its status is 400 or higher (or a gRPC status other than OK).

### Captures

A capture copies a value from each response into a variable, so the next request can use it. For
example, capture `res.body.token` into `token`, then send `Authorization: Bearer {{token}}`.

| Column | Meaning |
|---|---|
| Variable | The variable name, without braces. |
| From (response) | A target, as for assertions. |
| Scope | **runtime** (this session only), **environment** (saved in the active environment) or **globals**. |

A capture never overwrites a secret variable, and never stores a value that contains `{{`.

### Scripts

A **pre-request script** (Scripts tab) runs on each send before the request is built and can change
its method, URL, headers and body. A **post-response script** (Tests tab) runs after the response
arrived and after the captures. Folders and the collection can have scripts too: pre-request scripts
run from the collection down to the request, post-response scripts from the request up.

```javascript
pm.test("token expires in an hour", () => {
  pm.expect(pm.response.json().expiresIn).to.equal(3600);
});
console.log("logged in as", pm.environment.get("username"));
```

Click **Snippets** for ready-made steps, such as "Status code is 200", "Save a body value as a
variable" or "Sign the request (HMAC-SHA256)". Click **?** for a reference. The editor completes
`pm.`, `bru.`, `req.` and `res.` as you type.

What scripts can use:

- **Postman API:** `pm.environment`, `pm.globals`, `pm.variables`, `pm.collectionVariables`,
  `pm.request`, `pm.response` (with `json()`, `text()`, `headers`, `to.have.status()` and more),
  `pm.test`, `pm.expect`, `pm.sendRequest`, `pm.info` and `pm.visualizer`.
- **Bruno API:** `bru.getEnvVar`, `bru.setEnvVar`, `bru.getVar`, `bru.setVar`, `bru.sendRequest`,
  `bru.sleep` and others; `req.getUrl`, `req.setHeader` and others; `res.getStatus`, `res.getBody`
  and others; `test()` and `expect()`.
- **Also:** `console`, `crypto` (hashes, HMAC, random values), `CryptoJS` (also through
  `require('crypto-js')`), `atob`, `btoa` and `setTimeout`.

`expect()` supports the common Chai assertions, such as `to.equal`, `to.eql`, `to.include`,
`to.have.property`, `to.be.above`, `to.have.lengthOf` and `to.match`.

**Where results go.** Test results appear in the response's Tests tab. Console output and errors
appear in the Log tab.

**The sandbox.** Scripts run in a sandbox on a background thread. They cannot read files, start
programs or load modules. Each run is limited to 1 second of CPU time and 64 MB of memory.
`sendRequest` reaches only http and https URLs, at most 20 times per run.

**Trusting scripts.** A workspace you cloned could contain scripts you have not read. So watt runs
the scripts of a workspace only after you allow it once:

![Script trust prompt](images/consent-scripts.png)

Until then, requests are sent without their scripts and the response says so. The bottom of the
Scripts and Tests tabs shows whether the workspace is trusted, with **Trust scripts** and **Stop
trusting** buttons.

---

## 9. Folder and collection settings

Folders and the collection (the workspace root) can hold settings that every request below them
inherits:

![Collection settings](images/collection-settings.png)

| Setting | How it combines |
|---|---|
| **Auth** | A request whose auth is *Inherit from parent* uses the nearest folder's auth, else the collection's. OAuth 2.0 here has the same fields as on a request, including the redirect URI and PKCE. gRPC requests inherit it too (see [gRPC auth](#auth-1)). |
| **Headers** | Sent with every request below. A request's own header of the same name wins. |
| **Variables** | Above the environment, below runtime variables. The nearest folder wins. |
| **Assertions** | Checked on every response below, next to the request's own. |
| **Pre-request script** | Runs before the request's own, starting at the collection. |
| **Post-response script** | Runs after the request's own, ending at the collection. |
| **Network & TLS** | Redirects, URL encoding, minimum TLS version, client certificate, CA certificate and proxy. Each part is inherited separately. |

Open them from the sidebar (right-click a folder and choose **Folder settings**, or right-click
the empty area for **Collection settings**), or from the request's Auth tab. Folder settings are
saved as `folder.json` in the folder; collection settings as `folder.json` at the workspace root.

![Network and TLS settings](images/network-settings.png)

On a request, the Headers tab's **Auto headers**, the Auth tab, and the response's Tests tab
(**From folders**) show what was inherited and from where.

---

## 10. gRPC

Open a gRPC tab with **Ctrl+Shift+T**, or create a gRPC request in the sidebar.

![gRPC editor and response](images/grpc-unary.png)

### Connecting

- Type the server address as `host:port` in the address field. **Ctrl+L** focuses it. Pasting
  `grpcs://` or `https://` in front sets TLS on; `grpc://` or `http://` sets it off.
- **Plaintext / TLS** switches between a plaintext and a TLS connection.
- **gRPC-Web** calls a gRPC-Web endpoint (for example Envoy, grpcwebproxy, Connect or tonic-web)
  over HTTP instead of a native gRPC channel. gRPC-Web supports unary and server streaming calls.
- You can also paste a whole `grpcurl` command into the address field to import it.

### The schema

watt needs the service definitions to build and read messages. Show or hide the schema pane with
the button at the left of the address bar. Choose the source:

- **Server reflection:** watt asks the server for its services. Both reflection versions
  (`v1` and `v1alpha`) are supported.
- **.proto files:** add `.proto` files and the import paths they need, or `.protoset` descriptor
  sets (`.protoset`, `.pb`, `.desc`, `.binpb`). The standard `google/protobuf` types are built in.

Press **Enter** in the address field, or click **↻**, to reload the schema. The status line shows
how many methods and services were found and how long that took.

The method list shows each service (**SVC**) with its methods. Badges show the call type:
**UNARY**, **SERVER** (server streaming), **CLIENT** (client streaming) and **BIDI**
(bidirectional). Type in the filter box (**Ctrl+F**) to narrow the list, and press **Enter** or
double-click to pick a method.

### The message

When you pick a method, watt fills the **Message** tab with an example of the request message.
Edit it as JSON:

- **Ctrl+Space** completes field names from the message type.
- Errors are underlined, and the footer says **✓ JSON** or where the problem is.
- **Format** (**Shift+Alt+F**) re-indents the JSON. **Template** replaces the message with a
  fresh example; **Ctrl+Z** brings your text back.
- `{{variables}}` work in the message.

**View proto** shows the method and its messages as `.proto` text:

![View proto](images/grpc-view-proto.png)

**Metadata** holds the request headers sent with every call and with reflection. Keys ending in
`-bin` take base64 values. A fixed bearer token or API key is a metadata row, for example
`authorization: Bearer {{apiToken}}`.

### Auth

The **Auth** tab sets how a gRPC call authenticates:

![gRPC Auth tab with OAuth 2.0](images/grpc-auth.png)

| Type | What is sent |
|---|---|
| **Inherit from parent** | The auth of the nearest folder that sets one, else the collection's. This is the default for new gRPC requests. The tab says what applies and where it comes from. |
| **No auth** | Nothing, even if a folder sets auth. Folder headers still go out as metadata. |
| **OAuth 2.0** | An access token, sent as `authorization: <prefix> <token>` metadata. |

OAuth 2.0 works as on the HTTP Auth tab (see [OAuth 2.0](#oauth-20)): the same grants and fields,
including the redirect URI and PKCE, and the same **Get new token** and **Clear token** buttons.
The token always goes in metadata (there is no query parameter in gRPC), and it is also sent with
the reflection request the call makes. Opening a request never sends a token or any other auth:
if the server needs auth for reflection, the method list fills in after the first **Send**. Each call gets a valid token first: from the cache, by refreshing
it, or with a new token request. The response's timing shows that step as **Auth / token**:

![A gRPC call with an OAuth 2.0 token](images/grpc-oauth-response.png)

What gRPC takes from the folders and the collection:

- **OAuth 2.0** and **Basic auth** become `authorization` metadata.
- A folder's **Bearer token** or **API key** is a header, so it is sent as metadata like every
  other folder header.
- **Digest**, **NTLM**, **Negotiate** and **AWS Signature v4** answer HTTP challenges or sign the
  HTTP request, so they cannot apply to gRPC. The Auth tab says so, and the call goes without
  auth.

An `authorization` row of the request's own on the Metadata tab always wins: watt then adds no
token. The collection runner and `watt --run` get tokens for gRPC calls the same way.

**Options:**

![gRPC options](images/grpc-options.png)

| Option | Default | Meaning |
|---|---|---|
| Deadline | 30 s | The call fails with DEADLINE_EXCEEDED after this time. 0 means no deadline. |
| Connect timeout | 20 s | Give up connecting after this time. |
| proto field names | off | Show keys as written in the `.proto` file (`received_at`) instead of lowerCamelCase (`receivedAt`). |
| show default values | on | Show fields that have their default value. |
| drop unknown request fields | off | Drop fields the schema does not know instead of failing. |
| Authority | | Override the `:authority` header. With TLS it is also the server name. |
| User agent | | A prefix for the user agent. |
| Keepalive | 0 (every 5 min during a call) | Seconds between HTTP/2 keepalive pings. A stream whose connection dies without being closed (the server host goes away, a proxy or NAT drops the connection, the PC sleeps) ends with UNAVAILABLE once a ping goes unanswered. 0 pings every 5 minutes while a call is open, the shortest interval gRPC servers accept by default; set a shorter one only if the server allows it. |
| Max message | 0 (unlimited) | The largest message sent or received, in MB. |
| Skip certificate verification | off | Like grpcurl's `-insecure`. |
| Server name | | The name for SNI and the certificate check. |
| CA certificate, Client certificate, Client key | | PEM files for a custom CA and for mutual TLS. |

The **grpcurl ▾** button copies the call as a `grpcurl` command, or imports one from the
clipboard.

### Calling and streaming

**Unary and server streaming.** Click **Send** or press **Ctrl+Enter**. A server stream's messages
appear as they arrive. The **Messages** tab lists each one with its time offset and the gap since
the one before:

![Server streaming messages](images/grpc-stream.png)

**Client streaming and bidirectional.** A message list appears at the left of the editor. Use
**+**, **⧉** (duplicate), **−**, **↑** and **↓** to manage the messages.

- With **Manual** off, **Send** streams every message in the list, then closes the sending side.
- With **Manual** on, you send messages one at a time while responses arrive. **Open stream**
  opens the call. **Send #N** (**Ctrl+Shift+Enter**) sends the selected message, **Send all**
  sends the rest, and **End** tells the server that no more messages follow. **Cancel** (or
  **Esc**) cancels the call. After you send the last message, a copy becomes a new draft so you can
  keep going.

![A manual bidirectional stream](images/grpc-manual-stream.png)

For a manual stream, the waterfall separates the time the stream sat idle and the time you took
(**User-paced**) from the server's time after **End**. Note that the deadline counts from the first
send; set it to 0 for a long interactive session.

### The response

The gRPC response view has the same layout as the HTTP one:

- **Body:** the response messages as JSON. A stream shows each message with its number, time offset
  and size.
- **Headers** (initial metadata), **Trailers** (status and trailing metadata), **Messages**,
  **Tests** and **Log**.
- Errors show the status name, code and message. Rich error details (`google.rpc.Status`) are
  decoded.
- The channel chip in the status strip (`h2c`, `h2 · TLS`, `h2 · mTLS` or `gRPC-Web`) opens the
  channel details.

Assertions work on gRPC too, for example `res.status eq OK` or `res.messages[0].index eq 0`.

---

## 11. WebSocket

Open a WebSocket tab with **Ctrl+Alt+T**, or create one in the sidebar.

![WebSocket](images/websocket.png)

1. Enter a `ws://` or `wss://` URL (http and https URLs work too).
2. Click **Connect**, or press **Enter** in the URL field or **Ctrl+Enter**. The timing waterfall
   shows the upgrade handshake.
3. Type a message on the **Message** tab. Choose **JSON** (watt checks it before sending) or
   **Text**. Press **Ctrl+Enter** or click **Send**. `{{variables}}` are filled in.
4. **Disconnect** closes the connection normally (close code 1000).

The **Messages** list shows sent (↑) and received (↓) messages with their time offset and size.
Show **All**, **Sent** or **Received**, filter by text, or **Clear** the log. Select a message to
see it below, with JSON formatted.

The **Handshake** tab shows the upgrade request and response and the connection details.

On the editor side:

- **Headers** are sent with the upgrade request. To ask for a subprotocol, add a
  `Sec-WebSocket-Protocol` header.
- **Auth** can inherit from the folder, or use a bearer token or basic auth.
- **Docs** holds notes.

watt sends text frames and answers the server's pings automatically.

---

## 12. Server-Sent Events

When a response has the type `text/event-stream`, the Body tab becomes **Events** and lists each
event as it arrives:

![Server-Sent Events](images/response-events.png)

- The columns show the event number, its time offset, the event name (`message` by default), its
  id, size and data.
- Select an event to see its data below, formatted when it is JSON. Until you select one, the
  newest is shown.
- Type in the filter box to show only matching events. `event:<name>` matches an event name
  exactly.
- **Raw** shows the stream exactly as received. **Copy data** copies the selected event.

A stream is not cut off by the request timeout. Press **Esc** to stop it; the events that arrived
are kept.

---

## 13. The collection runner

The runner sends every request of a folder or the whole collection, in order, checks every
response, and measures response times. It can also put load on a server.

Open it by right-clicking a folder and choosing **Run folder**, or by right-clicking the empty area
of the tree and choosing **Run collection**. The runner opens as a tab.

![Collection runner](images/runner.png)

### Setting up a run

The panel at the left holds the run settings. Click **«** to hide it.

- **Environment** picks the environment for this run. It does not change the workspace's active
  environment.
- **REQUESTS** lists the requests. Untick the ones to skip. **All** and **None** tick or untick
  all of them.
- **Order.** Drag requests, or use **▲** and **▼** (**Alt+Up**, **Alt+Down**), to change the order.
  watt warns you when a request uses a variable before the request that captures it, as in the
  screenshot. A custom order is saved in `run-order.json`, which the command line uses too. **↺**
  goes back to the sidebar's order.
- **Filter** by tag or name: `smoke -slow` runs requests tagged `#smoke` and skips those tagged
  `#slow`. Tags are `#words` in a request's Docs and its folder names.

| Setting | Default | Meaning |
|---|---|---|
| Iterations | 1 | How many times to run the list. With a data file, one iteration per row. |
| Delay (ms) | 0 | A pause before every request except the first. |
| Parallel | 1 | How many workers run iterations at the same time (up to 64). |
| Duration (s) | 0 | Above 0, keep running for this long. Iterations then becomes a maximum. |
| Profile | Fixed | **Fixed**: all workers from the start. **Ramp**: workers join one by one over the ramp time. **Peak**: ramp up, hold, ramp down. **Spike**: a quarter of the workers throughout, all of them in the middle fifth of the run. Peak and Spike need a duration. |
| Ramp (s) | 0 | The ramp-up time. |
| Thresholds | | Pass/fail limits for the whole run, for example `p95<200 err<1%`. Metrics: `avg`, `min`, `max`, `p50`, `p90`, `p95`, `p99`, `err` (percent failed) and `rps`. |
| Data file | | A CSV file with a header row, or a JSON array of objects. Each column becomes a `{{variable}}`; iteration *n* uses row *n*. **Preview** shows the rows. |
| Stop on first failure | off | End the run at the first failed request. |
| Carry cookies between requests | on | Cookies set during the run are sent by later requests in the run. The run never uses or changes the stored cookie jar. |
| Keep variable values | on | Values captured during the run stay in the workspace afterward. |

The line under **Run** shows the plan, for example "9 requests x 10 iterations = 90 sends, 2 at a
time". Your settings are remembered per folder.

Click **Run** or press **Ctrl+Enter**. **Esc** stops a run. If the requests have scripts, network
settings or files that need your approval, the runner asks before it starts.

### Results

The strip at the top shows **PASSED**, **FAILED**, **REQUESTS**, **DURATION**, the response-time
statistics (**AVG**, **P50**, **P90**, **P95**, **P99**, **MIN**, **MAX**, **STD DEV**),
**THROUGHPUT**, **ASSERTS** and **RECEIVED**. The line below adds the average time to first byte,
DNS, connect and TLS, and how many new connections were opened. Response times include neither
scripts nor setup.

A request passes when it was sent, every assertion and script test passed, and no script failed. A
request without checks fails on an HTTP status of 400 or more, or a gRPC status other than OK.

Show **All**, **Passed**, **Failed** or **Skipped** results, in one of four views:

- **Results:** every send in order, with its iteration, request, status, time, script time, size
  and assertions. Short runs also list each check. Select a row to see the response, headers,
  request, timing, tests, variables and console output below. Double-click to open the request with
  this run's response.
- **By request:** count, failures, average, minimum, p50, p95 and maximum for each request. The
  **Δ P50** column compares with the last run that had the same plan.

  ![By request](images/runner-by-request.png)

- **Over time:** response time (p50 and p95) and throughput during the run, with the number of
  active workers.

  ![Over time](images/runner-over-time.png)

- **Failures:** one row per distinct failure, with how many sends and which iterations it hit.
  Click a row to list its results.

  ![Failures](images/runner-failures.png)

**Run again** (**Ctrl+Enter**) repeats the run. **Rerun failed** (**Ctrl+Shift+Enter**) reruns only
the failed iterations, with their data rows and the requests whose captures they need.
**History** lists the last 12 runs of this folder. **Export** saves an **HTML report**, **JSON** or
**JUnit XML** for CI. Exported reports mask credentials. **Reset** clears the results.

---

## 14. Running from the command line

`watt --run` runs a folder headless, without opening a window, for example in a CI pipeline:

```
watt.exe --run <folder or file.req.json> [options]
```

```
> watt.exe --run Products --env Local --iterations 3
watt run Products (environment Local): 3 request(s) x 3 iteration(s)

Iteration 1/3
  ok    GET    Get product                        200 1.5 ms
  ok    GET    List products                      200 0.41 ms
  ok    GET    Missing product                    404 0.44 ms
...
9 passed, 0 failed, 9 requests in 10.6 ms; asserts 33 / 33; 3.3 KB received
response time: avg 0.51 ms, min 0.25 ms, p50 0.43 ms, p90 0.67 ms, p95 1.1 ms, p99 1.4 ms, max 1.5 ms, std dev 0.36 ms; throughput 849.5 / s
average first byte (TTFB) 0.35 ms, DNS 0.01 ms, connect 0.42 ms (1 new connection); setup 0.59 ms (not in the times)
```

| Option | Meaning |
|---|---|
| `--workspace <dir>` | The workspace. By default, the nearest parent folder that is a workspace. A relative folder to run is looked up in it. |
| `--env <name>` | The environment. By default, the workspace's active one. |
| `--iterations <n>`, `-n <n>` | Number of iterations (default 1, or one per data row). |
| `--delay <ms>` | Pause before every request except the first. |
| `--data <file>`, `-d <file>` | A CSV or JSON data file. |
| `--filter "<tags>"`, `--tags` | Run only requests with these tags, for example `"smoke -slow"`. |
| `--parallel <n>` | Number of parallel workers. |
| `--duration <s>` | Keep running for this many seconds. |
| `--ramp-up <s>` | Ramp-up time. |
| `--profile fixed\|ramp\|peak\|spike` | The load profile. |
| `--threshold "<spec>"` | Pass/fail limits, for example `"p95<200 err<1%"`. |
| `--bail` | Stop at the first failure. |
| `--no-cookies` | Do not carry cookies between requests. |
| `--trust-scripts` | Run the workspace's scripts for this run only. |
| `--reporter-junit <file>`, `--reporter-json <file>`, `--reporter-html <file>` | Write reports. |
| `--quiet` | Print only the failures and the summary. |

**Exit codes:** `0` when everything passed, `1` when a request failed or a threshold was missed,
and `2` for a usage or setup error. Run `watt.exe --run` without a folder to see all options.

The command line never asks questions. Scripts run only with `--trust-scripts` or if you trusted
the workspace in the app. Files outside the workspace and Windows environment variables are used
only if you approved them in the app; otherwise the requests that need them are not sent and the
run reports why.

---

## 15. Mock server

A mock server answers requests with the examples you saved, so you can work against an API that
does not exist yet or is not reachable.

1. Send a request and save its response with **Examples ▾ > Save this response as example…**.
2. Right-click the folder and choose **Start mock server**, or click **+** in the **MOCK SERVERS**
   section of the sidebar.
3. The mock server opens in a tab and starts on `127.0.0.1` with a free port.

![Mock server](images/mock-server.png)

- **Routes** has one route per saved HTTP request in the folder: its method and URL path. Path
  segments like `:id`, and segments with an undefined variable, match any value. A route without
  an example answers **501** until you save one. Double-click a route to copy its mock URL.
- **Request log** lists every request the mock received, the route and example it matched, the
  status and how long it took.
- While the mock runs, `{{mock}}` holds its base URL, so a request can send to `{{mock}}/api/...`.
- When a route has several examples, pick one with `?__example=<name>` or the
  `X-Mock-Example: <name>` header. Otherwise the first 2xx example is used.
- **Delay** adds milliseconds before each response. A request can set its own with
  `?__delay=<ms>` or `X-Mock-Delay: <ms>`.
- Unmatched paths answer **404** with the list of routes.
- **Reload routes** reads the requests and examples again. Saving a new example reloads by itself.

By default, a mock listens only on `127.0.0.1`, so other computers cannot reach it. Binding it to
another address asks for your approval first. The **MOCK SERVERS** section lists running mocks;
right-click one to stop it, copy its URL or show its folder.

---

## 16. Importing and exporting

### Importing

Click **Import** at the top of the sidebar, or right-click a folder and choose **Import here**:

![Import menu](images/menu-import.png)

| Source | What is imported |
|---|---|
| **Postman collection (v2.0 / v2.1)** | Requests, folders, auth (basic, bearer, API key, digest, NTLM, AWS v4, OAuth 2.0), collection and folder variables, scripts. Postman environment files are accepted too. An OAuth 2.0 redirect URI is kept when it is a loopback address; Postman's own callback (`https://oauth.pstmn.io/v1/callback`) cannot be received by watt, so it is dropped and the default is used. |
| **Insomnia export (v4 JSON)** | Requests, folders and environments. |
| **Bruno collection folder** | Requests, folders and environments. Choose the folder that holds `bruno.json`. |
| **OpenAPI 3 / Swagger (JSON or YAML)** | One request per operation, in folders by tag. Swagger 2 is supported. |
| **HAR file** | The requests in a browser HAR 1.2 recording. |
| **cURL command** | One request. Paste the command (bash, cmd or PowerShell). |
| **Paste text or URL** | Any of the documents above as text, a curl command, or an `https://` URL to fetch one from. |

![Import cURL](images/import-curl.png)

You can also drag a collection file onto the tree. After an import, watt reports what it skipped
and why. If imported requests use variables that are not defined, a notice offers to define them.
Imported environments are added to the workspace. Imported scripts run only after you trust the
workspace.

### API specs

The **API SPECS** section of the sidebar keeps OpenAPI documents with the workspace. Click **+** to
add a spec; it is copied into the workspace's `specs` folder. Click a spec to preview its
operations. **Sync requests** creates a request for each operation; later syncs add new operations
and keep requests you edited. Requests for operations that left the spec are reported, never
deleted.

### Exporting

- Right-click a folder or the collection and choose **Export as Postman collection…** to save a
  Postman v2.1 collection. OAuth 2.0 settings are exported in full, including the redirect URI,
  PKCE, audience, client authentication and where the token goes. gRPC requests are left out.
- **Copy as cURL** (sidebar) or **Copy as** (request editor) copies a request as a command line or
  code. **Copy folder as cURL** copies a whole folder.
- **Copy as grpcurl** copies a gRPC call.
- In the history, **Copy as cURL** copies a request exactly as it was sent.

---

## 17. Cookies

watt keeps a cookie jar per workspace. Responses add cookies to it (`Set-Cookie`), and later
requests that match send them, like a browser. Open it with the cookie button (🍪) next to the
environment, from the workspace menu, or from a request's Cookies tab:

![Cookies](images/cookies.png)

- Pick a domain on the left, or filter by domain, name or value.
- Select a cookie to edit its name, value, domain, path, expiry, SameSite, Secure, HttpOnly and
  Subdomains. Expiry takes `session`, a date, or a relative time such as `+30m`, `+2h` or `+7d`.
- **New cookie**, **Add from Set-Cookie…** (paste a header), **Copy as Set-Cookie** and
  **Delete** manage single cookies. **Delete domain** and **Clear all** remove many at once.

The jar is stored in the workspace's private `.watt\cookies.json`, encrypted for your Windows
account, and never goes into git. A request can stop using the jar on its Cookies or Options tab.

---

## 18. Security and approvals

A workspace is a folder of files you may have cloned from anywhere. watt makes sure such a
workspace cannot quietly read your files, read your Windows environment variables, sign in as you,
send your credentials to other servers, or run scripts. Each of these needs your approval once per
workspace:

| watt asks before... | Because |
|---|---|
| Running the workspace's **scripts** | Scripts can read and change your requests and variables. |
| Reading a **Windows environment variable** (`{{process.env.NAME}}`) | It is outside the workspace and may hold secrets. |
| **Uploading a file** from outside the workspace | It could be any file on your computer. |
| Loading a **gRPC schema** from outside the workspace or from a network share | The same. |
| Signing in with your **Windows account** (NTLM or Negotiate without a user name) | It identifies you to the server. Asked per server. |
| Using a **proxy** set in the workspace | A proxy sees your requests, including headers. |
| Trusting a **CA certificate** set in the workspace | It could let someone read your HTTPS traffic. Changing the file revokes the approval. |
| Presenting a **client certificate** set in the workspace | It identifies you to servers. |
| Sending **credentials on redirects** to other hosts | A redirect could hand your token to another server. |
| Binding a **mock server** to an address other than `127.0.0.1` | Other computers could read your examples. |

Approvals are stored with your Windows account in `%APPDATA%\watt`, never in the workspace, so
nothing in a workspace can approve itself. While watt waits for your answer, the request is not
sent and the time is not counted.

Other protections:

- Secret variables, client certificate passphrases and the cookie jar are encrypted for your Windows
  account and kept out of git.
- HTTP requests reach only `http` and `https` URLs, also after redirects.
- A capture never overwrites a secret and never stores a value containing `{{`, so a hostile
  response cannot make the next request leak a secret.
- The history does not record the final URL after OAuth or API-key query values were added.
- The HTML preview runs no scripts and fetches nothing.

---

## 19. Keyboard shortcuts

### Everywhere

| Keys | Action |
|---|---|
| Ctrl+Enter | Send the request; run the runner; send a WebSocket message. |
| Esc | Cancel the request in flight; stop a run. |
| Ctrl+S | Save. |
| Ctrl+T, Ctrl+N | New HTTP tab. |
| Ctrl+Shift+T | New gRPC tab. |
| Ctrl+Alt+T | New WebSocket tab. |
| Ctrl+W, Ctrl+F4 | Close the tab. |
| Ctrl+Tab, Ctrl+Shift+Tab | Next and previous tab. |
| Ctrl+L | Focus the URL or address. |
| Ctrl+P | Quick open a saved request. |
| Ctrl+B | Hide or show the sidebar (in the JSON body: Beautify). |
| Ctrl+Shift+E | Focus the sidebar filter. |
| Ctrl+Shift+F | Focus the sidebar filter (in the response body: JSONPath filter; in the JSON body: Beautify). |

### Request editor

| Keys | Action |
|---|---|
| Enter (in the URL) | Send. |
| Alt+Down (in the URL) | Open the method list. |
| Ctrl+Up, Ctrl+Down (in the URL) | Previous and next method. |
| Ctrl+F, Ctrl+H | Find, replace. |
| F3, Shift+F3 | Next and previous match. |
| Ctrl+Space | Complete (scripts, GraphQL, gRPC fields). |
| Ctrl+Shift+V | Docs: switch between Edit and Preview. |
| Tab, Shift+Tab, Enter | Move between table cells. |
| Del, Ctrl+Backspace | Delete a table row. |
| Ctrl+Z, Ctrl+Y | Undo, redo. |

### gRPC

| Keys | Action |
|---|---|
| Ctrl+F | Filter the method list. |
| Shift+Alt+F | Format the message. |
| Ctrl+Shift+Enter | Manual stream: send the selected message. |

### Response

| Keys | Action |
|---|---|
| Ctrl+F | Find in the body. |
| Ctrl+Shift+F | JSONPath filter. |
| Ctrl+C | Copy the selection or selected rows. |

### Sidebar

| Keys | Action |
|---|---|
| Enter | Open in a permanent tab. |
| F2 | Rename. |
| Ctrl+D | Duplicate. |
| Ctrl+C, Ctrl+V | Copy, paste. |
| Del | Delete (to the Recycle Bin). |
| Ctrl+Z | Undo a delete. |
| Down, Enter, Esc (in the filter) | Go to the best match, open it, clear the filter. |

### Runner

| Keys | Action |
|---|---|
| Ctrl+Enter | Run. |
| Ctrl+Shift+Enter | Rerun failed. |
| Esc | Stop. |
| Space | Tick or untick a request. |
| Alt+Up, Alt+Down | Move a request. |

---

## 20. Where watt stores things

| Location | Contents |
|---|---|
| The workspace folder | Requests (`*.req.json`), folder settings (`folder.json`), environments, globals (`watt.json`), `run-order.json`, `specs`. Meant for git. |
| `<workspace>\.env` | Your personal `{{process.env.NAME}}` values. Not in git. |
| `<workspace>\.watt\` | Personal data, readable only by you and not in git: history, kept responses, encrypted secrets, encrypted cookies, examples, GraphQL schemas, the active environment, and the session (open tabs and drafts). |
| `%APPDATA%\watt\` | Your approvals per workspace, and runner history. |
| `HKEY_CURRENT_USER\Software\watt` | Window size and position, sidebar layout, recent workspaces and similar preferences. |

To start over with a workspace's personal data, close watt and delete its `.watt` folder. To reset
watt itself, delete `%APPDATA%\watt` and the registry key.

---

## 21. Troubleshooting

**"Not sent: {{name}} is not defined".** The request uses a variable that has no value in the active
environment, its folders or the globals. Check that the right environment is active, define the
variable, or click **Send as written**.

**Scripts do not run.** The response says "scripts not run (workspace not trusted)". Click **Trust
scripts** at the bottom of the Scripts or Tests tab, or answer **Yes** when watt asks.

**A secret shows a warning.** Secrets are encrypted for one Windows user on one computer. After
moving a workspace to another PC or user, enter the secret values again in the environments
dialog.

**A gRPC schema does not load.** Check the address and whether the server uses TLS: the status line
suggests switching between **Plaintext** and **TLS** when the handshake fails. If the server has no
reflection, choose **.proto files** and add the files and their import paths.

**The sign-in page says the redirect URI does not match** (`redirect_uri_mismatch`, "invalid
redirect URI"). The provider accepts only the exact redirect URI registered for the app. Set the
**Redirect URI** on the Auth tab to a fixed loopback address, such as
`http://127.0.0.1:8765/callback`, and register the same URI with the provider. The status line
shows the URI watt listened on during the last attempt.

**"OAuth 2.0: … authorize first".** A request with the authorization code grant needs you to sign
in once: click **Get new token** on its Auth tab. `watt --run` cannot open a browser, and tokens are
never written to disk, so automated runs need the client credentials or password grant.

**A stream stays open after the server ended it.** When a server ends a call, it sends a status,
and the stream ends at once. If the stream stays open, either the server never finished the call
(removing a subscriber from a list does not end the call; the handler has to return), or the
connection died without a close ever reaching watt. watt notices a dead connection when a ping
goes unanswered, and the call ends with UNAVAILABLE "the connection stopped responding": about
20 seconds after the last message when messages were arriving, otherwise at the next keepalive
ping (within about 5 minutes by default, or sooner with a shorter **Keepalive** on the Options tab,
if the server allows it). **Cancel** ends the stream at any time.

**gRPC-Web: "no client or bidi streaming".** gRPC-Web supports only unary and server streaming
calls. Turn **gRPC-Web** off to call the server directly. If the address is a native gRPC port,
use the server's gRPC-Web address instead.

**A long gRPC stream ends with DEADLINE_EXCEEDED.** The deadline (30 seconds by default) counts from
the start of the call. Set it to 0 on the **Options** tab for long or interactive streams.

**A runner request fails without assertions.** A request without its own checks fails when the
status is 400 or more. Add an assertion such as `res.status eq 404` if that status is expected.
Also check assertions inherited from folders and the collection, shown under **From folders** on
the Tests tab.

**The HTML preview looks plain.** Install the Microsoft Edge WebView2 runtime to get the full
preview.

**The workspace changed on disk.** watt reloads changed files. If a tab with unsaved edits was
changed on disk, decide which version to keep: **Ctrl+S** keeps yours, closing the tab without
saving takes the one on disk.
