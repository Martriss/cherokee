#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h> 
#include "server.h"
#include "http_parser.h"

#define PORT 8080  // Tu peux changer ce port si nécessaire

void *handle_client(void *client_socket) {
    int client_fd = *(int *)client_socket;
    free(client_socket);  // On libère la mémoire allouée pour éviter les fuites

    char buffer[BUFFER_SIZE];
    ssize_t bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        printf("Client says: %s\n", buffer);

        // Répondre au client
        char *response = "Hello from Cherokee server!";
        send(client_fd, response, strlen(response), 0);
    }

    close(client_fd);
    return NULL;
}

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
        printf("New client connected!\n");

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

