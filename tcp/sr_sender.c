#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include<time.h>
#define PORT 8080
#define TOTAL_FRAMES 10
#define WINDOW_SIZE 4

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    int frame_no = 0, ack, i;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    printf("Connected to server.\n");
    srand(time(NULL));

    while (frame_no < TOTAL_FRAMES) {
        int frames_sent = 0;

        // Send frames in the current window
        while (frames_sent < WINDOW_SIZE && frame_no + frames_sent < TOTAL_FRAMES) {
            printf("Sending Frame %d\n", frame_no + frames_sent);
            send(sockfd, &frame_no, sizeof(frame_no), 0);
            frames_sent++;
            sleep(1);
        }

        // Receive ACKs
        for (i = 0; i < frames_sent; i++) {
            int bytes = recv(sockfd, &ack, sizeof(ack), 0);
            if (bytes <= 0) continue;

            if (ack == -1) {
                printf("ACK lost, retransmitting Frame %d\n", frame_no + i);
                send(sockfd, &frame_no, sizeof(frame_no), 0);
                i--;  // retry same frame
            } else {
                printf("Received ACK for Frame %d\n", ack);
                frame_no++;
            }
            sleep(1);
        }
    }

    printf("All frames sent successfully.\n");
    close(sockfd);
    return 0;
}
