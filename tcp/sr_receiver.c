#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include<time.h>
#define PORT 8080
#define LOSS_PROBABILITY 30  // 30% chance to lose ACK

int main() {
    int sockfd, newsock;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len = sizeof(cliaddr);
    int frame_no, random_val;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    printf("Server listening on port %d...\n", PORT);

    newsock = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (newsock < 0) {
        perror("Accept failed");
        exit(1);
    }

    printf("Client connected.\n");
    srand(time(NULL));

    while (1) {
        int bytes = recv(newsock, &frame_no, sizeof(frame_no), 0);
        if (bytes <= 0) break;

        printf("Received Frame %d\n", frame_no);

        random_val = rand() % 100;
        if (random_val < LOSS_PROBABILITY) {
            printf("Simulating ACK loss for Frame %d\n", frame_no);
            int lost_ack = -1;
            send(newsock, &lost_ack, sizeof(lost_ack), 0);
        } else {
            printf("Sending ACK for Frame %d\n", frame_no);
            send(newsock, &frame_no, sizeof(frame_no), 0);
        }

        sleep(1);
    }

    close(newsock);
    close(sockfd);
    return 0;
}
