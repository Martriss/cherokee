CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -I./include
LDFLAGS = -pthread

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

.PHONY: all clean test run-tests help

# Colors for pretty output
YELLOW := \033[1;33m
GREEN := \033[1;32m
RESET := \033[0m

##
## Main targets
##

.DEFAULT_GOAL := run

all: directories $(TARGET) ## Build the server application

# Create directories if they don't exist
directories: ## Create necessary directories for build
	mkdir -p $(OBJ_DIR) $(BIN_DIR) $(TEST_BIN_DIR)

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile test files to object files
$(OBJ_DIR)/%.test.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) $(CRITERION_CFLAGS) -c $< -o $@

# Link object files to executable
$(TARGET): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $(TARGET) $(LDFLAGS)

# Create object files from source files specifically for testing
$(OBJ_DIR)/%.test.lib.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build test-specific object files for source code
TEST_LIB_OBJ_FILES = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.test.lib.o,$(TEST_SRC_FILES))

##
## Testing targets
##

test: directories $(TEST_OBJ_FILES) $(TEST_LIB_OBJ_FILES) ## Build tests
	@echo "Building tests..."
	@for test_obj in $(TEST_OBJ_FILES); do \
		test_name=$$(basename $$test_obj .test.o); \
		echo "Building $$test_name..."; \
		$(CC) $(CFLAGS) $(CRITERION_CFLAGS) $$test_obj $(TEST_LIB_OBJ_FILES) -o $(TEST_BIN_DIR)/$$test_name $(LDFLAGS) $(CRITERION_LDFLAGS); \
	done

run-tests: test ## Build and run all tests
	@echo "Running tests..."
	@for test_bin in $(TEST_BIN_DIR)/*; do \
		echo "Running $$(basename $$test_bin)..."; \
		$$test_bin || exit 1; \
	done

##
## Utility targets
##

clean: ## Clean all build artifacts
	rm -rf $(OBJ_DIR) $(BIN_DIR)

clean-tests: ## Clean only test artifacts
	rm -rf $(OBJ_DIR)/*.test.o $(OBJ_DIR)/*.test.lib.o $(TEST_BIN_DIR)

run: all ## Run the server
	$(TARGET)

debug: CFLAGS += -g -DDEBUG ## Build with debug symbols
debug: clean all

release: CFLAGS += -O3 -DNDEBUG ## Build optimized release version
release: clean all

help: ## Show this help message
	@echo "$(GREEN)Available targets:$(RESET)"
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | sort | awk 'BEGIN {FS = ":.*?## "}; {printf "$(YELLOW)%-20s$(RESET) %s\n", $$1, $$2}'
