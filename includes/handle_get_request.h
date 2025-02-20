#ifndef HANDLE_GET_REQUEST_H
#define HANDLE_GET_REQUEST_H

#include "http_parser.h"

// Déclare les fonctions utilisées
void handle_get_request(int client_fd, HttpRequest *request);
void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *body);

#endif // HANDLE_GET_REQUEST_H
