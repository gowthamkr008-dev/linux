
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


#if 0
int main()
{
    int sfd, n;
    char str[100], buff[100];

    struct sockaddr_in server;

    // Create socket
    sfd = socket(AF_INET, SOCK_STREAM, 0);

    // Server address configuration
    server.sin_family = AF_INET;
    server.sin_port = 5500;
    server.sin_addr.s_addr = inet_addr("172.16.1.105");

    // Connect to server
    connect(sfd,(struct sockaddr *)&server,sizeof(struct sockaddr));
    printf("enter data: ");
    scanf("%[^\n]",str);
      getchar();
    send(sfd,str,100,0);
    recv(sfd,buff,100,0);
    printf("server %s\n",buff);
    close(sfd);


    return 0;
}

#endif


#if 0
//client
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <unistd.h>
#if 1

int main() {
    int sfd;
    char str[100] , buff[100];
    struct sockaddr_in server;
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = 5500;
    server.sin_addr.s_addr = inet_addr( "172.20.158.188");
    connect(sfd, (struct sockaddr *)&server, sizeof(server));
    printf("Enter data : ");
    scanf("%[^\n]", str);
    getchar();
    send(sfd, str, 100, 0);
    recv(sfd, buff, 99, 0);
    printf("server Reply : %s\n", buff);
    close(sfd);
    return 0;
}
#endif

#endif

#if 1

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sfd, n;
    char str[100], buff[100];
    struct sockaddr_in server;

    // Create socket
    sfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sfd == -1)
    {
        perror("Socket");
        return 1;
    }

    // Server address
    server.sin_family = AF_INET;
    server.sin_port = htons(5500);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect
    if (connect(sfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Connection failed");
        close(sfd);
        return 1;
    }

    // Get client input
    printf("Enter data: ");
    scanf("%99[^\n]", str);

    // Send data
    send(sfd, str, strlen(str), 0);

    // Receive server reply
    n = recv(sfd, buff, 99, 0);

    if (n > 0)
    {
        buff[n] = '\0';
        printf("Server Reply: %s\n", buff);
    }

    close(sfd);

    return 0;
}


#endif