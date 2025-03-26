CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -I./include $(shell pkg-config --cflags libcjson)
LDFLAGS = -pthread $(shell pkg-config --libs libcjson)

SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = tests
TEST_BIN_DIR = $(BIN_DIR)/tests

# Target executable name
TARGET = $(BIN_DIR)/server

# Source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
# Exclude main.c from test builds
TEST_SRC_FILES = $(filter-out $(SRC_DIR)/main.c, $(SRC_FILES))

# Test files
TEST_FILES = $(wildcard $(TEST_DIR)/*.c)

# Object files
OBJ_FILES = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))
TEST_OBJ_FILES = $(patsubst $(TEST_DIR)/%.c,$(OBJ_DIR)/%.test.o,$(TEST_FILES))

# Criterion flags - get both compile and link flags from pkg-config
CRITERION_CFLAGS = $(shell pkg-config --cflags criterion)
CRITERION_LDFLAGS = $(shell pkg-config --libs criterion)

# Colors for pretty output
YELLOW := \033[1;33m
GREEN := \033[1;32m
RESET := \033[0m