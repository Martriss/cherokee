#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

void send_http_response(int client_fd, int status_code, const char *status_message,
                        const char *content_type, const char *body);

#endif // HTTP_RESPONSE_H
