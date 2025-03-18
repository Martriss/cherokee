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

# Link object files to executable
$(TARGET): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $(TARGET) $(LDFLAGS)