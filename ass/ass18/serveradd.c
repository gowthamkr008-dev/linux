// Main Server for Addition

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
  int sockfd, newfd;
  struct sockaddr_in serv_addr;
  int num1, num2, result;
  char buffer[100];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd == -1)
  {
    perror("socket");
    return 1;
  }

  printf("INFO: created server socket\n");

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(6000);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
  {
    perror("bind");
    return 1;
  }

  listen(sockfd, 5);

  printf("LISTENING: plus server is listening\n");

  while (1)
  {
    newfd = accept(sockfd, NULL, NULL);

    if (newfd == -1)
    {
      perror("accept");
      continue;
    }

    printf("ACCEPTED: accepted a connection\n");

    memset(buffer, 0, sizeof(buffer));

    if (recv(newfd, buffer, sizeof(buffer) - 1, 0) <= 0)
    {
      close(newfd);
      continue;
    }

    sscanf(buffer, "%d %d", &num1, &num2);

    printf("Client data : %d %d +\n", num1, num2);

    result = num1 + num2;

    printf("Result is %d\n", result);
    printf("Sending result to client...\n");

    send(newfd, &result, sizeof(result), 0);

    close(newfd);
  }

  close(sockfd);

  return 0;
}