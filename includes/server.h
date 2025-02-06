#ifndef SERVER_H
#define SERVER_H

#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void start_server();
void *handle_client(void *client_socket); 

#endif
