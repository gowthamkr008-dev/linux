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

  int socketfd;
  struct sockaddr_in serve_addr = {0},client_addr;
  char buff[1024];
  socklen_t addr_size;
  int n;

  // printf("Port number receive %d\n",port);


  //define socket 
  // SOCK_DGRAM  perticularly use in the udp proram
  socketfd =socket(AF_INET,SOCK_DGRAM,0);
  if(socketfd< 0){
    perror("socket Error : ");
    return -1;
  }

  serve_addr.sin_family =AF_INET;
  serve_addr.sin_port = htons(port);
  serve_addr.sin_addr.s_addr = inet_addr(ip);

  n = bind(socketfd,(struct sockaddr *)&serve_addr,sizeof(serve_addr) );
  if(n < 0){
    perror ("bind error ");
    return -1;
  }

  bzero(buff,1024);

  addr_size = sizeof(client_addr);
  packet p1 = {0};
  recvfrom(socketfd,&p1,sizeof(p1),0,(struct sockaddr *)&client_addr,&addr_size );
  printf("data received : %s\n",buff);

  printf("packet from the client %s\n",p1.buff);
  printf("packet no %d\n",p1.pocket_no);
  printf("packet size %d",p1.size);


  // ack_p ap;
  // ap.receie_size = strlen(p1.buff);
  // ap.status = 0;
  bzero(buff,1024);
  strcpy(buff,"server connected succesfully\n");
  sendto(socketfd,buff,strlen(buff),0,(struct sockaddr *)&client_addr ,sizeof(client_addr));
  printf("data sent \n");

  return 0;
}