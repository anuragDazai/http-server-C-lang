# Mini HTTP Server

A small C project for learning how to build an HTTP server on Windows using
Winsock. The server listens on port `8080` and responds to client connections
with the contents of `public/index.html`.

## Requirements

- Windows
- GCC from the MinGW-w64 toolchain

## Build

From the project root, run:

```powershell
gcc -Wall -Wextra -o server.exe server.c -lws2_32
```

The `-lws2_32` option links the Windows Sockets library.

## Run

Start the server from the project root so it can find `public/index.html`:

```powershell
.\server.exe
```

Then open <http://localhost:8080> in a browser. Stop the server with `Ctrl+C`.

## Current limitations

- Every request receives the same `index.html`; request paths and HTTP methods
  are not routed.
- Other static files, such as CSS, are not served.
- This is a learning project, not a production-ready HTTP server.

## Project layout

- `server.c` - Winsock startup, listening socket, and basic HTTP response
- `public/index.html` - HTML page returned by the server
- `.github/workflows/build.yml` - Windows CI build
