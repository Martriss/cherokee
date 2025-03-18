# HTTP Server Unit Tests

This directory contains unit tests for the HTTP server using the Criterion testing framework.

## Test Files

- `test_http_parser.c`: Tests for HTTP request parsing, content type detection, and status message mapping
- `test_request_handler.c`: Tests for request routing, static file serving, and directory listing
- `test_server.c`: Tests for server initialization, client handling, and cleanup

## Running Tests

To build and run all tests:

```bash
make run-tests
```

To build tests without running them:

```bash
make test
```

To clean up test files:

```bash
make clean-tests
```

## Adding New Tests

To add a new test:

1. Create a test file in the `tests/` directory (e.g., `test_new_component.c`)
2. Include the necessary headers:
   ```c
   #include <criterion/criterion.h>
   #include <criterion/new/assert.h>
   #include "server.h"
   ```
3. Create test cases using the `Test()` macro:
   ```c
   Test(group_name, test_name) {
       // Test code
       cr_assert(...);
   }
   ```
4. Optionally create test suites with setup and teardown functions:
   ```c
   TestSuite(suite_name, .init = setup_func, .fini = teardown_func);
   ```

The Makefile will automatically find and build new test files.

## Dependencies

- [Criterion](https://github.com/Snaipe/Criterion): Modern C testing framework
- Your system must have Criterion installed to run the tests

## Test Coverage

These tests cover:
- HTTP request parsing
- Content type detection
- Request routing
- Static file serving
- Directory listing
- Server initialization
- Client connection handling
- Error handling
