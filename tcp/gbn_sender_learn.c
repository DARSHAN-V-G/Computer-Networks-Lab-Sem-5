#include<stdio.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<sys/socket.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<unistd.h>
#include<time.h>
#include<fcntl.h>
#include<errno.h>
#define window_size 4
#define total 10
#define acktype 1
#define port 8080
#define TIMEOUT_SEC 2.0

typedef struct {
    int data;
    int seq;
    int type;
}Packet ;


void handleerror(const char * msg){
    perror(msg);
    exit(EXIT_FAILURE);
}
clock_t start_time;
int timer_running = 0;
void start_timer(){
    start_time=clock();
    timer_running=1;
}

void stop_timer(){
    timer_running=0;
}
int timeout(){
    if(!timer_running)return 0;
    double ela = (double) (clock() - start_time)/CLOCKS_PER_SEC;
    return ela>=TIMEOUT_SEC;
}

int main(){
    int cfd;
    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    cfd=socket(AF_INET,SOCK_STREAM,0);
    connect(cfd,(struct sockaddr*)&saddr,sizeof(saddr));
    int flag = fcntl(cfd,F_GETFL,0);
    if(flag==-1){handleerror("fcntl error");}
    if(fcntl(cfd,F_SETFL,flag | O_NONBLOCK)==-1){handleerror("Someother error");}
    int base=0;
    int data[]={10,20,30,40,50,60,70,80,90,100};
    int next=0;
    Packet pac,ack;
    while(base<total){
        while(next<base+window_size &&  next<total){
            pac.type = 0;
            pac.seq=next;
            pac.data=data[next];
            write(cfd,&pac,sizeof(Packet));
            printf("Sent Frame %d\n",next);
            if(base==next){start_timer();}
            next++;
        }
        ssize_t n = read(cfd,&ack,sizeof(Packet));
        if(n==0){
            handleerror("dis");
            break;
        }else if(n>0){
            if(ack.type==acktype){
                printf("Ack Received %d.\n",ack.seq);
                if(ack.seq>=base){
                    base = ack.seq+1;
                    if(base-1==next){stop_timer();}
                    else{start_timer();}
                    printf("Window slided to base %d\n",base);
                }
            }
        }
        if(timeout()){
            printf("Timeout... sending from %d to %d\n",base,next-1);
            start_timer();
            for(int i=base;i<next;i++){
                pac.seq=i;
                pac.type=0;
                pac.data=data[i];
                write(cfd,&pac,sizeof(Packet));
                printf("Sent Frame %d\n",i);

            }
        }
    }
    printf("All frame sent");
    close(cfd);
    return 0;
}