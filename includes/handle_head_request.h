#ifndef HANDLE_HEAD_REQUEST_H
#define HANDLE_HEAD_REQUEST_H

#include "http_parser.h"

void handle_head_request(int client_fd, HttpRequest *request);

#endif
