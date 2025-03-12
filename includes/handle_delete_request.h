#ifndef HANDLE_DELETE_REQUEST_H
#define HANDLE_DELETE_REQUEST_H

#include "http_parser.h"
#include "http_response.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Fonction pour gérer la requête DELETE
void handle_delete_request(int client_socket, HttpRequest *request);

#endif // HANDLE_DELETE_REQUEST_H
