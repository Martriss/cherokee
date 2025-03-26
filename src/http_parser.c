#include "server.h"

int parse_http_request(char *buffer, size_t len, http_request_t *request) {
    // Make a copy of the buffer for header parsing
    // This way strtok_r can modify it without affecting our ability to find the body
    char *buffer_copy = malloc(len + 1);
    if (!buffer_copy) {
        printf("Failed to allocate memory for request parsing\n");
        return -1;
    }
    
    memcpy(buffer_copy, buffer, len);
    buffer_copy[len] = '\0';
    
    char *line, *saveptr1, *saveptr2;
    char *method_str, *path, *version;
    char *header_name, *header_value;
    
    // Parse the first line (request line)
    line = strtok_r(buffer_copy, "\r\n", &saveptr1);
    if (!line) {
        free(buffer_copy);
        return -1;
    }
    
    // Extract method, path, and version
    method_str = strtok_r(line, " ", &saveptr2);
    path = strtok_r(NULL, " ", &saveptr2);
    version = strtok_r(NULL, " ", &saveptr2);
    
    if (!method_str || !path || !version) {
        free(buffer_copy);
        return -1;
    }
    
    // Parse method
    if (strcmp(method_str, "GET") == 0) {
        request->method = GET;
    } else if (strcmp(method_str, "HEAD") == 0) {
        request->method = HEAD;
    } else if (strcmp(method_str, "POST") == 0) {
        request->method = POST;
    } else if (strcmp(method_str, "PUT") == 0) {
        request->method = PUT;
    } else if (strcmp(method_str, "DELETE") == 0) {
        request->method = DELETE;
    } else {
        request->method = UNKNOWN;
    }
    
    // Copy path and version
    strncpy(request->path, path, MAX_PATH_LENGTH - 1);
    request->path[MAX_PATH_LENGTH - 1] = '\0';
    
    strncpy(request->version, version, sizeof(request->version) - 1);
    request->version[sizeof(request->version) - 1] = '\0';
    
    // Default values for headers
    strncpy(request->host, "", sizeof(request->host));
    request->content_length = 0;
    strncpy(request->content_type, "", sizeof(request->content_type));
    
    // Parse headers
    while ((line = strtok_r(NULL, "\r\n", &saveptr1)) != NULL && *line) {
        header_name = strtok_r(line, ":", &saveptr2);
        if (!header_name) {
            continue;
        }
        
        // Skip whitespace
        header_value = strtok_r(NULL, "\0", &saveptr2);
        if (!header_value) {
            continue;
        }
        
        while (*header_value == ' ') {
            header_value++;
        }
        
        // Process known headers
        if (strcasecmp(header_name, "Host") == 0) {
            strncpy(request->host, header_value, sizeof(request->host) - 1);
            request->host[sizeof(request->host) - 1] = '\0';
        } else if (strcasecmp(header_name, "Content-Type") == 0) {
            strncpy(request->content_type, header_value, sizeof(request->content_type) - 1);
            request->content_type[sizeof(request->content_type) - 1] = '\0';
        } else if (strcasecmp(header_name, "Content-Length") == 0) {
            request->content_length = atoi(header_value);
        }
    }
    
    // Parse request body if present
    if (request->content_length > 0) {
        // Since we're dealing with binary data that might contain null bytes,
        // We need to manually search for the end of headers
        
        // Most HTTP/1.1 requests end headers with \r\n\r\n
        size_t header_end = 0;
        for (size_t i = 0; i < len - 3; i++) {
            if (buffer[i] == '\r' && buffer[i+1] == '\n' && 
                buffer[i+2] == '\r' && buffer[i+3] == '\n') {
                header_end = i + 4;  // Skip past \r\n\r\n
                break;
            }
        }
        
        // If \r\n\r\n not found, try \n\n
        if (header_end == 0) {
            for (size_t i = 0; i < len - 1; i++) {
                if (buffer[i] == '\n' && buffer[i+1] == '\n') {
                    header_end = i + 2;  // Skip past \n\n
                    break;
                }
            }
        }
        
        // If we found the end of headers
        if (header_end > 0 && header_end < len) {
            size_t body_len = len - header_end;
            
            request->body = malloc(body_len + 1);
            if (request->body) {
                memcpy(request->body, buffer + header_end, body_len);
                request->body[body_len] = '\0';
            }
        } else {
            // When all else fails, try a simpler approach - look for a \n followed by non-whitespace
            // This handles malformed HTTP requests better
            for (size_t i = 0; i < len - 1; i++) {
                if (buffer[i] == '\n' && 
                    buffer[i+1] != ' ' && buffer[i+1] != '\t' && 
                    buffer[i+1] != '\r' && buffer[i+1] != '\n') {
                    
                    size_t body_start = i + 1;
                    size_t body_len = len - body_start;
                    
                    request->body = malloc(body_len + 1);
                    if (request->body) {
                        memcpy(request->body, buffer + body_start, body_len);
                        request->body[body_len] = '\0';
                    }
                    
                    // We found something, stop looking
                    goto body_found;
                }
            }
            
            // Use the entire request as the body - LAST RESORT
            request->body = malloc(request->content_length + 1);
            if (request->body) {
                // Try to skip headers using a simple heuristic
                size_t start = 0;
                for (size_t i = 0; i < len && i < 200; i++) {
                    if (i > 0 && buffer[i-1] == '{' && buffer[i] == '"') {
                        start = i - 1;
                        break;
                    }
                }
                
                size_t body_len = (len - start < request->content_length) ? 
                                 (len - start) : request->content_length;
                
                memcpy(request->body, buffer + start, body_len);
                request->body[body_len] = '\0';
            }
        }
        
        body_found:
        // Empty statement needed after a label
        ;
    }
    
    free(buffer_copy);
    return 0;
}

char *get_content_type(const char *path) {
    const char *ext = strrchr(path, '.');
    
    if (!ext) {
        return "application/octet-stream";
    }
    
    ext++;  // Skip the dot
    
    if (strcasecmp(ext, "html") == 0 || strcasecmp(ext, "htm") == 0) {
        return "text/html";
    } else if (strcasecmp(ext, "txt") == 0) {
        return "text/plain";
    } else if (strcasecmp(ext, "css") == 0) {
        return "text/css";
    } else if (strcasecmp(ext, "js") == 0) {
        return "application/javascript";
    } else if (strcasecmp(ext, "json") == 0) {
        return "application/json";
    } else if (strcasecmp(ext, "jpg") == 0 || strcasecmp(ext, "jpeg") == 0) {
        return "image/jpeg";
    } else if (strcasecmp(ext, "png") == 0) {
        return "image/png";
    } else if (strcasecmp(ext, "gif") == 0) {
        return "image/gif";
    } else if (strcasecmp(ext, "svg") == 0) {
        return "image/svg+xml";
    } else if (strcasecmp(ext, "ico") == 0) {
        return "image/x-icon";
    } else if (strcasecmp(ext, "pdf") == 0) {
        return "application/pdf";
    } else if (strcasecmp(ext, "xml") == 0) {
        return "application/xml";
    }
    
    return "application/octet-stream";
}

char *get_status_message(int status_code) {
    switch (status_code) {
        case HTTP_OK:
            return "OK";
        case HTTP_CREATED:
            return "Created";
        case HTTP_ACCEPTED:
            return "Accepted";
        case HTTP_NO_CONTENT:
            return "No Content";
        case HTTP_BAD_REQUEST:
            return "Bad Request";
        case HTTP_UNAUTHORIZED:
            return "Unauthorized";
        case HTTP_FORBIDDEN:
            return "Forbidden";
        case HTTP_NOT_FOUND:
            return "Not Found";
        case HTTP_METHOD_NOT_ALLOWED:
            return "Method Not Allowed";
        case HTTP_INTERNAL_SERVER_ERROR:
            return "Internal Server Error";
        case HTTP_NOT_IMPLEMENTED:
            return "Not Implemented";
        default:
            return "Unknown";
    }
}
