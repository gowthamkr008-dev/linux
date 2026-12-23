#include <fcntl.h>
#include <sys/wait.h>
#include "UDP.h"

#define MAX_ARGS 32

/* Run the command 'times' times with stdout and stderr redirected to the file */
static void run_command(char *command, uint32_t times, const char *file)
{
    char *argv[MAX_ARGS];
    int argc = 0; 

    char * token = strtok(command," ");
    while(token != NULL && argc < MAX_ARGS -1){
        argv[argc++] = token;
        token = strtok(NULL," \t");
    }
    argv[argc] = NULL;

    int fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) { 
      perror("open"); 
      return; 
    }

    for (int  i = 0; argc > 0 && i < times; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            int null_fd = open("/dev/null", O_RDONLY);
            dup2(null_fd, STDIN_FILENO);
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            execvp(argv[0], argv);
            printf("Error ");
            exit(127);
        }
        if (pid < 0) {
           perror("fork"); 
           break;
          }
          if(pid > 0){
            waitpid(pid, NULL, 0);
          }
    }
    close(fd);
}

/* Stop-and-wait: resend until the matching ACK arrives */
static int send_reliable(int sfd, const data_packet *pkt, const struct sockaddr_in *client)
{
    for (int attempt = 0; attempt < 5; attempt++) {
        sendto(sfd, pkt, sizeof(*pkt), 0, (const struct sockaddr *)client, sizeof(*client));

        ack_packet ack;
        struct sockaddr_in from;
        socklen_t len = sizeof(from);
        ssize_t n = recvfrom(sfd, &ack, sizeof(ack), 0, (struct sockaddr *)&from, &len);
        if (n == sizeof(ack) && ack.pack_no == pkt->pack_no &&
            from.sin_port == client->sin_port &&
            from.sin_addr.s_addr == client->sin_addr.s_addr)
            return 0;
    }
    return -1;
}

static void send_file(int sfd, const char *file, const struct sockaddr_in *client)
{
    FILE *fp = fopen(file, "rb");
    if (!fp) {
        perror("fopen"); 
        return;
    }

    set_timeout(sfd, 1);
    uint32_t no = 1;
    size_t n;
    do {
        data_packet pkt = {0};
        n = fread(pkt.data, 1, DATA_SIZE, fp);
        fwrite(pkt.data, 1, n, stdout);         /* print on the server too */
        pkt.pack_no = htonl(no++);
        pkt.n_flag = htonl((uint32_t)n);
        if (send_reliable(sfd, &pkt, client) < 0) {
            fprintf(stderr, "No ACK from client, giving up\n");
            break;
        }
    } while (n == DATA_SIZE);
    fflush(stdout);
    set_timeout(sfd, 0);
    fclose(fp);
}

int main(void)
{
    int sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sfd < 0) {
         perror("socket"); 
         return 1;
    }

    struct sockaddr_in server = {0};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if (bind(sfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
         return 1;
    }

    for (unsigned count = 1; ; ) {
        cmd_packet req;
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        if (recvfrom(sfd, &req, sizeof(req), 0, (struct sockaddr *)&client, &len) != sizeof(req))
            continue;
        req.command[CMD_SIZE - 1] = '\0';

        char file[64];
         count++;
        snprintf(file, sizeof(file), "server_output.txt");
        run_command(req.command, ntohl(req.times), file);
        send_file(sfd, file, &client);
    }
}