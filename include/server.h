#ifndef SERVER_H
#define SERVER_H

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

#define MAX_CLIENTS 100
#define BUFFER_SIZE 4096
#define MAX_PATH_LENGTH 1024

// HTTP Status Codes
#define HTTP_OK 200
#define HTTP_CREATED 201
#define HTTP_ACCEPTED 202
#define HTTP_NO_CONTENT 204
#define HTTP_BAD_REQUEST 400
#define HTTP_UNAUTHORIZED 401
#define HTTP_FORBIDDEN 403
#define HTTP_NOT_FOUND 404
#define HTTP_METHOD_NOT_ALLOWED 405
#define HTTP_INTERNAL_SERVER_ERROR 500
#define HTTP_NOT_IMPLEMENTED 501

// HTTP Method types
typedef enum {
    GET,
    HEAD,
    POST,
    PUT,
    DELETE,
    UNKNOWN
} http_method_t;

// HTTP request structure
typedef struct {
    http_method_t method;
    char path[MAX_PATH_LENGTH];
    char version[16];
    char host[256];
    char content_type[128];
    size_t content_length;
    char *body;
} http_request_t;

// HTTP response structure
typedef struct {
    int status_code;
    char content_type[128];
    size_t content_length;
    char *body;
} http_response_t;

// Client connection structure
typedef struct {
    int socket;
    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];
    size_t buffer_offset;
    http_request_t request;
    http_response_t response;
    int request_complete;
} client_t;

// Function pointer for request handlers
typedef void (*request_handler_t)(http_request_t*, http_response_t*);

// Constantes pour les types de routes
#define ROUTE_STATIC 0  // Route statique (correspondance exacte)
#define ROUTE_DYNAMIC 1 // Route dynamique (avec variables de chemin)

// Route structure to match URL patterns to handlers
typedef struct {
    char pattern[MAX_PATH_LENGTH];
    http_method_t method;       // Méthode HTTP supportée
    request_handler_t handler;  // Fonction de traitement
    int type;                   // Type de route (statique ou dynamique)
} route_t;

// Server configuration
typedef struct {
    int port;
    char root_dir[MAX_PATH_LENGTH];
    route_t *routes;
    int num_routes;
} server_config_t;

// Server functions
int server_init(server_config_t *config);
int server_run(server_config_t *config);
int server_cleanup(server_config_t *config);

// HTTP parsing functions
int parse_http_request(char *buffer, size_t len, http_request_t *request);
char *get_content_type(const char *path);
char *get_status_message(int status_code);

// Structure pour stocker un paramètre de chemin avec sa valeur
typedef struct {
    char name[64];
    char value[256];
} path_param_t;

// Structure pour stocker les résultats de correspondance d'un chemin
typedef struct {
    int match;                 // 1 si correspondance, 0 sinon
    path_param_t params[8];    // Stockage pour jusqu'à 8 paramètres
    int param_count;           // Nombre de paramètres trouvés
} path_match_result_t;

// Helper functions
void set_http_error_response(http_response_t *response, int status_code, const char *content_type, const char *format, ...);
char *build_full_path(char *buffer, size_t buffer_size, const char *root_dir, const char *path);
void extract_path_param(const char *pattern, const char *path, const char *param_name, char *out_value, size_t out_size);
int match_dynamic_path(const char *pattern, const char *path);
int match_dynamic_path_with_params(const char *pattern, const char *path, path_match_result_t *result);

// Request handling functions
void handle_static_file(http_request_t *request, http_response_t *response, const char *root_dir);
void handle_directory_listing(http_request_t *request, http_response_t *response, const char *root_dir);
void route_request(http_request_t *request, http_response_t *response, server_config_t *config);

// Client handling functions
void init_client(client_t *client, int socket, struct sockaddr_in address);
void handle_client_read(client_t *client, server_config_t *config);
void handle_client_write(client_t *client);
void close_client(client_t *client);

#endif /* SERVER_H */
