# C HTTP Server

A simple HTTP server implementation in C, conforming to a simplified version of the HTTP/1.1 protocol as defined in RFC2616.

## Features

- Asynchronous handling of multiple client connections using select
- Support for HTTP methods: GET, HEAD, POST, PUT, DELETE
- Static file serving with appropriate content types
- Directory listing
- Custom route handlers
- JSON API examples

## Building

```bash
make
```

For a debug build with additional information:

```bash
make debug
```

For an optimized release build:

```bash
make release
```

## Running

```bash
./bin/server [options]
```

Options:
- `-p, --port PORT` - Port to listen on (default: 8080)
- `-r, --root DIR` - Root directory for static files (default: ./www)
- `-h, --help` - Show help message

## API Example

The server includes an example API endpoints:

1. `/api/hello` - Returns a simple JSON greeting message

### Testing the API

You can test the API endpoints using the 'test.sh' script.

## Architecture

The server is designed with these components:

- **Main** - Server configuration and startup
- **Server** - Core server loop and client handling
- **HTTP Parser** - Parsing HTTP requests and generating responses
- **Request Handler** - Routing requests and serving static/dynamic content

## Performance Considerations

- Uses non-blocking I/O with select for handling multiple connections
- Minimizes memory allocations where possible
- Implements proper cleanup to prevent resource leaks
