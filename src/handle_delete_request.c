#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "handle_delete_request.h"
#include "http_response.h"

void handle_delete_request(int client_fd, HttpRequest *request) {
    char filepath[256];

    // Construire le chemin du fichier à supprimer
    snprintf(filepath, sizeof(filepath), "uploads/%.245s", request->path);

    // Vérifier si le fichier existe
    if (access(filepath, F_OK) != 0) {
        send_http_response(client_fd, 404, "Not Found", "text/plain", "404 Not Found: File does not exist");
        return;
    }

    // Supprimer le fichier
    if (remove(filepath) == 0) {
        send_http_response(client_fd, 200, "OK", "text/plain", "200 OK: File deleted successfully");
    } else {
        perror("Error deleting file");
        send_http_response(client_fd, 500, "Internal Server Error", "text/plain", "500 Internal Server Error: Could not delete file");
    }
}
