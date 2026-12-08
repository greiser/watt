# Changelog

## 1.0.3

Security fixes. Each needs a workspace, collection or server prepared by someone else, plus an
action by the user.

- Copy as curl on a folder or workspace writes each request's name into a `#` (or `REM`) comment
  above its command. A name with a line break (from a cloned workspace or an imported collection)
  could end that comment and add its own commands to the pasted script. Line breaks and other
  control characters in the name now become spaces.
- Copy as PowerShell notes a repeated header in a `#` comment, which a header name with a line
  break could end in the same way. Copy as code now leaves out any header whose name or value
  has a line break (such a header is never sent either) and keeps the note on one line.
- Reveal in Explorer, Open folder and Open in Terminal started `explorer.exe`, `wt.exe` and
  `cmd.exe` by name. Windows looks for such a program in the current directory first, so with
  watt started from a shell inside a cloned folder (`cd repo`, `watt .`), a program of that name
  planted in the folder could run. They are now started by full path, and watt moves its own
  current directory to Documents at start-up, after making the paths given to it absolute.
- Without the Edge WebView2 runtime, the HTML Preview, the Visualize tab and the docs Preview
  fall back to a simple renderer, which loaded the images a page refers to. An image at
  `file://host/share/...` made Windows connect to that host and sign in with the user's
  credentials (NTLM). The simple renderer now opens nothing a page refers to, apart from
  `data:` images, as the Edge preview already did.
- The copyright notice (LICENSE, and the version information of `watt.exe`) names Greg Reiser.

## 1.0.2

Bug fix.

- A gRPC stream whose connection dies without being closed (the server host goes away, a proxy or
  NAT drops the connection) no longer stays open forever. watt now sends HTTP/2 keepalive pings
  while a call is open (every 5 minutes unless the Keepalive option says otherwise) and times every
  ping, so such a call ends with UNAVAILABLE "the connection stopped responding": about 20 seconds
  after its last message when messages were arriving, otherwise at the next ping.

## 1.0.1

Bug fixes.

- The timing panel no longer flickers while a gRPC stream runs. Custom-drawn parts of the window
  (the timing panel, the status line, the tab strips) are now drawn off-screen and shown whole, so
  no half-drawn frame reaches the screen.
- During a gRPC call sent again, the timing panel switches to the call's live progress as soon as
  the first message arrives, instead of showing the previous run's figures (for example those of a
  TLS failure) until the call ends.
- The timing panel of a gRPC call whose previous run had a Reflection or Auth / token row shows
  the gRPC phases while it waits or after a cancel, not the HTTP ones.

## 1.0.0

First release of the Web API Testing Toolkit (watt) for Windows 10 and 11 (64-bit).

- REST over HTTP/1.1 and HTTP/2, gRPC (all four call types, reflection, `.proto` files, gRPC-Web),
  WebSocket, Server-Sent Events and GraphQL.
- Elapsed time on every response, with a phase waterfall, connection reuse, TLS and certificate
  details.
- Workspaces as folders of JSON files with folder and collection inheritance, environments,
  encrypted secrets, and history with full responses.
- Basic, Bearer, Digest, NTLM, Negotiate, AWS Signature v4 and OAuth 2.0 authentication; client
  certificates, custom CAs and proxies.
- Assertions, captures, and pre-request / post-response scripts with the Postman and Bruno APIs.
- Collection runner with data files, load profiles and latency percentiles, also from the command
  line (`watt --run`) with JUnit, JSON and HTML reports.
- Mock server from saved example responses.
- Import from Postman, OpenAPI and curl; copy as curl and as code in eight languages.
