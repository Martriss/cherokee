#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h> 
#include "handle_head_request.h"
#include "server.h"

// Fonction pour gérer la requête HEAD
void handle_head_request(int client_fd, HttpRequest *request) {
    char response[BUFFER_SIZE];
    char file_path[BUFFER_SIZE] = "web_root";  // Répertoire où sont stockés les fichiers
    strcat(file_path, request->path);

    FILE *file = fopen(file_path, "r");
    if (!file) {
        snprintf(response, sizeof(response),
                 "HTTP/1.1 404 Not Found\r\n"
                 "Content-Length: 0\r\n"
                 "Connection: close\r\n\r\n");
        send(client_fd, response, strlen(response), 0);
        return;
    }

    // Détermine le type de contenu
    const char *content_type = "text/plain";
    if (strstr(file_path, ".html")) {
        content_type = "text/html";
    } else if (strstr(file_path, ".css")) {
        content_type = "text/css";
    } else if (strstr(file_path, ".jpg")) {
        content_type = "image/jpeg";
    }

    // Construire uniquement l'en-tête HTTP
    snprintf(response, sizeof(response),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: 0\r\n"
             "Connection: close\r\n\r\n",
             content_type);

    send(client_fd, response, strlen(response), 0);
    fclose(file);
}
