CFLAGS = -Wall -Wextra -Werror -g -Iincludes -lpthread

SRC = main.c src/server.c src/http_parser.c 
OBJ = $(SRC:.c=.o)
TEST_SRC = tests/test_http_parser.c src/http_parser.c
TEST_OBJ = $(TEST_SRC:.c=.o)

# La cible par défaut est le serveur cherokee
all: cherokee

# Génération du binaire principal (cherokee)
cherokee: $(OBJ)
	gcc $(CFLAGS) -o cherokee $(OBJ)

# Compilation des fichiers source
%.o: %.c
	gcc $(CFLAGS) -c $< -o $@

# Génération du binaire de test (test_parser)
test_parser: $(TEST_OBJ)
	gcc $(CFLAGS) -o test_parser $(TEST_OBJ)

# Nettoyage des fichiers compilés
clean:
	rm -f cherokee test_parser $(OBJ) $(TEST_OBJ)

# Nettoyage complet
fclean: clean
	rm -f cherokee test_parser

# Récompilation complète
re: fclean all
