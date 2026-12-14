#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


#if 0
#include <stdio.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string.h>

// #if 1
int main()
{
    int sfd, nsfd,pid;
    char str[100] = "thank you", buff[100];
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server, client;
    server.sin_family = AF_INET;
    server.sin_port = 5500;
    server.sin_addr.s_addr =inet_addr("172.29.116.254");
    bind(sfd, (struct sockaddr *)&server, sizeof(struct sockaddr));
    listen(sfd, 2);
    int len;
    while(1)
    {
        len = sizeof(struct sockaddr);
        nsfd = accept(sfd, (struct sockaddr *)&client ,&len);
        pid = fork();
        switch(pid)
        {
            case 0:
                recv(sfd, buff, 100, 0);
                printf("Client data : %s\n", buff);
                send(sfd, str, 100, 0);
                close(nsfd);
                break;
            case -1:
                perror("ERROR: ");
                break;
        }
    }
    close(sfd);
    return 0;
}
#endif


#if 0


// int len;
// while(1){
//   len = sizeof(sruct sockeradr);
//   nsfd = accepted(sfd,(struct sockaddr *)&client,&len);
//   pit = fork();
//   switch (pid)
//   {
//   case 0:{
//     printf("%s\n",inet_ntoa(client.sin_addr));
//     recv(nsdf,buff,100,0);
//     printf("client data : %s\n",buff);
//     send(nsfd,str,100,0);
//     close(nsdf);
//     break;
//   }
//     /* code */
//     break;

//     case -1:
//     perror("error ");
//     break;

//   }
// }

// close (sfd);
// return 0;
// }

#endif

#if 1 
//chat gpt 
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    int sfd, nsfd, pid;
    char str[100] = "Thank you", buff[100];
    struct sockaddr_in server, client;
    socklen_t len;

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
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(sfd, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        perror("Bind");
        close(sfd);
        return 1;
    }

    // Listen
    listen(sfd, 2);

    printf("Server waiting for client...\n");

    while (1)
    {
        len = sizeof(client);

        // Accept
        nsfd = accept(sfd, (struct sockaddr *)&client, &len);

        if (nsfd == -1)
        {
            perror("Accept");
            continue;
        }

        // Create child process
        pid = fork();

        switch (pid)
        {
            case 0:
                close(sfd);

                int n = recv(nsfd, buff, 99, 0);

                if (n > 0)
                {
                    buff[n] = '\0';
                    printf("Client data: %s\n", buff);

                    send(nsfd, str, strlen(str), 0);
                }

                close(nsfd);
                exit(0);

            case -1:
                perror("Fork");
                close(nsfd);
                break;

            default:
                close(nsfd);
                break;
        }
    }

    close(sfd);
    return 0;
}

#endif
