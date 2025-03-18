#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include "server.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Test server initialization
Test(server, initialization) {
    server_config_t config;
    config.port = 9876; // Use a port unlikely to be in use
    strcpy(config.root_dir, "./www");
    config.num_routes = 0;
    config.routes = NULL;
    
    int server_fd = server_init(&config);
    
    // Verify socket creation succeeded
    cr_assert_gt(server_fd, 0, "Server initialization should return a valid file descriptor");
    
    // Verify socket is non-blocking
    int flags = fcntl(server_fd, F_GETFL, 0);
    cr_assert_neq(flags & O_NONBLOCK, 0, "Server socket should be non-blocking");
    
    // Clean up
    close(server_fd);
}

// Test client initialization
Test(server, client_initialization) {
    client_t client;
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(8080);
    
    // Initialize client
    init_client(&client, 5, address);
    
    // Verify client initialization
    cr_assert_eq(client.socket, 5, "Client socket should be set correctly");
    cr_assert_eq(client.address.sin_family, AF_INET, "Client address family should be set correctly");
    cr_assert_eq(client.address.sin_port, htons(8080), "Client port should be set correctly");
    cr_assert_eq(client.buffer_offset, 0, "Client buffer offset should be 0");
    cr_assert_eq(client.request_complete, 0, "Client request_complete should be 0");
}

// Test client cleanup
Test(server, client_cleanup) {
    client_t client;
    
    // Setup client with mock data
    client.socket = 5;
    client.buffer_offset = 100;
    client.request_complete = 1;
    client.response.body = strdup("Test response");
    client.request.body = strdup("Test request");
    
    // Clean up client
    close_client(&client);
    
    // Verify cleanup
    cr_assert_eq(client.socket, -1, "Client socket should be set to -1 after cleanup");
    cr_assert_null(client.response.body, "Client response body should be freed");
    cr_assert_null(client.request.body, "Client request body should be freed");
}

// Test server cleanup
Test(server, cleanup) {
    server_config_t config;
    
    // Setup config with mock data
    config.routes = malloc(sizeof(route_t) * 2);
    config.num_routes = 2;
    
    // Clean up server
    int result = server_cleanup(&config);
    
    // Verify cleanup
    cr_assert_eq(result, 0, "Server cleanup should return 0");
    cr_assert_null(config.routes, "Server routes should be freed");
}
