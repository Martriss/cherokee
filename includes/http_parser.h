#ifndef HTTP_PARSER_H
#define HTTP_PARSER_H

#define MAX_HEADERS 100
#define MAX_METHOD_LEN 8
#define MAX_PATH_LEN 256
#define MAX_VERSION_LEN 16
#define MAX_HEADER_KEY_LEN 128
#define MAX_HEADER_VALUE_LEN 512
#define MAX_BODY_LEN 4096

#include "server.h"  // Inclure server.h pour la définition de HttpRequest

// Structure pour un en-tête HTTP
typedef struct {
    char key[MAX_HEADER_KEY_LEN];
    char value[MAX_HEADER_VALUE_LEN];
} HttpHeader;

// Structure pour représenter une requête HTTP complète
typedef struct {
    char method[MAX_METHOD_LEN];
    char path[MAX_PATH_LEN];
    char version[MAX_VERSION_LEN];
    HttpHeader headers[MAX_HEADERS];
    int header_count;
    char body[MAX_BODY_LEN];
} HttpRequest;

// Prototype du parseur
int parse_http_request(const char *request, HttpRequest *http_request);

// Prototype de la fonction pour recevoir la requête HTTP
HttpRequest receive_http_request(int client_socket);

#endif
