#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#define PORT 9090
#define BUF 1024

void err(const char *msg) { perror(msg); exit(EXIT_FAILURE); }

int main() {
    pid_t pid = fork();
    if (pid < 0) err("fork");

    if (!pid) { // ---- Server ----
        int sfd, cfd; char buf[BUF], name[BUF], id[BUF], resp[BUF];
        struct sockaddr_in serv = {AF_INET, htons(PORT), inet_addr("127.0.0.1")};

        if ((sfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) err("socket");
        int opt = 1; setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        if (bind(sfd, (struct sockaddr*)&serv, sizeof(serv)) < 0) err("bind");
        if (listen(sfd, 1) < 0) err("listen");

        printf("[Server] Waiting for client connection...\n");
        cfd = accept(sfd, NULL, NULL);
        if (cfd < 0) err("accept");
        printf("[Server] Client connected.\n");

        read(cfd, name, BUF); name[strcspn(name, "\r\n")] = 0;
        printf("[Server] Name received: %s\n", name);

        read(cfd, id, BUF); id[strcspn(id, "\r\n")] = 0;
        printf("[Server] Order ID received: %s\n", id);

        read(cfd, resp, BUF); resp[strcspn(resp, "\r\n")] = 0;
        printf("[Server] Client response: %s\n", resp);

        close(cfd); close(sfd); exit(0);
    }

    // ---- Client ----
    sleep(1);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) err("socket (client)");

    struct sockaddr_in serv = {AF_INET, htons(PORT), inet_addr("127.0.0.1")};
    if (connect(sock, (struct sockaddr*)&serv, sizeof(serv)) < 0) err("connect");

    printf("[Client] Connected to server.\n");
    char name[BUF], id[BUF], resp[BUF];

    fgets(name, BUF, stdin); name[strcspn(name, "\n")] = 0; write(sock, name, strlen(name));
    fgets(id, BUF, stdin); id[strcspn(id, "\n")] = 0; write(sock, id, strlen(id));
    fgets(resp, BUF, stdin); resp[strcspn(resp, "\n")] = 0; write(sock, resp, strlen(resp));

    printf("Hello, %s\nYour order ID is: %s\n", name, id);
    printf("%s Your order %s.\n", id, strcmp(resp, "yes") ? "remains active" : "has been canceled");

    close(sock); wait(NULL);
    return 0;
}
