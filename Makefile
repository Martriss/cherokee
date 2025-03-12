CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -Iincludes
LDFLAGS = -lpthread

SRC = main.c \
	src/server.c \
	src/http_parser.c \
	src/handle_get_request.c \
	src/handle_head_request.c \
	src/handle_post_request.c \
	src/handle_put_request.c \
      src/handle_delete_request.c \
	src/http_response.c

BUILD_DIR = build
OBJ = $(SRC:%.c=$(BUILD_DIR)/%.o)
EXEC = cherokee

all: $(BUILD_DIR) $(EXEC)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/src


$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(EXEC)

re: fclean all
