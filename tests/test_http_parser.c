#include <stdio.h>
#include "http_parser.h"

int main() {
    // Exemple de requête HTTP valide
    const char *http_request =
        "GET /index.html HTTP/1.1\r\n"
        "Host: localhost\r\n"
        "User-Agent: TestClient\r\n"
        "Accept: text/html\r\n"
        "\r\n";

    // Structure pour stocker les résultats
    HttpRequest request;
    
    // Appelle la fonction parse_http_request
    if (parse_http_request(http_request, &request) == 0) {
        printf("Méthode: %s\n", request.method);
        printf("Chemin: %s\n", request.path);
        printf("Version HTTP: %s\n", request.version);
        printf("Host: %s\n", request.headers[0].value); // Affiche le header Host
    } else {
        printf("Erreur: Impossible d'analyser la requête HTTP.\n");
    }

    return 0;
}
