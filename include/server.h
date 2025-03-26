#ifndef SERVER_H
#define SERVER_H

/**
 * @file server.h
 * @brief Main HTTP server implementation
 * 
 * This file contains the core HTTP server implementation including
 * request/response handling, client management, and routing.
 *
 * @author Group 1047558
 * @date March 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h> // For strcasestr
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <fcntl.h>
#include <errno.h>
#include <pthread.h>
#include <sys/stat.h>
#include <dirent.h>

/**
 * @brief Maximum number of concurrent clients the server can handle
 */
#define MAX_CLIENTS 100

/**
 * @brief Size of the buffer used for reading client requests
 */
#define BUFFER_SIZE 4096

/**
 * @brief Maximum length of URL paths
 */
#define MAX_PATH_LENGTH 1024

/**
 * @name HTTP Status Codes
 * @{
 */
#define HTTP_OK 200                     /**< Request succeeded */
#define HTTP_CREATED 201                /**< Request succeeded, resource created */
#define HTTP_ACCEPTED 202               /**< Request accepted for processing */
#define HTTP_NO_CONTENT 204             /**< Request succeeded, no content to return */
#define HTTP_BAD_REQUEST 400            /**< Bad client request */
#define HTTP_UNAUTHORIZED 401           /**< Authentication required */
#define HTTP_FORBIDDEN 403              /**< Server refuses to fulfill request */
#define HTTP_NOT_FOUND 404              /**< Requested resource not found */
#define HTTP_METHOD_NOT_ALLOWED 405     /**< HTTP method not allowed for resource */
#define HTTP_INTERNAL_SERVER_ERROR 500  /**< Generic server error */
#define HTTP_NOT_IMPLEMENTED 501        /**< Functionality not implemented */
/** @} */

/**
 * @brief Enumeration of supported HTTP methods
 */
typedef enum {
    GET,      /**< HTTP GET method */
    HEAD,     /**< HTTP HEAD method */
    POST,     /**< HTTP POST method */
    PUT,      /**< HTTP PUT method */
    DELETE,   /**< HTTP DELETE method */
    UNKNOWN   /**< Unknown or unsupported method */
} http_method_t;

/**
 * @brief Structure representing an HTTP request
 */
typedef struct {
    http_method_t method;          /**< HTTP method (GET, POST, etc.) */
    char path[MAX_PATH_LENGTH];    /**< Request URL path */
    char version[16];              /**< HTTP version (e.g., "HTTP/1.1") */
    char host[256];                /**< Host header value */
    char content_type[128];        /**< Content-Type header value */
    size_t content_length;         /**< Content-Length header value */
    char *body;                    /**< Request body (for POST/PUT) */
} http_request_t;

/**
 * @brief Structure representing an HTTP response
 */
typedef struct {
    int status_code;               /**< HTTP status code (200, 404, etc.) */
    char content_type[128];        /**< Content-Type header value */
    size_t content_length;         /**< Content-Length header value */
    char *body;                    /**< Response body */
} http_response_t;

/**
 * @brief Structure representing a client connection
 */
typedef struct {
    int socket;                    /**< Client socket file descriptor */
    struct sockaddr_in address;    /**< Client address */
    char buffer[BUFFER_SIZE];      /**< Buffer for reading client requests */
    size_t buffer_offset;          /**< Current offset in the buffer */
    http_request_t request;        /**< Current request being processed */
    http_response_t response;      /**< Response to be sent */
    int request_complete;          /**< Flag indicating if request is complete */
} client_t;

/**
 * @brief Function pointer type for request handlers
 * 
 * This defines a type for handler functions that process HTTP requests and generate responses.
 * 
 * @param[in] request_ptr The HTTP request to handle
 * @param[out] response_ptr The HTTP response to fill with response data
 */
typedef void (*request_handler_t)(http_request_t *request_ptr, http_response_t *response_ptr);

/**
 * @name Route Types
 * @{
 */
#define ROUTE_STATIC 0   /**< Static route with exact matching */
#define ROUTE_DYNAMIC 1  /**< Dynamic route with path variables/parameters */
/** @} */

/**
 * @brief Structure representing a route for URL pattern matching
 */
typedef struct {
    char pattern[MAX_PATH_LENGTH]; /**< URL pattern to match (e.g., "/api/users/:id") */
    http_method_t method;          /**< HTTP method supported by this route */
    request_handler_t handler;     /**< Handler function for the route */
    int type;                      /**< Route type (static or dynamic) */
} route_t;

/**
 * @brief Structure representing the server configuration
 */
typedef struct {
    int port;                      /**< Port number to listen on */
    char root_dir[MAX_PATH_LENGTH];/**< Root directory for static files */
    route_t *routes;               /**< Array of routes */
    int num_routes;                /**< Number of routes */
} server_config_t;

/**
 * @name Server Lifecycle Functions
 * @{
 */
/**
 * @brief Initialize the server with the given configuration
 * 
 * @param config Server configuration
 * @return int 0 on success, -1 on error
 */
int server_init(server_config_t *config);

/**
 * @brief Run the server main loop
 * 
 * @param config Server configuration
 * @return int 0 on clean shutdown, -1 on error
 */
int server_run(server_config_t *config);

/**
 * @brief Clean up server resources
 * 
 * @param config Server configuration
 * @return int 0 on success, -1 on error
 */
int server_cleanup(server_config_t *config);
/** @} */

/**
 * @name HTTP Parsing Functions
 * @{
 */
/**
 * @brief Parse an HTTP request from a buffer
 * 
 * @param buffer Buffer containing the raw HTTP request
 * @param len Length of the buffer
 * @param request Pointer to request structure to fill
 * @return int Number of bytes processed or -1 on error
 */
int parse_http_request(char *buffer, size_t len, http_request_t *request);

/**
 * @brief Get the MIME content type for a file
 * 
 * @param path Path to the file
 * @return char* Content type string (e.g., "text/html")
 */
char *get_content_type(const char *path);

/**
 * @brief Get the status message for an HTTP status code
 * 
 * @param status_code HTTP status code
 * @return char* Status message (e.g., "Not Found" for 404)
 */
char *get_status_message(int status_code);
/** @} */

/**
 * @brief Structure for storing a path parameter with its value
 */
typedef struct {
    char name[64];   /**< Parameter name */
    char value[256]; /**< Parameter value */
} path_param_t;

/**
 * @brief Structure for storing path matching results
 */
typedef struct {
    int match;                 /**< 1 if match, 0 otherwise */
    path_param_t params[8];    /**< Storage for up to 8 parameters */
    int param_count;           /**< Number of parameters found */
} path_match_result_t;

/**
 * @name Helper Functions
 * @{
 */
/**
 * @brief Set an HTTP error response with formatted message
 * 
 * @param response Response structure to fill
 * @param status_code HTTP status code
 * @param content_type Content type for the error response
 * @param format Format string for the error message (printf style)
 * @param ... Additional format arguments
 */
void set_http_error_response(http_response_t *response, int status_code, const char *content_type, const char *format, ...);

/**
 * @brief Build a full filesystem path from root directory and URL path
 * 
 * @param buffer Buffer to store the result
 * @param buffer_size Size of the buffer
 * @param root_dir Root directory
 * @param path URL path
 * @return char* Pointer to the buffer
 */
char *build_full_path(char *buffer, size_t buffer_size, const char *root_dir, const char *path);

/**
 * @brief Extract a parameter value from a path
 * 
 * @param pattern Pattern with parameter placeholder (e.g., "/users/:id")
 * @param path Actual path (e.g., "/users/42")
 * @param param_name Parameter name to extract (e.g., "id")
 * @param out_value Buffer to store the extracted value
 * @param out_size Size of the output buffer
 */
void extract_path_param(const char *pattern, const char *path, const char *param_name, char *out_value, size_t out_size);

/**
 * @brief Check if a path matches a dynamic pattern
 * 
 * @param pattern Pattern with parameter placeholders
 * @param path Path to match against
 * @return int 1 if match, 0 otherwise
 */
int match_dynamic_path(const char *pattern, const char *path);

/**
 * @brief Match a path against a pattern and extract parameters
 * 
 * @param pattern Pattern with parameter placeholders
 * @param path Path to match against
 * @param result Structure to store matching results and parameters
 * @return int 1 if match, 0 otherwise
 */
int match_dynamic_path_with_params(const char *pattern, const char *path, path_match_result_t *result);
/** @} */

/**
 * @name Request Handling Functions
 * @{
 */
/**
 * @brief Handle a request for a static file
 * 
 * @param request HTTP request
 * @param response HTTP response to fill
 * @param root_dir Server root directory
 */
void handle_static_file(http_request_t *request, http_response_t *response, const char *root_dir);

/**
 * @brief Generate a directory listing as HTML
 * 
 * @param request HTTP request
 * @param response HTTP response to fill
 * @param root_dir Server root directory
 */
void handle_directory_listing(http_request_t *request, http_response_t *response, const char *root_dir);

/**
 * @brief Route a request to the appropriate handler
 * 
 * @param request HTTP request
 * @param response HTTP response to fill
 * @param config Server configuration
 */
void route_request(http_request_t *request, http_response_t *response, server_config_t *config);
/** @} */

/**
 * @name Client Handling Functions
 * @{
 */
/**
 * @brief Initialize a client structure
 * 
 * @param client Client structure to initialize
 * @param socket Client socket file descriptor
 * @param address Client address
 */
void init_client(client_t *client, int socket, struct sockaddr_in address);

/**
 * @brief Handle reading data from a client
 * 
 * @param client Client structure
 * @param config Server configuration
 */
void handle_client_read(client_t *client, server_config_t *config);

/**
 * @brief Handle writing data to a client
 * 
 * @param client Client structure
 */
void handle_client_write(client_t *client);

/**
 * @brief Close a client connection and clean up resources
 * 
 * @param client Client structure
 */
void close_client(client_t *client);
/** @} */

#endif /* SERVER_H */
