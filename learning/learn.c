#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080

int main() {
    pid_t pid = fork();

    if (pid < 0) { 
        perror("fork"); 
        exit(1); 
    }

    if (pid == 0) {
        /* ---------- SERVER ---------- */
        int server_fd, client_fd;
        struct sockaddr_in server_addr;
        char buffer[100];
        int opt = 1;

        // Create server socket
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd < 0) {
            perror("socket");
            exit(1);
        }

        // Allow address reuse (avoids "Address already in use" error)
        if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
            perror("setsockopt");
            exit(1);
        }

        // Configure server address
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(PORT);

        // Bind socket to the address and port
        if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind");
            exit(1);
        }

        // Start listening for connections
        if (listen(server_fd, 1) < 0) {
            perror("listen");
            exit(1);
        }

        printf("[Server] Waiting for client...\n");

        // Accept client connection
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        printf("[Server] Client connected!\n");

        // Receive message
        read(client_fd, buffer, sizeof(buffer));
        printf("[Server] Received: %s\n", buffer);

        // Send reply
        char reply[] = "Hello from server!";
        write(client_fd, reply, strlen(reply));

        close(client_fd);
        close(server_fd);
        exit(0);
    } 
    else {
        /* ---------- CLIENT ---------- */
        sleep(1); // give server time to start

        int client_sock;
        struct sockaddr_in server_addr;
        char buffer[100];

        // Create client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket");
            exit(1);
        }

        // Configure server address
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        // Connect to server
        if (connect(client_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect");
            exit(1);
        }

        // Send message to server
        char message[] = "Hi Server, this is Client!";
        write(client_sock, message, strlen(message));

        // Receive reply
        read(client_sock, buffer, sizeof(buffer));
        printf("[Client] Received: %s\n", buffer);

        close(client_sock);
        wait(NULL); // Wait for child process (server) to end
    }

    return 0;
}
