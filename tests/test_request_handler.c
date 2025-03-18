#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include "server.h"
#include <sys/stat.h>
#include <unistd.h>

// Set up a test directory for file operations
static void setup_test_files(void) {
    // Create test directories
    mkdir("./test_www", 0755);
    mkdir("./test_www/css", 0755);
    mkdir("./test_www/js", 0755);
    
    // Create test files
    FILE *index_file = fopen("./test_www/index.html", "w");
    if (index_file) {
        fputs("<html><body>Test Index</body></html>", index_file);
        fclose(index_file);
    }
    
    FILE *css_file = fopen("./test_www/css/style.css", "w");
    if (css_file) {
        fputs("body { color: black; }", css_file);
        fclose(css_file);
    }
    
    FILE *js_file = fopen("./test_www/js/script.js", "w");
    if (js_file) {
        fputs("console.log('test');", js_file);
        fclose(js_file);
    }
}

// Clean up the test directory
static void teardown_test_files(void) {
    unlink("./test_www/js/script.js");
    unlink("./test_www/css/style.css");
    unlink("./test_www/index.html");
    rmdir("./test_www/js");
    rmdir("./test_www/css");
    rmdir("./test_www");
}

// Custom route handler for testing
static void test_api_handler(http_request_t *request __attribute__((unused)), http_response_t *response) {
    response->status_code = HTTP_OK;
    strcpy(response->content_type, "application/json");
    response->body = strdup("{\"test\":\"success\"}");
    response->content_length = strlen(response->body);
}

// Test suite for request handling
TestSuite(request_handler, .init = setup_test_files, .fini = teardown_test_files);

// Test routing to a custom handler
Test(request_handler, route_to_custom_handler) {
    http_request_t request;
    http_response_t response;
    server_config_t config;
    
    // Initialize request
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/test");
    request.method = GET;
    
    // Initialize response
    memset(&response, 0, sizeof(response));
    
    // Initialize config with a route
    strcpy(config.root_dir, "./test_www");
    config.num_routes = 1;
    config.routes = malloc(sizeof(route_t));
    strcpy(config.routes[0].pattern, "/api/test");
    config.routes[0].handler = test_api_handler;
    
    // Route the request
    route_request(&request, &response, &config);
    
    // Check the response
    cr_assert_eq(response.status_code, HTTP_OK, "Status code should be 200 OK");
    cr_assert_str_eq(response.content_type, "application/json", "Content type should be application/json");
    cr_assert_not_null(response.body, "Response body should not be NULL");
    cr_assert_str_eq(response.body, "{\"test\":\"success\"}", "Response body is incorrect");
    
    // Clean up
    if (response.body) free(response.body);
    free(config.routes);
}

// Test serving a static file
Test(request_handler, serve_static_file) {
    http_request_t request;
    http_response_t response;
    
    // Initialize request
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/index.html");
    request.method = GET;
    
    // Initialize response
    memset(&response, 0, sizeof(response));
    
    // Serve the file
    handle_static_file(&request, &response, "./test_www");
    
    // Check the response
    cr_assert_eq(response.status_code, HTTP_OK, "Status code should be 200 OK");
    cr_assert_str_eq(response.content_type, "text/html", "Content type should be text/html");
    cr_assert_not_null(response.body, "Response body should not be NULL");
    cr_assert_str_eq(response.body, "<html><body>Test Index</body></html>", "Response body is incorrect");
    
    // Clean up
    if (response.body) free(response.body);
}

// Test 404 for non-existent file
Test(request_handler, file_not_found) {
    http_request_t request;
    http_response_t response;
    
    // Initialize request
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/nonexistent.html");
    request.method = GET;
    
    // Initialize response
    memset(&response, 0, sizeof(response));
    
    // Try to serve the file
    handle_static_file(&request, &response, "./test_www");
    
    // Check the response
    cr_assert_eq(response.status_code, HTTP_NOT_FOUND, "Status code should be 404 Not Found");
    cr_assert_str_eq(response.content_type, "text/html", "Content type should be text/html");
    cr_assert_not_null(response.body, "Response body should not be NULL");
    
    // Clean up
    if (response.body) free(response.body);
}

// Test directory listing
Test(request_handler, directory_listing) {
    http_request_t request;
    http_response_t response;
    
    // Initialize request
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/css");
    request.method = GET;
    
    // Initialize response
    memset(&response, 0, sizeof(response));
    
    // Generate directory listing
    handle_directory_listing(&request, &response, "./test_www");
    
    // Check the response
    cr_assert_eq(response.status_code, HTTP_OK, "Status code should be 200 OK");
    cr_assert_str_eq(response.content_type, "text/html", "Content type should be text/html");
    cr_assert_not_null(response.body, "Response body should not be NULL");
    cr_assert(strstr(response.body, "style.css") != NULL, "Directory listing should include style.css");
    
    // Clean up
    if (response.body) free(response.body);
}
