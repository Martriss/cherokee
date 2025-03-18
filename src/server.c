#include "server.h"

// Forward declaration for helper function
extern void set_http_error_response(http_response_t *response, int status_code, const char *content_type, const char *format, ...);

int server_init(server_config_t *config) {
    int server_fd;
    struct sockaddr_in address;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        return -1;
    }

    // Set socket options to allow reuse of address
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        return -1;
    }

    // Set up server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(config->port);

    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        return -1;
    }

    // Listen for connections
    if (listen(server_fd, 10) < 0) {
        perror("listen failed");
        return -1;
    }

    // Set socket to non-blocking mode
    int flags = fcntl(server_fd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl F_GETFL failed");
        return -1;
    }
    if (fcntl(server_fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL failed");
        return -1;
    }

    printf("Server initialized on port %d\n", config->port);
    return server_fd;
}

int server_run(server_config_t *config) {
    int server_fd = server_init(config);
    if (server_fd < 0) {
        return -1;
    }

    fd_set read_fds, write_fds, except_fds;
    client_t clients[MAX_CLIENTS] = {0};
    int max_fd, activity, i, client_socket, addrlen;
    struct sockaddr_in address;

    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i].socket = -1;
    }

    printf("Server running, waiting for connections...\n");

    while (1) {
        // Clear the socket sets
        FD_ZERO(&read_fds);
        FD_ZERO(&write_fds);
        FD_ZERO(&except_fds);

        // Add server socket to read set
        FD_SET(server_fd, &read_fds);
        max_fd = server_fd;

        // Add active client sockets to the fd sets
        for (i = 0; i < MAX_CLIENTS; i++) {
            client_t *client = &clients[i];
            if (client->socket != -1) {
                FD_SET(client->socket, &read_fds);
                
                // If we have a response to send, add to write set
                if (client->request_complete) {
                    FD_SET(client->socket, &write_fds);
                }
                
                // Add to exception set
                FD_SET(client->socket, &except_fds);
                
                // Update max_fd
                if (client->socket > max_fd) {
                    max_fd = client->socket;
                }
            }
        }

        // Wait for activity on one of the sockets with timeout
        struct timeval timeout;
        timeout.tv_sec = 1;  // 1 second timeout
        timeout.tv_usec = 0;
        
        activity = select(max_fd + 1, &read_fds, &write_fds, &except_fds, &timeout);

        if (activity < 0 && errno != EINTR) {
            perror("select error");
            break;
        }

        // Check for new connection on server socket
        if (FD_ISSET(server_fd, &read_fds)) {
            addrlen = sizeof(address);
            if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
                if (errno != EAGAIN && errno != EWOULDBLOCK) {
                    perror("accept failed");
                }
            } else {
                // Set new socket to non-blocking
                int flags = fcntl(client_socket, F_GETFL, 0);
                if (flags != -1) {
                    fcntl(client_socket, F_SETFL, flags | O_NONBLOCK);
                }
                
                // Find an empty slot for the new client
                for (i = 0; i < MAX_CLIENTS; i++) {
                    if (clients[i].socket == -1) {
                        init_client(&clients[i], client_socket, address);
                        break;
                    }
                }
                
                if (i == MAX_CLIENTS) {
                    printf("Too many connections, dropping client\n");
                    close(client_socket);
                }
            }
        }

        // Handle client events
        for (i = 0; i < MAX_CLIENTS; i++) {
            client_t *client = &clients[i];
            
            if (client->socket == -1) {
                continue;
            }

            // Check for client data to read
            if (FD_ISSET(client->socket, &read_fds)) {
                handle_client_read(client, config);
            }

            // Check for client ready to write
            if (FD_ISSET(client->socket, &write_fds)) {
                handle_client_write(client);
                close_client(client);
            }

            // Check for exceptions
            if (FD_ISSET(client->socket, &except_fds)) {
                close_client(client);
            }
        }
    }

    // Clean up
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket != -1) {
            close_client(&clients[i]);
        }
    }
    close(server_fd);
    return 0;
}

int server_cleanup(server_config_t *config) {
    if (config->routes) {
        free(config->routes);
        config->routes = NULL;
    }
    return 0;
}

void init_client(client_t *client, int socket, struct sockaddr_in address) {
    client->socket = socket;
    client->address = address;
    client->buffer_offset = 0;
    client->request_complete = 0;
    memset(client->buffer, 0, BUFFER_SIZE);
    memset(&client->request, 0, sizeof(http_request_t));
    memset(&client->response, 0, sizeof(http_response_t));
}

void handle_client_read(client_t *client, server_config_t *config) {
    ssize_t bytes_read;
    
    // Read data from client
    bytes_read = read(client->socket, client->buffer + client->buffer_offset, 
                    BUFFER_SIZE - client->buffer_offset - 1);
                    
    if (bytes_read <= 0) {
        if (bytes_read < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            // No data available yet, would block
            return;
        }
        // Connection closed or error
        close_client(client);
        return;
    }
    
    client->buffer_offset += bytes_read;
    client->buffer[client->buffer_offset] = '\0';
    
    // Check if we have a complete HTTP request
    int request_complete = 0;
    
    // First determine if headers are complete
    char *header_end = strstr(client->buffer, "\r\n\r\n");
    if (!header_end) {
        header_end = strstr(client->buffer, "\n\n");
    }
    
    if (header_end) {
        // Check for Content-Length in POST/PUT requests
        if (strncasecmp(client->buffer, "POST", 4) == 0 || 
            strncasecmp(client->buffer, "PUT", 3) == 0) {
            
            char *content_length_header = strcasestr(client->buffer, "Content-Length:");
            if (content_length_header) {
                int content_length = atoi(content_length_header + 15);
                size_t header_size = 0;
                
                if (strstr(client->buffer, "\r\n\r\n")) {
                    header_size = (header_end - client->buffer) + 4; // +4 for \r\n\r\n
                } else {
                    header_size = (header_end - client->buffer) + 2; // +2 for \n\n
                }

                size_t body_size = client->buffer_offset - header_size;

                // Only proceed if we've received the full body
                if (body_size >= (size_t)content_length) {
                    request_complete = 1;
                }
            } else {
                // If no Content-Length, treat as complete (though this shouldn't happen for POST/PUT)
                request_complete = 1;
            }
        } else {
            // For non-POST/PUT requests, just having complete headers is enough
            request_complete = 1;
        }
    }
        
    if (request_complete) {
        // Parse HTTP request
        if (parse_http_request(client->buffer, client->buffer_offset, &client->request) < 0) {
            // Invalid request, send 400 Bad Request
            set_http_error_response(&client->response, HTTP_BAD_REQUEST, "text/plain", "400 Bad Request");
        } else {
            // Handle the request
            route_request(&client->request, &client->response, config);
        }
        
        client->request_complete = 1;
    }
}

void handle_client_write(client_t *client) {
    char response_header[BUFFER_SIZE];
    char *status_message = get_status_message(client->response.status_code);
    
    // Format HTTP response header
    snprintf(response_header, BUFFER_SIZE,
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n",
             client->response.status_code, status_message,
             client->response.content_type,
             client->response.content_length);
    
    // Send header
    send(client->socket, response_header, strlen(response_header), 0);
    
    // Send body for non-HEAD requests
    if (client->request.method != HEAD && client->response.body != NULL) {
        send(client->socket, client->response.body, client->response.content_length, 0);
    }
    
    printf("%s:%d - %s %s - %d %s\n", 
           inet_ntoa(client->address.sin_addr), 
           ntohs(client->address.sin_port),
           client->request.method == GET ? "GET" :
           client->request.method == HEAD ? "HEAD" :
           client->request.method == POST ? "POST" :
           client->request.method == PUT ? "PUT" :
           client->request.method == DELETE ? "DELETE" : "UNKNOWN",
           client->request.path,
           client->response.status_code,
           status_message);
}

void close_client(client_t *client) {
    if (client->socket != -1) {
        close(client->socket);
        client->socket = -1;
    }
    
    if (client->response.body) {
        free(client->response.body);
        client->response.body = NULL;
    }
    
    if (client->request.body) {
        free(client->request.body);
        client->request.body = NULL;
    }
}
