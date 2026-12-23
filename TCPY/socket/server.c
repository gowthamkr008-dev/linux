#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  char *ip = "127.0.0.1";
  int port = 5566;

  int serversocket, clientsocket;
  struct sockaddr_in server_addr = {0}, client_addr;

  socklen_t addr_size;

  char buf[1024];

  int n;

  serversocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serversocket < 0)
  {
    perror("error ");
    return -1;
  }

  printf("server socket created\n");

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = port;
  server_addr.sin_addr.s_addr = inet_addr(ip);


  // bind the port 
  n = bind(serversocket,(struct sockaddr * )&server_addr,sizeof(server_addr) );
  if(n < 0){
    perror("error ");
    return -1;
  }
  printf("bint the port number : %d ",port);

  listen(serversocket,5);
  printf("listening...\n"); 


  while(1){
    addr_size = sizeof(client_addr);
    clientsocket = accept(serversocket,(struct sockaddr * )&client_addr,&addr_size );
    printf("client connected\n");
    bzero(buf,1024);
    recv(clientsocket,buf,sizeof(buf),0);

    printf("client  %s\n",buf);
    bzero(buf,1024);
    strcpy(buf,"hi this is server have a nice day");
    printf("server sending :  \"%s\"\n",buf);
    send(clientsocket,buf,strlen(buf),0);

    close(clientsocket);
    printf("client disconnect\n");

  }

      return 0;
}