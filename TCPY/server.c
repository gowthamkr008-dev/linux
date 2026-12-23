#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4455

int main()
{
  int sockfd;
  struct sockaddr_in serveraddr = {0};

  int newsocket;
  struct sockaddr_in newaddr;

  socklen_t addr_size;
  char buffer[1024];

  sockfd = socket(PF_INET, SOCK_STREAM, 0);
  printf("server connected succesfully\n");
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_port = htons(PORT);
  serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
  printf("bind to the port number : %d ",PORT);
  listen(sockfd, 5);
  printf("listening ....\n");
  addr_size = sizeof(newaddr);

  newsocket = accept(sockfd, (struct sockaddr *)&newaddr, &addr_size);

  strcpy(buffer, "hello");
  send(newsocket,buffer,strlen(buffer),0);
  printf("send the data to client\n");
  printf("closing the connection\n");

  return 0;
}