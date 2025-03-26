#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include "server.h"
#include "todo_api.h"
#include <string.h>

// Tests unitaires pour les handlers de l'API Todo

// Test GET tous les todos
Test(todo_api, list_todos) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos");
    request.method = GET;
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todos_list(&request, &response);
    
    // Vérifier la réponse
    cr_assert_eq(response.status_code, HTTP_OK);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    
    // Vérifier que la réponse contient du JSON avec des tâches
    cr_assert(strstr(response.body, "\"id\":") != NULL);
    cr_assert(strstr(response.body, "\"title\":") != NULL);
    
    // Nettoyer
    if (response.body) free(response.body);
}

// Test GET un todo spécifique
Test(todo_api, get_todo) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos/1");  // Utiliser ID=1 qui existe dans notre implémentation
    request.method = GET;
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todo_get(&request, &response);
    
    // Vérifier la réponse
    cr_assert_eq(response.status_code, HTTP_OK);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    
    // Vérifier que la réponse contient du JSON avec l'ID (format peut varier)
    cr_assert(strstr(response.body, "\"id\"") != NULL && strstr(response.body, "1") != NULL);
    
    // Nettoyer
    if (response.body) free(response.body);
}

// Test POST (create) todo
Test(todo_api, create_todo) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos");
    request.method = POST;
    request.body = strdup("{\"title\":\"Nouvelle tâche\",\"completed\":false}");
    request.content_length = strlen(request.body);
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todo_create(&request, &response);
    
    // Vérifier la réponse
    cr_assert_eq(response.status_code, HTTP_CREATED);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    
    // Vérifier que la réponse contient une confirmation
    cr_assert(strstr(response.body, "\"message\":") != NULL);
    
    // Nettoyer
    free(request.body);
    if (response.body) free(response.body);
}

// Test POST avec une erreur de body manquant
Test(todo_api, create_todo_error) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête sans body
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos");
    request.method = POST;
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todo_create(&request, &response);
    
    // Vérifier que la réponse est une erreur
    cr_assert_eq(response.status_code, HTTP_BAD_REQUEST);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    cr_assert(strstr(response.body, "\"error\":") != NULL);
    
    // Nettoyer
    if (response.body) free(response.body);
}

// Test PUT (update) todo
Test(todo_api, update_todo) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos/1");  // Utiliser ID=1 qui existe dans notre implémentation
    request.method = PUT;
    request.body = strdup("{\"title\":\"Tâche mise à jour\",\"completed\":true}");
    request.content_length = strlen(request.body);
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todo_update(&request, &response);
    
    // Vérifier la réponse
    cr_assert_eq(response.status_code, HTTP_OK);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    
    // Vérifier que la réponse contient une confirmation et l'ID (format peut varier)
    cr_assert(strstr(response.body, "\"id\"") != NULL && strstr(response.body, "1") != NULL);
    cr_assert(strstr(response.body, "\"message\":") != NULL);
    
    // Nettoyer
    free(request.body);
    if (response.body) free(response.body);
}

// Test DELETE todo
Test(todo_api, delete_todo) {
    http_request_t request;
    http_response_t response;
    
    // Initialiser la requête
    memset(&request, 0, sizeof(request));
    strcpy(request.path, "/api/todos/1");  // Utiliser ID=1 qui existe dans notre implémentation
    request.method = DELETE;
    
    // Initialiser la réponse
    memset(&response, 0, sizeof(response));
    
    // Appeler le handler
    api_todo_delete(&request, &response);
    
    // Vérifier la réponse
    cr_assert_eq(response.status_code, HTTP_OK);
    cr_assert_str_eq(response.content_type, "application/json");
    cr_assert_not_null(response.body);
    
    // Vérifier que la réponse contient une confirmation
    cr_assert(strstr(response.body, "\"message\":") != NULL);
    
    // Nettoyer
    if (response.body) free(response.body);
}

// Test du système de routage dynamique
Test(todo_api, dynamic_path_params) {
    char id[10] = {0};
    
    // Tester l'extraction de paramètres de chemin
    extract_path_param("/api/todos/{id}", "/api/todos/42", "id", id, sizeof(id));
    cr_assert_str_eq(id, "42");
    
    // Tester avec un autre identifiant
    extract_path_param("/api/todos/{id}", "/api/todos/abc123", "id", id, sizeof(id));
    cr_assert_str_eq(id, "abc123");
    
    // Tester le cas où le paramètre n'existe pas
    extract_path_param("/api/todos/{id}", "/api/not-todos/42", "id", id, sizeof(id));
    cr_assert_str_eq(id, "");
}

// Test de correspondance de chemin dynamique
Test(todo_api, dynamic_path_matching) {
    // Tester la fonction match_dynamic_path définie dans request_handler.c
    extern int match_dynamic_path(const char *pattern, const char *path);
    
    // Les chemins suivants devraient correspondre au motif
    cr_assert(match_dynamic_path("/api/todos/{id}", "/api/todos/42") == 1);
    cr_assert(match_dynamic_path("/api/todos/{id}", "/api/todos/abc123") == 1);
    
    // Les chemins suivants ne devraient pas correspondre au motif
    cr_assert(match_dynamic_path("/api/todos/{id}", "/api/not-todos/42") == 0);
    cr_assert(match_dynamic_path("/api/todos/{id}", "/api/todos/42/details") == 0);
    cr_assert(match_dynamic_path("/api/todos/{id}", "/api") == 0);
}
