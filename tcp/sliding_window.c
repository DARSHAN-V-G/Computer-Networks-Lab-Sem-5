#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <errno.h>
#define PORT 8080
#define WINDOW_SIZE 4
#define TOTAL_FRAMES 10
#define TIMEOUT_SEC 2
typedef struct {
    int seq_no;
    char data[50];
} Frame;
// Function to send a frame
void send_frame(int sock, Frame *f) {
    send(sock, f, sizeof(Frame), 0);
    printf("[SENDER] Sent frame %d: %s\n", f->seq_no, f->data);
}
// Function to receive ACK
int receive_ack(int sock, int *ack_no) {
    return recv(sock, ack_no, sizeof(int), 0);
}
// Receiver process (child)
void receiver_process() {
    int server_fd, new_sock;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    Frame frame;
    int expected_seq = 0;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);
    printf("[RECEIVER] Listening on port %d...\n", PORT);

    new_sock = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    printf("[RECEIVER] Connection established with sender.\n");

    while (1) {
        int bytes = recv(new_sock, &frame, sizeof(frame), 0);
        if (bytes <= 0)
            break;

        printf("[RECEIVER] Received frame %d: %s\n", frame.seq_no, frame.data);

        if (frame.seq_no == expected_seq) {
            printf("[RECEIVER] Accepted frame %d\n", frame.seq_no);
            expected_seq++;
        } else {
            printf("[RECEIVER] Discarded frame %d (expected %d)\n", frame.seq_no, expected_seq);
        }

        // Send ACK for last correctly received frame
        int ack = expected_seq - 1;
        send(new_sock, &ack, sizeof(int), 0);
        printf("[RECEIVER] Sent ACK %d\n\n", ack);

        if (expected_seq >= TOTAL_FRAMES)
            break;
    }

    close(new_sock);
    close(server_fd);
}

// Sender process (parent)
void sender_process() {
    sleep(1); // Give receiver time to start
    int sock;
    struct sockaddr_in serv_addr;
    Frame frames[TOTAL_FRAMES];
    int base = 0, next_seq = 0;
    int ack_no;
    struct timeval start_time, current_time;

    // Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        sleep(1); // wait until receiver is ready

    printf("[SENDER] Connected to receiver.\n\n");

    // Prepare frames
    for (int i = 0; i < TOTAL_FRAMES; i++) {
        frames[i].seq_no = i;
        sprintf(frames[i].data, "Frame data %d", i);
    }

    gettimeofday(&start_time, NULL);

    while (base < TOTAL_FRAMES) {
        // Send frames within window
        while (next_seq < base + WINDOW_SIZE && next_seq < TOTAL_FRAMES) {
            send_frame(sock, &frames[next_seq]);
            next_seq++;
        }

        // Set timeout
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        struct timeval timeout = {TIMEOUT_SEC, 0};

        int activity = select(sock + 1, &readfds, NULL, NULL, &timeout);

        if (activity > 0 && FD_ISSET(sock, &readfds)) {
            if (receive_ack(sock, &ack_no) > 0) {
                printf("[SENDER] Received ACK %d\n\n", ack_no);
                if (ack_no >= base) {
                    base = ack_no + 1;
                }
            }
        } else {
            // Timeout → retransmit window
            printf("[SENDER] Timeout! Retransmitting window [%d-%d]\n", base, next_seq - 1);
            for (int i = base; i < next_seq; i++) {
                send_frame(sock, &frames[i]);
            }
            printf("\n");
        }
    }

    printf("[SENDER] All frames sent and acknowledged.\n");
    close(sock);
}

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        receiver_process(); // Child
    } else {
        sender_process();   // Parent
    }

    return 0;
}
