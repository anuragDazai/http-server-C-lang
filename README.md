# Mini HTTP Server

A small C project for learning how to build an HTTP server on Windows. The
current program initializes Winsock, creates an IPv4 TCP socket, and closes it.
It does not yet listen for connections or serve the files in `public/`.

## Requirements

- Windows
- GCC with the MinGW-w64 toolchain

## Build

From the project root, run:

```powershell
gcc server.c -o server.exe -lws2_32
```

## Run

```powershell
.\server.exe
```

The program reports whether Winsock initialization and socket creation
succeeded, then exits.

## Project layout

- `server.c` - Winsock startup and TCP socket setup
- `public/` - HTML and CSS files for the intended site
- `.github/workflows/build.yml` - Windows CI build
