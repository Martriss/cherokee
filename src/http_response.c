#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include "server.h"

void send_http_response(int client_fd, int status_code, const char *status_message,
                        const char *content_type, const char *body) {
    char response[BUFFER_SIZE];

    snprintf(response, sizeof(response),
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n\r\n"
             "%s",
             status_code, status_message, content_type, strlen(body), body);

    send(client_fd, response, strlen(response), 0);
}
