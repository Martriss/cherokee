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

Cela générera un exécutable appelé `cherokee` dans le répertoire principal.

## Utilisation

### Lancer le serveur

```bash
./cherokee
```

Le serveur écoute par défaut sur le port **8080**. Vous pouvez tester les requêtes via `curl` ou `netcat` (`nc`).

### Tester la méthode GET

```bash
curl http://localhost:8080/index.html
```

### Tester la méthode HEAD

```bash
curl -I http://localhost:8080/index.html
```

### Tester la méthode POST

```bash
curl -X POST -d "param1=value1&param2=value2" http://localhost:8080
```

### Tester la méthode PUT

```bash
curl -X PUT -d "Hello World" http://localhost:8080/test.txt
curl -X PUT -d "Updated content" http://localhost:8080/test.txt
```

### Tester la méthode DELETE

```bash
curl -X DELETE http://localhost:8080/test.txt
```

### Tester le parsing via le test unitaire

Compilez le test unitaire :
```bash
make test_parser
```

Lancez le test :
```bash
./test_parser
```

## Architecture du projet

```
├── build               # Dossier de compilation
├── includes            # Fichiers d'en-tête (.h)
├── src                 # Code source (.c)
├── tests               # Tests unitaires
├── uploads             # Fichiers créés via PUT
├── web_root            # Fichiers statiques à servir (index.html)
├── Makefile            # Script de compilation
├── middleware.c        # Middleware pour le traitement des requêtes
├── main.c              # Point d'entrée du programme
├── cherokee            # Exécutable généré après compilation
├── README.md           # Documentation (ce fichier)
```

### Fonctionnalités réalisées
- Méthodes HTTP implémentées : `GET`, `HEAD`, `POST`, `PUT`, `DELETE`
- Support de la méthode DELETE : Suppression de fichiers existants.
- Serveur TCP multi-threadé utilisant `pthread`.
- Parsing des requêtes HTTP (en-têtes, corps, méthodes).
- Sauvegarde des fichiers envoyés par `PUT` dans le dossier `uploads`.
- Serveur capable de traiter des connexions simultanées.

### À venir
- Optimisation de la gestion des fichiers statiques.
- Amélioration de la gestion des erreurs et des logs.

