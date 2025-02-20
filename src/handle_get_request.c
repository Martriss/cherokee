#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "server.h"
#include "http_parser.h"

#define MAX_FILE_SIZE 8192

// Fonction pour envoyer la réponse HTTP
void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *content) {
    char response[BUFFER_SIZE];

    // Créer le header HTTP
    snprintf(response, sizeof(response),
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n\r\n"
             "%s",
             status_code, status_text, content_type, strlen(content), content);

    send(client_fd, response, strlen(response), 0);  // Envoi de la réponse
}

// Fonction pour gérer une requête GET
void handle_get_request(int client_fd, HttpRequest *request) {
    printf("Gestion de la requête GET pour le chemin: %s\n", request->path);

    // Construction du chemin du fichier à servir
    char file_path[1024];
    // On ajoute le répertoire web_root et vérifie le chemin de la requête
    snprintf(file_path, sizeof(file_path), "web_root%s", request->path);

    // Si le chemin est "/" ou "/index.html", utiliser "index.html" par défaut
    if (strcmp(request->path, "/") == 0) {
        snprintf(file_path, sizeof(file_path), "web_root/index.html");
    }

    // Ouvrir le fichier demandé
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        // Si le fichier n'existe pas, renvoyer une erreur 404
        printf("Fichier non trouvé: %s\n", file_path);
        send_http_response(client_fd, 404, "Not Found", "text/plain", "404 Not Found");
    } else {
        // Lire le fichier et envoyer son contenu
        fseek(file, 0, SEEK_END);
        long file_size = ftell(file);
        rewind(file);

        char *file_content = malloc(file_size + 1);
        if (file_content) {
            fread(file_content, 1, file_size, file);
            file_content[file_size] = '\0';  // S'assurer que le fichier est bien terminé par un '\0'
            send_http_response(client_fd, 200, "OK", "text/html", file_content);
            free(file_content);
        }
        fclose(file);
    }
}
