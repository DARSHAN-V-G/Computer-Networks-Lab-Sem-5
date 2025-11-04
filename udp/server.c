#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/wait.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#define PORT 8080
#define BUFFER 1024
int main(){
    int server_fd;
    struct sockaddr_in server_addr,cli_addr;
    socklen_t socklen = sizeof(cli_addr);
    server_fd = socket(AF_INET,SOCK_DGRAM,0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind(server_fd,(struct sockaddr*)&server_addr,sizeof(server_addr));
    printf("Server running on port %d",PORT);
    fflush(stdout);
    char c[BUFFER];
    recvfrom(server_fd,c,sizeof(c),0,(struct sockaddr*)&cli_addr,&socklen);
    printf("Message from client : %s",c);
    char res[]= "Hello from the server";
    sendto(server_fd,res,sizeof(res),0,(struct sockaddr*)&cli_addr,socklen);
    close(server_fd);
}