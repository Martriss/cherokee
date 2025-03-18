# Main Makefile - includes all fragment files

# Include all configuration
include Makefile.d/config.mk

# Define phony targets
.PHONY: all clean test run-tests help

# Include all fragments
include Makefile.d/main.mk
include Makefile.d/test.mk
include Makefile.d/utils.mk
