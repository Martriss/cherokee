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

### Tester la méthode POST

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
curl -X POST -d "param1=value1&param2=value2" http://localhost:8080
```

### Tester la méthode PUT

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
# Création d'un fichier
curl -X PUT -d "Hello World" http://localhost:8080/test.txt
# Réponse : 201 Created: File created successfully

# Modification du fichier existant
curl -X PUT -d "New content" http://localhost:8080/test.txt
# Réponse : 200 OK: File updated successfully
```

## Architecture du projet

Le projet est divisé en plusieurs fichiers et répertoires pour une meilleure organisation :

```
├── includes                     # Dossier contenant les fichiers d'en-tête
│   ├── handle_get_request.h      # Déclarations pour la gestion des requêtes GET
│   ├── handle_head_request.h     # Déclarations pour la gestion des requêtes HEAD
│   ├── handle_post_request.h     # Déclarations pour la gestion des requêtes POST
│   ├── handle_put_request.h      # Déclarations pour la gestion des requêtes PUT
│   ├── http_parser.h             # Déclarations pour le parsing des requêtes HTTP
│   ├── http_response.h           # Déclarations pour l'envoi des réponses HTTP
│   └── server.h                  # Déclarations pour le serveur et la gestion des connexions
├── src                          # Dossier contenant le code source
│   ├── handle_get_request.c      # Implémentation du traitement des requêtes GET
│   ├── handle_head_request.c     # Implémentation du traitement des requêtes HEAD
│   ├── handle_post_request.c     # Implémentation du traitement des requêtes POST
│   ├── handle_put_request.c      # Implémentation du traitement des requêtes PUT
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
- **Support de la méthode HEAD** : Le serveur retourne uniquement les en-têtes HTTP sans le corps du fichier.
- **Support de la méthode GET** : Le serveur gère les requêtes GET et retourne les fichiers demandés dans `web_root`.
- **Support de la méthode POST** : Le serveur traite les données envoyées en POST.
- **Support de la méthode PUT** :
  - Création d'un fichier si celui-ci n'existait pas (`201 Created`).
  - Modification du fichier si déjà existant (`200 OK`).
- **Serveur TCP multi-threadé** utilisant `pthread` pour gérer plusieurs connexions simultanées.
- **Parsing des requêtes HTTP** : Méthode, chemin, version HTTP, headers et corps des requêtes.

### À venir :
- Support de la méthode DELETE.
- Servir des fichiers statiques de manière optimisée.
- Gestion améliorée des erreurs et logs détaillés.

