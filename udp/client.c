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
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    client_fd = socket(AF_INET,SOCK_DGRAM,0);
    char input[100];
    scanf("%s",input);
    sendto(client_fd,input,sizeof(input),0,(struct sockaddr*)&server_addr,socklen);
    printf("Message sent to server : %s",input);
}