##
## Testing targets
##

# Compile test files to object files
$(OBJ_DIR)/%.test.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) $(CRITERION_CFLAGS) -c $< -o $@

# Create object files from source files specifically for testing
$(OBJ_DIR)/%.test.lib.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build test-specific object files for source code
TEST_LIB_OBJ_FILES = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.test.lib.o,$(TEST_SRC_FILES))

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