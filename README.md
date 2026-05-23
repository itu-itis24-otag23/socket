# Winsock HTTP Socket Server

This project is a tiny HTTP server written in C for Windows. It listens on port 8080, reads a browser request, and sends back a fixed HTML page.

## What It Does

- Opens a TCP socket on `localhost:8080`
- Accepts a browser connection
- Reads the HTTP request
- Sends a simple `HTTP/1.1 200 OK` response
- Closes the connection and waits for the next one

## Why This Project Exists

This is a learning project for basic networking. It shows how sockets, TCP, and HTTP work at a low level without using a web framework.

## Requirements

- Windows
- A C compiler such as GCC or MSVC

## Build and Run

### GCC

```bash
gcc main.c -o server -lws2_32
```

### Run

```bash
server.exe
```

Then open this address in your browser:

```text
http://localhost:8080
```

## Files

- `main.c` - the server source code
- `README.md` - project overview and usage notes

## Notes

This server is intentionally minimal. It is useful for learning, but it is not a production-ready web server.