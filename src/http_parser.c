#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include "http_parser.h"

#define MAX_REQUEST_SIZE 8192

// Fonction pour parser la requête HTTP
int parse_http_request(const char *request, HttpRequest *http_request) {
    char *line, *saveptr;
    char *request_copy = strdup(request); // Copie de la requête pour strtok
    if (!request_copy) {
        perror("strdup");
        return -1;
    }

    // 1. Lire la ligne de requête
    line = strtok_r(request_copy, "\r\n", &saveptr);
    if (!line) {
        fprintf(stderr, "Invalid HTTP request: no request line\n");
        free(request_copy);
        return -1;
    }

    // Ajouter un log pour voir ce qui est reçu
    printf("Ligne de requête brute : %s\n", line);

    // Extraire la méthode, le chemin, et la version HTTP
    char *method = strtok(line, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, " ");

    if (!method || !path || !version) {
        fprintf(stderr, "Invalid HTTP request line\n");
        free(request_copy);
        return -1;
    }

    // Ajouter un log pour voir les valeurs extraites
    printf("Méthode : %s, Chemin : %s, Version HTTP : %s\n", method, path, version);

    // Stocker dans la structure
    strncpy(http_request->method, method, sizeof(http_request->method));
    strncpy(http_request->path, path, sizeof(http_request->path));
    strncpy(http_request->version, version, sizeof(http_request->version));

    // 2. Lire les en-têtes HTTP
    http_request->header_count = 0;
    while ((line = strtok_r(NULL, "\r\n", &saveptr))) {
        if (strlen(line) == 0) break; // Fin des en-têtes

        char *key = strtok(line, ": ");
        char *value = strtok(NULL, "");
        if (key && value) {
            strncpy(http_request->headers[http_request->header_count].key, key, sizeof(http_request->headers[http_request->header_count].key));
            strncpy(http_request->headers[http_request->header_count].value, value, sizeof(http_request->headers[http_request->header_count].value));
            http_request->header_count++;
        }
    }

    // 3. Lire le corps (s'il existe)
    char *body = strtok_r(NULL, "", &saveptr);
    if (body) {
        strncpy(http_request->body, body, sizeof(http_request->body));
    }

    free(request_copy);
    return 0;
}

// Fonction pour recevoir une requête HTTP d'un client
HttpRequest receive_http_request(int client_socket) {
    char buffer[MAX_REQUEST_SIZE];
    ssize_t bytes_received = recv(client_socket, buffer, MAX_REQUEST_SIZE - 1, 0);
    if (bytes_received <= 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    buffer[bytes_received] = '\0';  

    HttpRequest request;
    if (parse_http_request(buffer, &request) != 0) {
        perror("Failed to parse HTTP request");
        exit(EXIT_FAILURE);
    }

    return request;
}
