CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -Iincludes -lpthread

SRC = main.c \
      src/server.c \
      src/http_parser.c \
      src/handle_get_request.c \
      src/handle_head_request.c \
      src/handle_post_request.c \
      src/handle_put_request.c \
      src/http_response.c

OBJ = $(SRC:.c=.o)

EXEC = cherokee

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(EXEC)

re: fclean all
