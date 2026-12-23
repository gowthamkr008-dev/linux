
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, newfd;
    struct sockaddr_in serv_addr;
    char operator;
    int port;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        perror("socket");
        return 1;
    }

    printf("INFO: created relay socket\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
    {
        perror("bind");
        return 1;
    }

    listen(sockfd, 5);

    printf("LISTENING: relay server is listening\n");

    while (1)
    {
        newfd = accept(sockfd, NULL, NULL);

        if (newfd == -1)
            continue;

        printf("ACCEPTED: relay server accepted connection\n");

        if (recv(newfd, &operator, sizeof(operator), 0) <= 0)
        {
            close(newfd);
            continue;
        }

        switch (operator)
        {
            case '+':
                port = 6000;
                break;

            case '-':
                port = 6001;
                break;

            case '*':
                port = 6002;
                break;

            case '/':
                port = 6003;
                break;

            case '%':
                port = 6004;
                break;

            default:
                port = -1;
                break;
        }

        send(newfd, &port, sizeof(port), 0);

        close(newfd);
    }

    close(sockfd);

    return 0;
}
