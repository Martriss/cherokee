# Documentation generation targets using Doxygen

# Check if Doxygen is installed
DOXYGEN := $(shell command -v doxygen 2> /dev/null)

# Define man pages installation directory (can be overridden)
MAN_DIR ?= /usr/local/share/man/man3

# Documentation target
doc: ## Generate documentation files
ifndef DOXYGEN
	@echo "Error: Doxygen not found. Please install doxygen."
	@echo "On macOS: brew install doxygen"
	@echo "On Debian/Ubuntu: apt-get install doxygen"
	@exit 1
else
	@echo "Generating documentation with Doxygen..."
	@doxygen Doxyfile
	@echo "Documentation generated:"
	@echo "  - HTML: doc/html/ (open doc/html/index.html in browser)"
	@echo "  - Man pages: doc/man/ (view with 'man -M $(PWD)/doc/man server.h')"
endif

# Clean documentation target
doc-clean: ## Clean documentation files
	@echo "Cleaning generated documentation..."
	@rm -rf doc/
	@echo "Documentation cleaned"

# Install man pages (requires sudo)
install-man: doc ## Install man pages (requires sudo)
	@echo "Installing man pages to $(MAN_DIR)..."
	@mkdir -p $(MAN_DIR)
	@cp -R doc/man/man3/* $(MAN_DIR)/
	@echo "Man pages installed. Try 'man server_run' or 'man http_request_t'"

# Uninstall man pages
uninstall-man: ## Uninstall man pages (requires sudo)
	@echo "Uninstalling man pages from $(MAN_DIR)..."
	@rm -f $(MAN_DIR)/server_*.3
	@rm -f $(MAN_DIR)/http_*.3
	@rm -f $(MAN_DIR)/api_*.3
	@rm -f $(MAN_DIR)/route_*.3
	@rm -f $(MAN_DIR)/client_*.3
	@rm -f $(MAN_DIR)/handle_*.3
	@echo "Man pages uninstalled"
