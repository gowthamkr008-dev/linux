#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>


typedef struct data_t{
  char buff[150];
  int size;
  int pocket_no;
}packet;

typedef struct ack_pack{
  int status;
  int receie_size;
}ack_p;


int main(int argc , char *argv[]){
  if(argc !=2){
    printf("usage %s <port>\n",argv[0]);
    return -1;
  }

  char *ip = "127.0.0.1";
  int port = atoi(argv[1]);

  int sockfd;
  struct sockaddr_in addr;
  char buff[1024];
  socklen_t addr_size;
  int n;

  // printf("Port number receive %d\n",port);


  //define socket 
  // SOCK_DGRAM  perticularly use in the udp proram
  sockfd =socket(AF_INET,SOCK_DGRAM,0);
  if(sockfd< 0){
    perror("socket Error : ");
    return -1;
  }

  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = inet_addr(ip);


  //send data to server

  // bzero(buff,1024);
  // strcpy(buff,"Hello world");

  
  packet p1 = {0};
  strcpy(p1.buff,"hi this the first packet to send the as a client");
  p1.size = strlen(p1.buff);
  p1.pocket_no = 1;
  sendto(sockfd,&p1,sizeof(p1),0,(struct sockaddr *)&addr,sizeof(addr) );
  // printf("data sent %s\n",buff);

  ack_p ap;

  // bzero(buff,1024);
  addr_size = sizeof(addr);
  recvfrom(sockfd,&ap,sizeof(ap),0,(struct sockaddr *)&addr,&addr_size);
  printf("data receiver : %d\n",ap.receie_size);
  printf("status of packet : %d\n",ap.status);





  return 0;


}