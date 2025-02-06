
# Cherokee 

## Table des matières
1. [Prérequis](#prérequis)
2. [Installation](#installation)
3. [Utilisation](#utilisation)
4. [Architecture du projet](#architecture-du-projet)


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

Une fois que le projet est compilé, vous pouvez lancer le serveur :

```bash
./cherokee
```

Le serveur écoutera sur le port **8080** par défaut. Vous pouvez tester le serveur en ouvrant plusieurs terminaux et en utilisant **netcat** (`nc`) pour envoyer des requêtes HTTP :

Ouvrez un terminal, puis tapez :

```bash
nc localhost 8080
```

Le serveur répondra avec un message comme :

```
Hello from Cherokee server!
```

### Tester avec plusieurs clients

Vous pouvez ouvrir plusieurs terminaux et connecter plusieurs clients en même temps pour voir que le serveur gère les requêtes simultanées grâce aux threads.

## Architecture du projet

Le projet est divisé en plusieurs fichiers et répertoires pour une meilleure organisation :

```
cherokee/
│── Makefile             # Fichier de compilation
│── main.c               # Fonction principale du serveur
├── includes/            # Dossier pour les fichiers d'en-tête
│   ├── server.h         # Déclarations des fonctions serveur
├── src/                 # Dossier pour le code source
│   ├── server.c         # Code du serveur (création de sockets, gestion de clients)
```

### Fonctionnalités réalisées :

- **Serveur TCP minimal** utilisant `socket()`, `bind()`, `listen()` et `accept()`.
- **Gestion des requêtes via des threads** avec `pthread` pour permettre une gestion simultanée des clients.
