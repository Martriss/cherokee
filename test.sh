#!/bin/bash

# Make sure the server is running on port 8080 before running this test

SERVER_URL="http://localhost:8080"
PASS=0
FAIL=0

# Function to report test results
report_test() {
  local test_name=$1
  local status=$2
  local message=$3
  
  if [ $status -eq 0 ]; then
    echo "✅ PASS: $test_name"
    PASS=$((PASS+1))
  else
    echo "❌ FAIL: $test_name - $message"
    FAIL=$((FAIL+1))
  fi
}

# Test 1: Get the index.html file
echo "Test 1: Get index.html"
response=$(curl -s -o /dev/null -w "%{http_code}" $SERVER_URL/)
if [ "$response" -eq 200 ]; then
  report_test "Get index.html" 0
else
  report_test "Get index.html" 1 "Expected status code 200, got $response"
fi

# Test 2: Get a CSS file
echo "Test 2: Get CSS file"
response=$(curl -s -o /dev/null -w "%{http_code}" $SERVER_URL/css/style.css)
if [ "$response" -eq 200 ]; then
  report_test "Get CSS file" 0
else
  report_test "Get CSS file" 1 "Expected status code 200, got $response"
fi

# Test 3: Get a non-existent file
echo "Test 3: Get non-existent file"
response=$(curl -s -o /dev/null -w "%{http_code}" $SERVER_URL/nonexistent.html)
if [ "$response" -eq 404 ]; then
  report_test "Get non-existent file" 0
else
  report_test "Get non-existent file" 1 "Expected status code 404, got $response"
fi

# Test 4: Get the JSON data file
echo "Test 4: Get JSON data"
response=$(curl -s -o /dev/null -w "%{http_code}" $SERVER_URL/data.json)
if [ "$response" -eq 200 ]; then
  report_test "Get JSON data" 0
else
  report_test "Get JSON data" 1 "Expected status code 200, got $response"
fi

# Test 5: Try the custom API endpoint
echo "Test 5: Get API hello endpoint"
response=$(curl -s $SERVER_URL/api/hello)
expected='{"message": "Hello, World!", "status": "success"}'
if [ "$response" == "$expected" ]; then
  report_test "API hello endpoint" 0
else
  report_test "API hello endpoint" 1 "Expected '$expected', got '$response'"
fi

# Print summary
echo ""
echo "Test Summary:"
echo "-------------"
echo "Total: $((PASS+FAIL)) | Passed: $PASS | Failed: $FAIL"

if [ $FAIL -eq 0 ]; then
  echo "All tests passed! 🎉"
  exit 0
else
  echo "Some tests failed. 😢"
  exit 1
fi
