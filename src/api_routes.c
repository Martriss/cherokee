#include "api_routes.h"
#include "todo_api.h"
#include <stdlib.h>
#include <string.h>

// Initialise les routes de l'API
int init_api_routes(server_config_t *config) {
    if (!config) return 0;
    
    // Définition des routes
    route_t routes[] = {
        // Routes CRUD pour todo list
        {"/api/todos", GET, api_todos_list, ROUTE_STATIC},
        {"/api/todos", POST, api_todo_create, ROUTE_STATIC},
        {"/api/todos/{id}", GET, api_todo_get, ROUTE_DYNAMIC},
        {"/api/todos/{id}", PUT, api_todo_update, ROUTE_DYNAMIC},
        {"/api/todos/{id}", DELETE, api_todo_delete, ROUTE_DYNAMIC}
    };
    
    // Nombre total de routes
    int num_routes = sizeof(routes) / sizeof(route_t);
    
    // Allouer de la mémoire pour les routes
    config->routes = malloc(num_routes * sizeof(route_t));
    if (!config->routes) {
        return 0; // Échec d'allocation
    }
    
    // Copier les routes
    memcpy(config->routes, routes, num_routes * sizeof(route_t));
    config->num_routes = num_routes;
    
    return 1; // Succès
}
