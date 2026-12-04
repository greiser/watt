# Changelog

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
