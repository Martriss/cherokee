#ifndef HANDLE_PUT_REQUEST_H
#define HANDLE_PUT_REQUEST_H

#include "http_parser.h"

void handle_put_request(int client_fd, HttpRequest *request);

#endif
