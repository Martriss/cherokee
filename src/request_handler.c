#include "server.h"
#include <stdarg.h>

// Helper function to set an HTTP error response
void set_http_error_response(http_response_t *response, int status_code, const char *content_type, const char *format, ...) {
    char buffer[4096];
    va_list args;
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    response->status_code = status_code;
    strcpy(response->content_type, content_type);
    response->body = strdup(buffer);
    response->content_length = strlen(response->body);
}

// Helper function to build a full path from root_dir and request path
char *build_full_path(char *buffer, size_t buffer_size, const char *root_dir, const char *path) {
    // Fix for root path - convert "/" to "" for proper path concatenation
    const char *path_to_use = path;
    if (strcmp(path_to_use, "/") == 0) {
        path_to_use = "";
    }
    
    snprintf(buffer, buffer_size, "%s%s", root_dir, path_to_use);
    return buffer;
}

void route_request(http_request_t *request, http_response_t *response, server_config_t *config) {
    int i;
    
    // Check if the requested path matches any of our custom routes
    for (i = 0; i < config->num_routes; i++) {
        if (strcmp(request->path, config->routes[i].pattern) == 0) {
            // Call the handler function for this route
            config->routes[i].handler(request, response);
            return;
        }
    }
    
    // No custom handler found, treat as static file request
    char full_path[MAX_PATH_LENGTH];
    
    // Build the full path using our helper function
    build_full_path(full_path, MAX_PATH_LENGTH, config->root_dir, request->path);
    
    // Check if this is a directory
    struct stat path_stat;
    if (stat(full_path, &path_stat) == 0) {
        if (S_ISDIR(path_stat.st_mode)) {
            // Check for index.html in directory
            char index_path[MAX_PATH_LENGTH];
            snprintf(index_path, MAX_PATH_LENGTH, "%s/index.html", full_path);
            
            if (access(index_path, F_OK) == 0) {
                // Serve the index.html file
                // We need to create a new request path that includes /index.html
                char adjusted_path[MAX_PATH_LENGTH];
                if (strcmp(request->path, "/") == 0) {
                    strcpy(adjusted_path, "/index.html");
                } else {
                    snprintf(adjusted_path, MAX_PATH_LENGTH, "%s/index.html", request->path);
                }
                
                // Temporarily store the original path
                char original_path[MAX_PATH_LENGTH];
                strcpy(original_path, request->path);
                
                // Set the request path to the adjusted path
                strcpy(request->path, adjusted_path);
                
                // Serve the file
                handle_static_file(request, response, config->root_dir);
                
                // Restore the original path
                strcpy(request->path, original_path);
            } else {
                // Generate directory listing
                handle_directory_listing(request, response, config->root_dir);
            }
            return;
        } else if (S_ISREG(path_stat.st_mode)) {
            // Regular file, serve it
            handle_static_file(request, response, config->root_dir);
            return;
        }
    }
    
    // File not found
    set_http_error_response(response, HTTP_NOT_FOUND, "text/html", 
        "<html><head><title>404 Not Found</title></head><body><h1>404 Not Found</h1><p>The requested resource could not be found.</p></body></html>");
}

void handle_static_file(http_request_t *request, http_response_t *response, const char *root_dir) {
    char full_path[MAX_PATH_LENGTH];
    
    // Build the full path using our helper function
    build_full_path(full_path, MAX_PATH_LENGTH, root_dir, request->path);
    
    FILE *file = fopen(full_path, "rb");
    if (!file) {
        // File not found
        set_http_error_response(response, HTTP_NOT_FOUND, "text/html",
            "<html><head><title>404 Not Found</title></head><body><h1>404 Not Found</h1><p>The requested resource could not be found.</p></body></html>");
        return;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Allocate memory for file content
    response->body = malloc(file_size);
    if (!response->body) {
        fclose(file);
        set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "text/plain", "500 Internal Server Error");
        return;
    }
    
    // Read file content
    size_t bytes_read = fread(response->body, 1, file_size, file);
    fclose(file);
    
    if ((long)bytes_read != file_size) {
        free(response->body);
        set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "text/plain", "500 Internal Server Error");
        return;
    }
    
    // Set response fields
    response->status_code = HTTP_OK;
    strcpy(response->content_type, get_content_type(full_path));
    response->content_length = file_size;
}

void handle_directory_listing(http_request_t *request, http_response_t *response, const char *root_dir) {
    char full_path[MAX_PATH_LENGTH];
    
    // Build the full path using our helper function
    build_full_path(full_path, MAX_PATH_LENGTH, root_dir, request->path);
    
    DIR *dir = opendir(full_path);
    if (!dir) {
        set_http_error_response(response, HTTP_NOT_FOUND, "text/html",
            "<html><head><title>404 Not Found</title></head><body><h1>404 Not Found</h1><p>The requested directory could not be found.</p></body></html>");
        return;
    }
    
    // Start building HTML response
    char *header = "<html><head><title>Directory Listing</title></head><body><h1>Directory Listing</h1><ul>";
    char *footer = "</ul></body></html>";
    
    // Allocate initial buffer
    size_t buffer_size = 4096;
    char *buffer = malloc(buffer_size);
    if (!buffer) {
        closedir(dir);
        set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "text/plain", "500 Internal Server Error");
        return;
    }
    
    size_t offset = 0;
    
    // Copy header
    strcpy(buffer, header);
    offset += strlen(header);
    
    // Add parent directory link with correct path
    // Determine the correct parent URL based on the current path
    char parent_url[MAX_PATH_LENGTH];
    
    if (strcmp(request->path, "/") == 0) {
        // We're at the root, so parent should also be root
        strcpy(parent_url, "/");
    } else {
        // For subdirectories, go up one level
        char path_copy[MAX_PATH_LENGTH];
        strncpy(path_copy, request->path, MAX_PATH_LENGTH - 1);
        path_copy[MAX_PATH_LENGTH - 1] = '\0';
        
        // Remove trailing slash if present
        size_t len = strlen(path_copy);
        if (len > 1 && path_copy[len - 1] == '/') {
            path_copy[len - 1] = '\0';
        }
        
        // Find the last slash
        char *last_slash = strrchr(path_copy, '/');
        if (last_slash == path_copy) {
            // We're in a top-level directory, parent is root
            strcpy(parent_url, "/");
        } else if (last_slash) {
            // Cut at the last slash
            *last_slash = '\0';
            if (strlen(path_copy) == 0) {
                strcpy(parent_url, "/");
            } else {
                strcpy(parent_url, path_copy);
            }
        } else {
            // Fallback to standard parent behavior
            strcpy(parent_url, "../");
        }
    }
    
    // Format and add the parent directory link
    char parent_link[256];
    snprintf(parent_link, sizeof(parent_link), 
             "<li><a href=\"%s\">..</a> (Parent Directory)</li>\n", 
             parent_url);
    
    strcpy(buffer + offset, parent_link);
    offset += strlen(parent_link);
    
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Skip . and .. directories since we already added parent link
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        // Make sure we have enough buffer space
        if (offset + 1024 > buffer_size) {
            buffer_size *= 2;
            char *new_buffer = realloc(buffer, buffer_size);
            if (!new_buffer) {
                free(buffer);
                closedir(dir);
                set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "text/plain", "500 Internal Server Error");
                return;
            }
            buffer = new_buffer;
        }
        
        // Build path for stat
        char entry_path[MAX_PATH_LENGTH];
        snprintf(entry_path, MAX_PATH_LENGTH, "%s/%s", full_path, entry->d_name);
        
        struct stat entry_stat;
        if (stat(entry_path, &entry_stat) == 0) {
            // Determine the correct relative URL path for links
            // If we're at root directory (/), don't add a leading slash to avoid double slashes
            char url_prefix[MAX_PATH_LENGTH];
            if (strcmp(request->path, "/") == 0) {
                // For root directory, just use the file/directory name directly
                url_prefix[0] = '\0';
            } else {
                // For subdirectories, maintain the current path
                strcpy(url_prefix, request->path);
                if (url_prefix[strlen(url_prefix) - 1] != '/') {
                    strcat(url_prefix, "/");
                }
            }
            
            // Format entry differently based on directory or file
            if (S_ISDIR(entry_stat.st_mode)) {
                offset += snprintf(buffer + offset, buffer_size - offset,
                                 "<li><a href=\"%s%s/\">%s/</a></li>\n",
                                 url_prefix, entry->d_name, entry->d_name);
            } else {
                // Format file size
                char size_str[32];
                if (entry_stat.st_size < 1024) {
                    snprintf(size_str, sizeof(size_str), "%lld bytes", (long long)entry_stat.st_size);
                } else if (entry_stat.st_size < 1024 * 1024) {
                    snprintf(size_str, sizeof(size_str), "%.1f KB", entry_stat.st_size / 1024.0);
                } else if (entry_stat.st_size < 1024 * 1024 * 1024) {
                    snprintf(size_str, sizeof(size_str), "%.1f MB", entry_stat.st_size / (1024.0 * 1024));
                } else {
                    snprintf(size_str, sizeof(size_str), "%.1f GB", entry_stat.st_size / (1024.0 * 1024 * 1024));
                }
                
                offset += snprintf(buffer + offset, buffer_size - offset,
                                 "<li><a href=\"%s%s\">%s</a> (%s)</li>\n",
                                 url_prefix, entry->d_name, entry->d_name, size_str);
            }
        }
    }
    closedir(dir);
    
    // Add footer
    strcpy(buffer + offset, footer);
    offset += strlen(footer);
    
    // Set response fields
    response->status_code = HTTP_OK;
    strcpy(response->content_type, "text/html");
    response->body = buffer;
    response->content_length = offset;
}
