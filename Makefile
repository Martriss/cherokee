CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -I./include
LDFLAGS = -pthread

SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Target executable name
TARGET = $(BIN_DIR)/server

# Source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)

# Object files
OBJ_FILES = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))


.PHONY: all clean test run-tests

all: directories $(TARGET)

# Create directories if they don't exist
directories:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files to executable
$(TARGET): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $(TARGET) $(LDFLAGS)

# Clean up
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Run the server
run: all
	$(TARGET)

# Debug build
debug: CFLAGS += -g -DDEBUG
debug: clean all

# Optimized build
release: CFLAGS += -O3 -DNDEBUG
release: clean all
