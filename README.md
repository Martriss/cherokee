
# Cherokee

## Table des matières
1. [Prérequis](#prérequis)
2. [Installation](#installation)
3. [Utilisation](#utilisation)
4. [Architecture du projet](#architecture-du-projet)
5. [Fonctionnalités réalisées](#fonctionnalités-réalisées)

## Prérequis

Avant de commencer à utiliser le projet, assurez-vous que vous avez les éléments suivants installés :

- **GCC** (compilateur C)
- **Make** (outil de gestion de compilation)
- **pthread** (bibliothèque POSIX pour le multi-threading)

Sur une machine Debian/Ubuntu, vous pouvez installer les dépendances avec cette commande :

```bash
sudo apt-get install build-essential
```

## Installation

1. Clonez ce projet dans votre répertoire local.

2. Compilez le projet avec la commande `make` :

```bash
make
```

Cela générera un exécutable appelé `cherokee`.

## Utilisation

### Tester le serveur

Une fois que le projet est compilé, vous pouvez lancer le serveur :

```bash
./cherokee
```

Le serveur écoutera sur le port **8080** par défaut. Vous pouvez tester le serveur en ouvrant plusieurs terminaux et en utilisant **netcat** (`nc`) pour envoyer des requêtes HTTP :

Ouvrez un terminal, puis tapez :

```bash
nc localhost 8080
```

Vous pouvez ouvrir plusieurs terminaux et connecter plusieurs clients en même temps pour voir que le serveur gère les requêtes simultanées grâce aux threads.

### Tester le parsing via le test unitaire

Compilez le test_http_parser.

```bash
make test_parser
```

Exécutez le test. 

```bash
./test_parser 
```

### Tester la méthode GET 

Compilez. 
```bash
make
```
Lancez le serveur. 

```bash
./cherokee
```
Ouvrez un autre terminal et tapez : 

```bash 
curl http://localhost:8080/index.html
```   

### Tester la méthode HEAD 

Compilez. 
```bash
make
```
Lancez le serveur. 

```bash
./cherokee
```
Ouvrez un autre terminal et tapez : 

```bash 
curl -I http://localhost:8080/index.html 
```   


## Architecture du projet

Le projet est divisé en plusieurs fichiers et répertoires pour une meilleure organisation :

```
├── includes                     # Dossier contenant les fichiers d'en-tête
│   ├── handle_get_request.h      # Déclarations pour la gestion des requêtes GET
│   ├── handle_head_request.h     # Déclarations pour la gestion des requêtes HEAD
│   ├── http_parser.h             # Déclarations pour le parsing des requêtes HTTP
│   ├── http_response.h           # Déclarations pour l'envoi des réponses HTTP
│   └── server.h                  # Déclarations pour le serveur et la gestion des connexions
├── src                          # Dossier contenant le code source
│   ├── handle_get_request.c      # Implémentation du traitement des requêtes GET
│   ├── handle_head_request.c     # Implémentation du traitement des requêtes HEAD
│   ├── http_parser.c             # Implémentation du parsing des requêtes HTTP
│   ├── http_response.c           # Implémentation de l'envoi des réponses HTTP
│   └── server.c                  # Implémentation du serveur et de la gestion des connexions
├── tests                        # Dossier contenant les fichiers de test
│   ├── test_http_parser.c        # Test du parsing des requêtes HTTP
├── web_root                     # Dossier contenant les fichiers à servir
│   └── index.html                # Page HTML de test servie par le serveur
├── main.c                       # Point d'entrée principal du programme
├── Makefile                     # Fichier de compilation du projet
├── README.md                    # Documentation du projet
```

### Fonctionnalités réalisées :
- **Support de la méthode HEAD** :  Le serveur gère désormais les requêtes HEAD, et retourne uniquement les en-têtes HTTP sans le corps du fichier, à l'exception de la longueur du contenu, tout en respectant les mêmes règles que pour les requêtes GET des fichiers demandés dans le répertoire `web_root`.
- **Support de la méthode GET** : Le serveur gère les requêtes GET et retourne les fichiers demandés dans le répertoire `web_root`.
- **Serveur TCP minimal** utilisant `socket()`, `bind()`, `listen()` et `accept()`.
- **Gestion des requêtes via des threads** avec `pthread` pour permettre une gestion simultanée des clients.
- **Parsing des requêtes HTTP** :
  - Le serveur est maintenant capable de recevoir et de traiter des requêtes HTTP, incluant le parsing de la méthode HTTP (GET, POST, etc.), du chemin, de la version HTTP et des headers.
  - Les erreurs de parsing sont gérées et les requêtes valides sont traitées pour renvoyer des réponses appropriées.
  
### À venir :

- Gérer les différentes méthodes HTTP pour effectuer des actions spécifiques (POST, PUT, DELETE).
- Servir des fichiers statiques en réponse aux requêtes GET.
- Générer des réponses HTTP correctes (avec les bons codes de statut et headers).
- Optimisation de la gestion des requêtes multiples et gestion des erreurs.