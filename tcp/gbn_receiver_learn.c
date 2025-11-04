#include<stdio.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<sys/socket.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<unistd.h>
#include<time.h>

#define window_size 4
#define total 10
#define acktype 1
#define port 8080

typedef struct {
    int data;
    int seq;
    int type;
}Packet ;

int main(){
    int sfd,cfd;
    srand(time(NULL));
    struct sockaddr_in saddr,caddr;
    socklen_t clen = sizeof(caddr);
    sfd = socket(AF_INET,SOCK_STREAM,0);
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    bind(sfd,(struct sockaddr*)&saddr,sizeof(saddr));
    listen(sfd,5);
    printf("GBN Server runnning..\n");
    cfd = accept(sfd,(struct sockaddr*)&caddr,&clen);
    Packet pac,ack;
    int exseq = 0;
    int data[total];
    while(exseq<total){
        read(cfd,&pac,sizeof(Packet));
        if(rand()%10 < 3){
            printf("ACK LOSS... DATA WITH SEQ NUM %d DROPPED..\n",pac.seq);
            continue;
        }
        ack.type = acktype;
        if(pac.seq==exseq){
            printf("Accepted data %d with seq num %d\n",pac.data,pac.seq);
            data[exseq]=pac.data;
            ack.seq=exseq;
            write(cfd,&ack,sizeof(Packet));
            printf("Ack %d sent.\n",ack.seq);
            exseq++;
        }else{
            printf("Got %d, but expected %d\n",pac.seq,exseq);
            ack.seq=exseq-1;
            write(cfd,&ack,sizeof(Packet));
            printf("Duplicate ACK %d sent\n",exseq-1);
        }
    }
    printf("Received data : \n");
    for(int i=0;i<total;i++){
        printf("%d, ",data[i]);
    }
    close(sfd);
    close(cfd);
    return 0;
}