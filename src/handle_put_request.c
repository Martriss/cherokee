#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "handle_put_request.h"
#include "http_response.h"

void handle_put_request(int client_fd, HttpRequest *request) {
    if (strlen(request->body) == 0) {
        send_http_response(client_fd, 400, "Bad Request", "text/plain", "400 Bad Request: Empty body");
        return;
    }

    // Créer le dossier 'uploads' si inexistant
    system("mkdir -p uploads");

    // Construire le chemin du fichier
    char filename[256];
    snprintf(filename, sizeof(filename), "uploads/%.*s", (int)(sizeof(filename) - 9), request->path);

    // Vérifier si le fichier existe déjà
    struct stat buffer;
    int file_exists = (stat(filename, &buffer) == 0); // 0 si le fichier existe

    // Ouvrir le fichier en écriture (création ou remplacement)
    int file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 0) {
        perror("File write error");
        send_http_response(client_fd, 500, "Internal Server Error", "text/plain", "500 Internal Server Error");
        return;
    }

    // Écrire les données du PUT dans le fichier
    write(file, request->body, strlen(request->body));
    close(file);

    // Répondre avec un message adapté
    if (file_exists) {
        send_http_response(client_fd, 200, "OK", "text/plain", "200 OK: File updated successfully");
    } else {
        send_http_response(client_fd, 201, "Created", "text/plain", "201 Created: File created successfully");
    }
}
