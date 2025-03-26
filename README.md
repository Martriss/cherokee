# Cherokee HTTP Server

A simple HTTP server implementation in C, conforming to a simplified version of the HTTP/1.1 protocol as defined in RFC2616. Includes a practical Todo API example.

## Features

- Asynchronous handling of multiple client connections using select
- Support for HTTP methods: GET, HEAD, POST, PUT, DELETE
- Static file serving with appropriate content types
- Directory listing
- Custom route handlers and middleware
- JSON API with full CRUD capabilities
- Comprehensive documentation via Doxygen
- Unit and integration testing

## Building

```bash
make            # Default build
make debug      # Debug build with additional information
make release    # Optimized release build
```

## Running

```bash
./bin/server [options]
```

Options:
- `-p, --port PORT` - Port to listen on (default: 8080)
- `-r, --root DIR` - Root directory for static files (default: ./www)
- `-h, --help` - Show help message

## Todo API

The server includes a full RESTful Todo API example:

- `GET /api/todos` - List all todos
- `GET /api/todos/{id}` - Get a specific todo by id
- `POST /api/todos` - Create a new todo
- `PUT /api/todos/{id}` - Update a todo
- `DELETE /api/todos/{id}` - Delete a todo

### Testing the API

```bash
# Run all tests
make run-tests

# Run API tests with curl
./test.sh

# Check for memory leaks (macOS only)
./memcheck.sh
```

## Documentation

Generate and access documentation:

```bash
# Generate HTML documentation and man pages
make doc

# Use man pages directly (without installation)
man -M $(PWD)/doc/man server_run

# Install man pages (requires sudo)
sudo make install-man

# Setup MANPATH for temporary use
make setup-manpath

# Clean documentation
make doc-clean
```

## Architecture

The server is designed with these components:

- **Main** - Server configuration and startup
- **Server** - Core server loop and client handling
- **HTTP Parser** - Parsing HTTP requests and generating responses
- **Request Handler** - Routing requests and serving static/dynamic content
- **API Routes** - Define and manage API endpoints
- **Todo API** - Implementation of the todo list functionality

## Performance Considerations

- Uses non-blocking I/O with select for handling multiple connections
- Minimizes memory allocations where possible
- Implements proper cleanup to prevent resource leaks