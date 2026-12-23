#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  char *ip = "127.0.0.1";
  int port = 5566;

  int sock;
  struct sockaddr_in addr = {0};

  socklen_t addr_size;

  char buf[1024];

  int n;

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0)
  {
    perror("error ");
    return -1;
  }

  printf("server socket created\n");

  addr.sin_family = AF_INET;
  addr.sin_port = port;
  addr.sin_addr.s_addr = inet_addr(ip);


  n = connect(sock,(struct sockaddr * )&addr,sizeof(addr) );
  
  printf("connected to server\n");


  bzero(buf,1024);
  strcpy(buf,"HELLO this is client");
  printf("client %s\n",buf);
  send(sock,buf,strlen(buf),0);

  bzero(buf,1024);
  recv(sock,buf,sizeof(buf),0);
  printf("From the server :  \"%s\"\n",buf);

  close(sock);
  printf("disconnect form server\n");
  


  return 0;

}