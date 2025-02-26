#ifndef HANDLE_POST_REQUEST_H
#define HANDLE_POST_REQUEST_H

#include "http_parser.h"

void handle_post_request(int client_fd, HttpRequest *request);

#endif
