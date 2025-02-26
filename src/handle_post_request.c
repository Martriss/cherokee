#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>  // Ajout pour `time()`
#include "handle_post_request.h"
#include "http_response.h"

void handle_post_request(int client_fd, HttpRequest *request) {
    // Afficher le contenu reçu pour le debug
    printf("Reçu : %s\n", request->body);

    if (strlen(request->body) == 0) {
        send_http_response(client_fd, 400, "Bad Request", "text/plain", "400 Bad Request: Empty body");
        return;
    }

    // Créer le dossier 'uploads' si inexistant
    system("mkdir -p uploads");

    // Définir un nom de fichier basé sur un timestamp (ou autre logique)
    char filename[256];
    snprintf(filename, sizeof(filename), "uploads/uploaded_data_%ld.txt", time(NULL));

    // Ouvrir un fichier en écriture
    int file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 0) {
        perror("File write error");
        send_http_response(client_fd, 500, "Internal Server Error", "text/plain", "500 Internal Server Error");
        return;
    }

    // Écrire les données du POST dans le fichier
    write(file, request->body, strlen(request->body));
    close(file);

    // Répondre avec un message de succès
    send_http_response(client_fd, 201, "Created", "text/plain", "201 Created: Data saved successfully");
}
