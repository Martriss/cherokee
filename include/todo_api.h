#ifndef TODO_API_H
#define TODO_API_H

#include "server.h"

// Handlers pour l'API Todo
void api_todos_list(http_request_t *request, http_response_t *response);
void api_todo_get(http_request_t *request, http_response_t *response);
void api_todo_create(http_request_t *request, http_response_t *response);
void api_todo_update(http_request_t *request, http_response_t *response);
void api_todo_delete(http_request_t *request, http_response_t *response);

#endif /* TODO_API_H */
