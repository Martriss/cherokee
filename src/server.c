#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include "server.h"
#include "http_parser.h"
#include "handle_get_request.h"

#define PORT 8080  // Changer ce port si nécessaire

// Fonction pour gérer les clients
void *handle_client(void *client_socket) {
    int client_fd = *(int *)client_socket;
    free(client_socket);  // On libère la mémoire allouée pour éviter les fuites

    char buffer[BUFFER_SIZE];
    ssize_t bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);

    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        printf("Requête reçue :\n%s\n", buffer);

        // Parse la requête HTTP
        HttpRequest request;
        if (parse_http_request(buffer, &request) != 0) {
            // Si parsing échoue, répondre avec une erreur 400
            send_http_response(client_fd, 400, "Bad Request", "text/plain", "400 Bad Request");
        } else if (strcmp(request.method, "GET") == 0) {
            // Gérer la méthode GET
            handle_get_request(client_fd, &request);
        } else {
            // Répondre avec une erreur 501 pour les méthodes non implémentées
            send_http_response(client_fd, 501, "Not Implemented", "text/plain", "501 Not Implemented");
        }
    }

    close(client_fd);
    return NULL;
}

// Fonction pour démarrer le serveur
void start_server() {
    int server_fd, *client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // 1. Créer la socket serveur
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 2. Configurer l’adresse du serveur
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // 3. Associer la socket au port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 4. Mettre en écoute
    if (listen(server_fd, 10) == -1) {  // On augmente la file d'attente
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // 5. Accepter une nouvelle connexion
        client_fd = malloc(sizeof(int));  // On alloue dynamiquement pour éviter des bugs avec les threads
        *client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

        if (*client_fd == -1) {
            perror("Accept failed");
            free(client_fd);
            continue;
        }
        printf("Nouveau client connecté !\n");

        // 6. Créer un thread pour gérer le client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, client_fd) != 0) {
            perror("Thread creation failed");
            close(*client_fd);
            free(client_fd);
        }

        pthread_detach(client_thread);  // On détache le thread pour éviter de devoir le joindre manuellement
    }

    close(server_fd);
}
