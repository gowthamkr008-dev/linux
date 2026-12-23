
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in serv_addr;

    int num1, num2;
    int port, result;
    char operator;
    char buffer[100];

    printf("Enter num1: ");
    scanf("%d", &num1);

    printf("Enter num2: ");
    scanf("%d", &num2);

    printf("Enter arithmetic operator: ");
    scanf(" %c", &operator);

    // Connect to relay server

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("INFO: Created relay socket\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
    {
        perror("relay connection");
        close(sockfd);
        return 1;
    }

    printf("SUCCESS: relay connection successful\n");

    send(sockfd, &operator, sizeof(operator), 0);

    recv(sockfd, &port, sizeof(port), MSG_WAITALL);

    close(sockfd);

    if (port == -1)
    {
        printf("ERROR: Invalid operator\n");
        return 1;
    }

    printf("SERVER IP 127.0.0.1\n");
    printf("SERVER PORT %d\n", port);

    // Connect to selected arithmetic server

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("INFO: Created server socket\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
    {
        perror("server connection");
        close(sockfd);
        return 1;
    }

    printf("SUCCESS: Server connection successful\n");

    sprintf(buffer, "%d %d", num1, num2);

    send(sockfd, buffer, strlen(buffer) + 1, 0);

    recv(sockfd, &result, sizeof(result), MSG_WAITALL);

    printf("RESULT: %d\n", result);

    close(sockfd);

    return 0;
}
