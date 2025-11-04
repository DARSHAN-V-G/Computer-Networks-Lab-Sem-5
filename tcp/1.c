#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/wait.h>

#define PORT 8080
#define BUFFER 1024

int main(){
    pid_t pid = fork();
    if(pid==0){
        int server_fd,client_fd;
        struct sockaddr_in serveraddr,clientaddr;
        socklen_t client_len = sizeof(clientaddr);
        server_fd = socket(AF_INET,SOCK_STREAM,0);
        int opt=1;
        setsockopt(server_fd,SOL_SOCKET,SO_REUSEPORT | SO_REUSEADDR,&opt,sizeof(opt));
        serveraddr.sin_family = AF_INET;
        serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        serveraddr.sin_port = htons(PORT);
        bind(server_fd,(struct sockaddr*)&serveraddr, sizeof(serveraddr));
        listen(server_fd,1);
        client_fd = accept(server_fd,NULL,NULL);
        char name[BUFFER];
        char order[BUFFER];
        char response[BUFFER];
        read(client_fd,name,sizeof(name));
        read(client_fd,order,sizeof(order));
        read(client_fd,response,sizeof(response));
        printf("[Server] Waiting for client connection...\n");
        printf("[Server] Client connected.\n");
        printf("[Server] Name received: %s\n",name);
        printf("[Server] Order ID received : %s\n",order);
        printf("[Server] Client response : %s\n",response);
        close(client_fd);
        close(server_fd);
        exit(0);
    }else{
        int client;
        struct sockaddr_in serveraddr;
        client = socket(AF_INET,SOCK_STREAM,0);
        serveraddr.sin_family = AF_INET;
        serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        serveraddr.sin_port = htons(PORT);
        connect(client,(struct sockaddr*)&serveraddr, sizeof(serveraddr));
        char name[BUFFER];
        char order[BUFFER];
        char response[BUFFER];
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")]='\0';
        write(client,name,sizeof(name));
        fgets(order,sizeof(order),stdin);
        order[strcspn(order,"\n")]='\0';
        write(client,order,sizeof(order));
        fgets(response,sizeof(response),stdin);
        response[strcspn(response,"\n")]='\0';
        write(client,response,sizeof(response));
        sleep(1);
        printf("[Client] Connected to server.\n");
        printf("Hello, %s\n",name);
        printf("Your order ID is : %s\n",order);
        if(strcmp(response,"yes")==0){
            printf("%s Your order has been canceled.",order);
        }else{
            printf("%s Your order remains active.",order);
        }
        close(client);
        wait(NULL);
    }
    return 0;
}