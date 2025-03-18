#include "server.h"

// Forward declaration for the helper function
extern void set_http_error_response(http_response_t *response, int status_code, const char *content_type, const char *format, ...);

// Example custom request handler
void api_hello_handler(http_request_t *request __attribute__((unused)), http_response_t *response) {
    set_http_error_response(response, HTTP_OK, "application/json", 
        "{\"message\": \"Hello, World!\", \"status\": \"success\"}");
}


int main(int argc, char *argv[]) {
    server_config_t config;
    
    // Default configuration
    config.port = 8080;
    strcpy(config.root_dir, "./www");
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--port") == 0) {
            if (i + 1 < argc) {
                config.port = atoi(argv[i + 1]);
                i++;
            }
        } else if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--root") == 0) {
            if (i + 1 < argc) {
                strncpy(config.root_dir, argv[i + 1], MAX_PATH_LENGTH - 1);
                config.root_dir[MAX_PATH_LENGTH - 1] = '\0';
                i++;
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("Options:\n");
            printf("  -p, --port PORT       Port to listen on (default: 8080)\n");
            printf("  -r, --root DIR        Root directory for static files (default: ./www)\n");
            printf("  -h, --help            Show this help message\n");
            return 0;
        }
    }
    
    // Create www directory if it doesn't exist
    struct stat st = {0};
    if (stat(config.root_dir, &st) == -1) {
        printf("Creating root directory: %s\n", config.root_dir);
        if (mkdir(config.root_dir, 0755) == -1) {
            perror("Failed to create root directory");
            return 1;
        }
    }
    
    // Set up custom routes
    route_t routes[] = {
        {"/api/hello", api_hello_handler}
    };
    
    config.num_routes = sizeof(routes) / sizeof(route_t);
    config.routes = malloc(config.num_routes * sizeof(route_t));
    
    if (!config.routes) {
        perror("Failed to allocate memory for routes");
        return 1;
    }
    
    // Copy routes
    memcpy(config.routes, routes, config.num_routes * sizeof(route_t));
    
    printf("Starting HTTP server on port %d with root directory '%s'\n", config.port, config.root_dir);
    
    // Run the server
    int result = server_run(&config);
    
    // Clean up
    server_cleanup(&config);
    
    return result;
}
