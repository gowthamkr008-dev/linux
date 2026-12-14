//client

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <unistd.h>


#if 0
int main()
{
    int sfd;
    char str[100], buff[100];
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = 5000;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    connect(sfd, (struct sockaddr *)&server, sizeof(struct sockaddr));
    send(sfd, "HI GOWTHAM", 10, 0);
    recv(sfd, buff, 20, 0);
    printf("Data: %s\n", buff);
    close(sfd);
    return 0;
}

#endif

#if 0

int main()
{
    int sfd;
    char str[100], buff[100];
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = 5500;
    server.sin_addr.s_addr = inet_addr("172.29.116.254");
    connect(sfd, (struct sockaddr *)&server, sizeof(struct sockaddr));
    while(1){
        printf("Enter data : ");
        scanf("%[^\n]",str);
        getchar();
        send(sfd,str,100,0);
        recv(sfd,buff,100,0);
        printf("server Replay : %s\n",buff);
    }
    close(sfd);
    return 0;
}

#endif


#if 0

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sfd, n;
    char str[100], buff[100];
    struct sockaddr_in server;

    sfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(5500);
    server.sin_addr.s_addr = inet_addr("172.29.116.254");

    connect(sfd, (struct sockaddr *)&server, sizeof(server));

    while (1) {
        printf("Enter data : ");
        scanf("%[^\n]", str);
        getchar();
        send(sfd, str, strlen(str), 0);

        n = recv(sfd, buff, 99, 0);
        buff[n] = '\0';
        printf("server Reply : %s\n", buff);
    }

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

int main()
{
    int sfd, n;
    char str[100], buff[100];

    struct sockaddr_in server = {0};

    // Create socket
    sfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Server address configuration
    server.sin_family = AF_INET;
    server.sin_port = htons(5500);
    server.sin_addr.s_addr = inet_addr("172.16.0.200");

    // Connect to server
    if (connect(sfd, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        perror("Connection failed");
        close(sfd);
        return 1;
    }

    printf("Connected to server successfully!\n");

    while (1)
    {
        // Enter client message
        printf("\nEnter data: ");

        if (scanf(" %99[^\n]", str) != 1)
            break;

        // Send message
        if (send(sfd, str, strlen(str), 0) <= 0) {
            perror("Send failed");
            break;
        }

        if (strcmp(str, "exit") == 0)
            break;

        // Receive server reply
        n = recv(sfd, buff, 99, 0);

        if (n <= 0) {
            printf("Server disconnected\n");
            break;
        }

        buff[n] = '\0';

        printf("Server Reply: %s\n", buff);

        if (strcmp(buff, "exit") == 0)
            break;
    }

    // Close socket
    close(sfd);

    printf("Client closed\n");

    return 0;
}


#endif