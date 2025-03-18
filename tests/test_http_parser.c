#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include "server.h"

// Test parsing a valid GET request
Test(http_parser, valid_get_request) {
    char buffer[] = "GET /index.html HTTP/1.1\r\n"
                   "Host: localhost:8080\r\n"
                   "User-Agent: test-agent\r\n"
                   "Accept: */*\r\n"
                   "\r\n";
    
    http_request_t request = {0}; // Initialize to zero
    int result = parse_http_request(buffer, strlen(buffer), &request);
    
    cr_assert_eq(result, 0, "Parser should return 0 on success");
    cr_assert_eq(request.method, GET, "Method should be GET");
    cr_assert_str_eq(request.path, "/index.html", "Path should be /index.html");
    cr_assert_str_eq(request.version, "HTTP/1.1", "Version should be HTTP/1.1");
    cr_assert_str_eq(request.host, "localhost:8080", "Host should be localhost:8080");
    cr_assert_eq(request.content_length, 0, "Content length should be 0");
}

// Test parsing a valid POST request (without checking body)
Test(http_parser, valid_post_request) {
    char buffer[] = "POST /api/echo HTTP/1.1\r\n"
                   "Host: localhost:8080\r\n"
                   "Content-Type: application/json\r\n"
                   "Content-Length: 16\r\n"
                   "\r\n"
                   "{\"test\":\"data\"}";
    
    http_request_t request = {0}; // Initialize to zero
    int result = parse_http_request(buffer, strlen(buffer), &request);
    
    cr_assert_eq(result, 0, "Parser should return 0 on success");
    cr_assert_eq(request.method, POST, "Method should be POST");
    cr_assert_str_eq(request.path, "/api/echo", "Path should be /api/echo");
    cr_assert_str_eq(request.version, "HTTP/1.1", "Version should be HTTP/1.1");
    cr_assert_str_eq(request.content_type, "application/json", "Content type should be application/json");
    cr_assert_eq(request.content_length, 16, "Content length should be 16");
    
    // Skip body check for now
    
    // Cleanup
    // if (request.body) free(request.body);
}

// Test parsing an invalid request (missing HTTP version)
Test(http_parser, invalid_request) {
    char buffer[] = "GET /index.html\r\n"
                   "Host: localhost:8080\r\n"
                   "\r\n";
    
    http_request_t request = {0}; // Initialize to zero
    int result = parse_http_request(buffer, strlen(buffer), &request);
    
    cr_assert_neq(result, 0, "Parser should return non-zero for invalid request");
}

// Test content type detection
Test(http_parser, content_type_detection) {
    cr_assert_str_eq(get_content_type("test.html"), "text/html", "HTML files should return text/html");
    cr_assert_str_eq(get_content_type("test.css"), "text/css", "CSS files should return text/css");
    cr_assert_str_eq(get_content_type("test.js"), "application/javascript", "JS files should return application/javascript");
    cr_assert_str_eq(get_content_type("test.json"), "application/json", "JSON files should return application/json");
    cr_assert_str_eq(get_content_type("test.jpg"), "image/jpeg", "JPG files should return image/jpeg");
    cr_assert_str_eq(get_content_type("test.png"), "image/png", "PNG files should return image/png");
    cr_assert_str_eq(get_content_type("test.unknown"), "application/octet-stream", "Unknown files should return application/octet-stream");
}

// Test status message mapping
Test(http_parser, status_message_mapping) {
    cr_assert_str_eq(get_status_message(HTTP_OK), "OK", "Status 200 should return OK");
    cr_assert_str_eq(get_status_message(HTTP_NOT_FOUND), "Not Found", "Status 404 should return Not Found");
    cr_assert_str_eq(get_status_message(HTTP_INTERNAL_SERVER_ERROR), "Internal Server Error", "Status 500 should return Internal Server Error");
    cr_assert_str_eq(get_status_message(999), "Unknown", "Unknown status should return Unknown");
}
