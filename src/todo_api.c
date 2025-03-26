#include "server.h"
#include <string.h>
#include <stdlib.h>
#include <cJSON.h>

// Stockage très simple pour les tâches
static char *todos[100];  // Maximum 100 tâches
static int todo_count = 0;

// Initialiser quelques tâches par défaut
static void init_todos(void) {
    if (todo_count == 0) {
        todos[0] = strdup("Acheter du lait");
        todos[1] = strdup("Faire les courses");
        todo_count = 2;
    }
}

// GET /api/todos - Lister toutes les tâches
void api_todos_list(http_request_t *request __attribute__((unused)), http_response_t *response) {
    if (!response) return;
    
    // Initialiser si nécessaire
    init_todos();
    
    // Créer un tableau JSON
    cJSON *root = cJSON_CreateArray();
    if (!root) {
        set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "application/json", 
                               "{\"error\":\"Erreur serveur\"}");
        return;
    }
    
    // Ajouter chaque tâche
    for (int i = 0; i < todo_count; i++) {
        cJSON *todo = cJSON_CreateObject();
        if (!todo) {
            cJSON_Delete(root);
            set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "application/json", 
                                  "{\"error\":\"Erreur serveur\"}");
            return;
        }
        
        char id_str[10];
        snprintf(id_str, sizeof(id_str), "%d", i+1);
        
        cJSON_AddStringToObject(todo, "id", id_str);
        cJSON_AddStringToObject(todo, "title", todos[i]);
        
        cJSON_AddItemToArray(root, todo);
    }
    
    // Convertir en chaîne JSON (sans formatage pour les tests)
    char *json_str = cJSON_PrintUnformatted(root);
    if (!json_str) {
        cJSON_Delete(root);
        set_http_error_response(response, HTTP_INTERNAL_SERVER_ERROR, "application/json", 
                              "{\"error\":\"Erreur serveur\"}");
        return;
    }
    
    // Définir la réponse
    set_http_error_response(response, HTTP_OK, "application/json", json_str);
    
    // Libérer la mémoire
    cJSON_Delete(root);
    free(json_str);
}

// GET /api/todos/{id} - Obtenir une tâche spécifique
void api_todo_get(http_request_t *request, http_response_t *response) {
    if (!request || !response) return;
    
    // Initialiser si nécessaire
    init_todos();
    
    // Extraire l'ID
    char id_str[10] = {0};
    extract_path_param("/api/todos/{id}", request->path, "id", id_str, sizeof(id_str));
    
    // Convertir l'ID en entier
    int id = atoi(id_str);
    
    // Vérifier si l'ID est valide
    if (id <= 0 || id > todo_count) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Tâche non trouvée");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_NOT_FOUND, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Créer l'objet JSON de la tâche
    cJSON *todo = cJSON_CreateObject();
    cJSON_AddStringToObject(todo, "id", id_str);
    cJSON_AddStringToObject(todo, "title", todos[id-1]);
    
    // Convertir en chaîne JSON (sans formatage pour les tests)
    char *json_str = cJSON_PrintUnformatted(todo);
    set_http_error_response(response, HTTP_OK, "application/json", json_str);
    
    // Libérer la mémoire
    cJSON_Delete(todo);
    free(json_str);
}

// POST /api/todos - Créer une nouvelle tâche
void api_todo_create(http_request_t *request, http_response_t *response) {
    if (!request || !response) return;
    
    // Vérifier si on peut ajouter plus de tâches
    if (todo_count >= 100) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Nombre maximum de tâches atteint");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Vérifier si le body existe
    if (!request->body || request->content_length == 0) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Corps de requête manquant");
        cJSON_AddNumberToObject(error, "content_length", request->content_length);
        cJSON_AddStringToObject(error, "content_type", request->content_type);
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Vérifier si content-type est application/json
    if (request->content_type[0] != '\0' && 
        strstr(request->content_type, "application/json") == NULL &&
        strstr(request->content_type, "json") == NULL) {
        
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Content-Type invalide");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    
    // Parser le JSON
    cJSON *json = cJSON_Parse(request->body);
    if (!json) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Format JSON invalide");
        cJSON_AddStringToObject(error, "body", request->body);
        cJSON_AddStringToObject(error, "parse_error", cJSON_GetErrorPtr() ? cJSON_GetErrorPtr() : "Erreur de parsing inconnue");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Extraire le titre
    cJSON *title_json = cJSON_GetObjectItemCaseSensitive(json, "title");
    if (!title_json || !cJSON_IsString(title_json) || !title_json->valuestring) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Titre manquant ou invalide");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        cJSON_Delete(json);
        free(error_str);
        return;
    }
    
    // Ajouter la tâche
    todos[todo_count] = strdup(title_json->valuestring);
    todo_count++;
    
    // Créer la réponse
    cJSON *response_json = cJSON_CreateObject();
    
    char new_id[10];
    snprintf(new_id, sizeof(new_id), "%d", todo_count);
    
    cJSON_AddStringToObject(response_json, "id", new_id);
    cJSON_AddStringToObject(response_json, "title", title_json->valuestring);
    cJSON_AddStringToObject(response_json, "message", "Tâche créée avec succès");
    
    // Convertir en chaîne JSON
    char *response_str = cJSON_Print(response_json);
    set_http_error_response(response, HTTP_CREATED, "application/json", response_str);
    
    // Libérer la mémoire
    cJSON_Delete(json);
    cJSON_Delete(response_json);
    free(response_str);
}

// PUT /api/todos/{id} - Mettre à jour une tâche
void api_todo_update(http_request_t *request, http_response_t *response) {
    if (!request || !response) return;
    
    // Initialiser si nécessaire
    init_todos();
    
    // Extraire l'ID
    char id_str[10] = {0};
    extract_path_param("/api/todos/{id}", request->path, "id", id_str, sizeof(id_str));
    
    // Convertir l'ID en entier
    int id = atoi(id_str);
    
    // Vérifier si l'ID est valide
    if (id <= 0 || id > todo_count) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Tâche non trouvée");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_NOT_FOUND, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Vérifier si le body existe
    if (!request->body || request->content_length == 0) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Corps de requête manquant");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Parser le JSON
    cJSON *json = cJSON_Parse(request->body);
    if (!json) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Format JSON invalide");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Extraire le titre
    cJSON *title_json = cJSON_GetObjectItemCaseSensitive(json, "title");
    if (!title_json || !cJSON_IsString(title_json) || !title_json->valuestring) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Titre manquant ou invalide");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_BAD_REQUEST, "application/json", error_str);
        
        cJSON_Delete(error);
        cJSON_Delete(json);
        free(error_str);
        return;
    }
    
    // Mettre à jour la tâche
    free(todos[id-1]);
    todos[id-1] = strdup(title_json->valuestring);
    
    // Créer la réponse
    cJSON *response_json = cJSON_CreateObject();
    cJSON_AddStringToObject(response_json, "id", id_str);
    cJSON_AddStringToObject(response_json, "title", title_json->valuestring);
    cJSON_AddStringToObject(response_json, "message", "Tâche mise à jour avec succès");
    
    // Convertir en chaîne JSON
    char *response_str = cJSON_Print(response_json);
    set_http_error_response(response, HTTP_OK, "application/json", response_str);
    
    // Libérer la mémoire
    cJSON_Delete(json);
    cJSON_Delete(response_json);
    free(response_str);
}

// DELETE /api/todos/{id} - Supprimer une tâche
void api_todo_delete(http_request_t *request, http_response_t *response) {
    if (!request || !response) return;
    
    // Initialiser si nécessaire
    init_todos();
    
    // Extraire l'ID
    char id_str[10] = {0};
    extract_path_param("/api/todos/{id}", request->path, "id", id_str, sizeof(id_str));
    
    // Convertir l'ID en entier
    int id = atoi(id_str);
    
    // Vérifier si l'ID est valide
    if (id <= 0 || id > todo_count) {
        cJSON *error = cJSON_CreateObject();
        cJSON_AddStringToObject(error, "error", "Tâche non trouvée");
        
        char *error_str = cJSON_Print(error);
        set_http_error_response(response, HTTP_NOT_FOUND, "application/json", error_str);
        
        cJSON_Delete(error);
        free(error_str);
        return;
    }
    
    // Libérer la mémoire de la tâche
    free(todos[id-1]);
    
    // Décaler les tâches suivantes
    for (int i = id-1; i < todo_count-1; i++) {
        todos[i] = todos[i+1];
    }
    
    todo_count--;
    
    // Créer la réponse
    cJSON *response_json = cJSON_CreateObject();
    cJSON_AddStringToObject(response_json, "message", "Tâche supprimée avec succès");
    
    // Convertir en chaîne JSON
    char *response_str = cJSON_Print(response_json);
    set_http_error_response(response, HTTP_OK, "application/json", response_str);
    
    // Libérer la mémoire
    cJSON_Delete(response_json);
    free(response_str);
}
