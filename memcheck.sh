#!/bin/bash

# Define colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Default binary name
BINARY="bin/server"
TEST_DURATION=10  # seconds to run server
PORT=8999         # use non-standard port for testing

# Process command line arguments
if [ $# -gt 0 ]; then
    BINARY="$1"
fi

# Check if binary exists
if [ ! -f "$BINARY" ]; then
    echo -e "${RED}Error: Binary '$BINARY' not found${NC}"
    echo "Usage: $0 [binary_name]"
    exit 1
fi

echo -e "${YELLOW}Running memory leak detection on '$BINARY'...${NC}"

# Start server with MallocStackLogging enabled and on test port
echo -e "${BLUE}Starting server (will run for $TEST_DURATION seconds)...${NC}"
MallocStackLogging=1 ./$BINARY -p $PORT > /dev/null 2>&1 &
SERVER_PID=$!

# Wait for server to initialize
sleep 2

# Make sure the server is actually running
if ! ps -p $SERVER_PID > /dev/null; then
    echo -e "${RED}Server failed to start${NC}"
    exit 1
fi

echo -e "${BLUE}Server running with PID: $SERVER_PID${NC}"
echo -e "${BLUE}Sending some test requests...${NC}"

# Send a few test requests to exercise the server
for i in {1..5}; do
    curl -s "http://localhost:$PORT/" > /dev/null
    curl -s "http://localhost:$PORT/api/hello" > /dev/null
done

# Wait a bit more
echo -e "${BLUE}Waiting to allow memory operations to complete...${NC}"
sleep 3

# Check for leaks on the running process
echo -e "${YELLOW}Checking for memory leaks...${NC}"
LEAK_REPORT=$(leaks $SERVER_PID)
LEAK_STATUS=$?

# Kill the server process gracefully
echo -e "${BLUE}Stopping server...${NC}"
kill -TERM $SERVER_PID
wait $SERVER_PID 2>/dev/null

# Display results
echo -e "${BLUE}Leak detection results:${NC}"
echo "$LEAK_REPORT"

if [ $LEAK_STATUS -eq 0 ]; then
    echo -e "${GREEN}No memory leaks detected!${NC}"
    exit 0
else
    echo -e "${RED}Memory leaks detected. See output above for details.${NC}"
    exit 1
fi