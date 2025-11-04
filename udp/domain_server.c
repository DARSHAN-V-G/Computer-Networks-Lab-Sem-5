#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<sys/wait.h>
#include<string.h>
struct DNS{
    char ip[100];
    char dns[100];
};

#define PORT 8080

int main(){
    struct DNS dns[] = {
        {"93.184.216.34", "example.com"},
        {"142.250.190.14", "google.com"},
        {"104.18.12.123", "openai.com"},
        {"140.82.113.3", "github.com"},
        {"98.137.11.163", "yahoo.com"},
        {"176.32.103.205", "amazon.com"},
        {"157.240.20.35", "facebook.com"},
        {"17.172.224.47", "apple.com"},
        {"40.113.200.201", "microsoft.com"},
        {"52.26.14.20", "netflix.com"},
        {"129.164.179.22", "nasa.gov"},
        {"208.80.154.224", "wikipedia.org"}
    };
    int n = sizeof(dns)/sizeof(dns[0]);
    int server_fd;
    struct sockaddr_in server_addr,client_addr;
    socklen_t socklen = sizeof(client_addr);
    server_fd = socket(AF_INET,SOCK_DGRAM,0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);
    bind(server_fd,(struct sockaddr*)&server_addr,sizeof(server_addr));
    char ip[100];
    recvfrom(server_fd,ip,sizeof(ip),0,(struct sockaddr*)&client_addr,&socklen);
    printf("[Reverse DNS Server] Waiting for IP query...\n");
    printf("[Reverse DNS Server] Query received for IP: %s\n",ip);
    char dns_name[100];
    int seen=0;
    for(int i=0;i<n;i++){
        if(strcmp(ip,dns[i].ip)==0){
            strcpy(dns_name,dns[i].dns);
            seen=1;
        }
    }
    sendto(server_fd,dns_name,sizeof(dns_name),0,(struct sockaddr*)&client_addr,socklen);
    printf("[Reverse DNS Server] Sent domain: %s\n",dns_name);
    close(server_fd);
    
}