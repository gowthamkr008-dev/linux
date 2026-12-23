#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4455
//nc 127.0.0.1 -l 4455 use as a server
int main()
{
  int clientsocket;
  struct sockaddr_in serveraddr = {0};
  char buffer[1024];

  clientsocket = socket(PF_INET, SOCK_STREAM, 0);
  printf("client connected syccesfully\n");

  serveraddr.sin_family = AF_INET;
  serveraddr.sin_port = htons(PORT);
  serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  connect(clientsocket, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
printf("connect to server\n");
  recv(clientsocket, buffer, 1024, 0);
  printf("data receive %s", buffer);
  printf("closing the connection\n");



  return 0;
}