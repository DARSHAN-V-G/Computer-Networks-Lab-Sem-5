#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/wait.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#define PORT 8080

int main(){
    int client_fd;
    struct sockaddr_in server_addr;
    socklen_t socklen = sizeof(server_addr);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);
    client_fd = socket(AF_INET,SOCK_DGRAM,0);
    char ip[100];
    scanf("%s",ip);
    sendto(client_fd,ip,sizeof(ip),0,(struct sockaddr*)&server_addr,socklen);
    printf("[Reverse DNS Client] Query sent for IP: %s",ip);
    char buffer[100];
    recvfrom(client_fd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,&socklen);
    printf("[Reverse DNS Client] Domain received: %s",buffer);
    close(client_fd);

}