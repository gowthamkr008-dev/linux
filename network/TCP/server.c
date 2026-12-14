//server

#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>

#include <unistd.h>


#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#if  0
int main(){
  int sfd, nsfd;
  char str[100], buff[100];
  sfd = socket (AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = 5000;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  bind(sfd, (struct sockaddr *)&server, sizeof( struct sockaddr));
  listen(sfd, 5);
  nsfd = accept(sfd, NULL, NULL);
  recv(nsfd, buff, 10, 0); 
  printf("Client data: %s\n", buff);
  send(nsfd, "Hello friend", 13, 0); close(nsfd);
  close(sfd);
  return 0;

}

#endif

#if 0
int main(){
  int sfd, nsfd;
  char str[100], buff[100];
  sfd = socket (AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = 5500;
  server.sin_addr.s_addr = inet_addr("172.29.116.254");
  bind(sfd, (struct sockaddr *)&server, sizeof( struct sockaddr));
  listen(sfd, 5);
  nsfd = accept(sfd, NULL, NULL);
  while(1){
    recv(nsfd,buff,100,0);
    printf("client data %s\n",buff);
    printf("Replay : ");
    scanf("%[^\n]",str);
    getchar();
    send(nsfd,str,100,0);
  }
  // close(sfd);
  close(sfd);
  return 0;

}

#endif

#if 1
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sfd, nsfd, n;
    char str[100], buff[100];
    struct sockaddr_in server;

    sfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5500);
    server.sin_addr.s_addr = inet_addr("10.244.217.58");

    bind(sfd, (struct sockaddr *)&server, sizeof(server));
    listen(sfd, 5);
    nsfd = accept(sfd, NULL, NULL);

    while (1) {
        n = recv(nsfd, buff, 99, 0);
        buff[n] = '\0';
        printf("client data: %s\n", buff);

        printf("Reply : ");
        scanf("%[^\n]", str);
        getchar();
        send(nsfd, str, strlen(str), 0);
    }

    close(nsfd);
    close(sfd);
    return 0;
}
#endif