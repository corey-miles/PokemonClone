
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 4096

int main() {

    // Render provides the port through an environment variable.
    char *port_env = getenv("PORT");

    int port = port_env ? atoi(port_env) : 10000;

    // Create a TCP socket.
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address.
    struct sockaddr_in address;

    memset(&address, 0, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Allow address reuse.
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // Bind socket to address and port.
    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // Start listening for connections.
    if (listen(server_fd, 10) < 0) {
        perror("Listen failed");
        return 1;
    }

    printf("Server listening on port %d\n", port);

    // Continuously accept incoming connections.
    while (1) {

        int client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        char buffer[BUFFER_SIZE] = {0};

        // Read incoming HTTP request.
        read(client_fd, buffer, BUFFER_SIZE - 1);

        printf("Received request:\n%s\n", buffer);

        // Determine which endpoint was requested.
        char *body;

        if (strstr(buffer, "GET /health") != NULL) {
            body = "{\"status\":\"healthy\"}";
        }
        else {
            body = "{\"status\":\"connected\","
                   "\"message\":\"Hello from C!\"}";
        }

        // Build HTTP response.
        char response[BUFFER_SIZE];

        int body_length = strlen(body);

        int response_length = snprintf(
            response,
            sizeof(response),
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: %d\r\n"
            "Connection: close\r\n"
            "\r\n"
            "%s",
            body_length,
            body
        );

        // Send response to client.
        send(client_fd, response, response_length, 0);

        close(client_fd);
    }

    close(server_fd);

    return 0;
}
