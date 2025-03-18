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
	@awk -F ':|##' '/^[^\t].+?:.*?##/ { printf "$(YELLOW)%-20s$(RESET) %s\n", $$1, $$NF }' $(MAKEFILE_LIST)