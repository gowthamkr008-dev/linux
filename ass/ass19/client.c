#include "UDP.h"

int main(int argc, char *argv[])
{
    const char *ip = "127.0.0.1";
    cmd_packet req = {0};
    int times;

    printf("Enter any standard LS command : ");
    scanf("%255[^\n]",req.command);
    
    req.command[strlen(req.command)-1] = '\0';
    printf("Enter n time to execute : ");
    fflush(stdout);
    scanf("%d",&times);
    req.times = htonl(times);

    int sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sfd < 0) { 
      perror("socket"); 
      return 1; 
    }


    struct sockaddr_in server = {0};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(ip);
    if (connect(sfd, (struct sockaddr *)&server, sizeof(server)) < 0) 
    {
       perror("connect"); 
       return 1;
      }

    char file[64];
    snprintf(file, sizeof(file), "client_output.txt");
    FILE *fp = fopen(file, "w");
    if (!fp) 
    {
       perror("fopen");
       return 1;
      }

    set_timeout(sfd, 10);
    send(sfd, &req, sizeof(req), 0);

    uint32_t expected = 1;
    int done = 0;
    while(1){
        data_packet pkt;
        if (recv(sfd, &pkt, sizeof(pkt), 0) != sizeof(pkt)) {
            if (done)
             break;                    /* no more retransmissions */
            fprintf(stderr, "No response from server\n");
            fclose(fp);
            return 1;
        }
        uint32_t no = ntohl(pkt.pack_no), n = ntohl(pkt.n_flag);
        if (n > DATA_SIZE || no > expected) 
        continue;

        if (no == expected && !done) {          /* new packet, not a duplicate */
            fwrite(pkt.data, 1, n, fp);
            fwrite(pkt.data, 1, n, stdout);
            printf("\n(%u bytes of packet %u received from server, sending ack)\n", n, no);
            expected++;
            if (n < DATA_SIZE) {
                done = 1;
                set_timeout(sfd, 2);            /* linger in case the last ACK is lost */
            }
        }
        ack_packet ack = {0};
        ack.pack_no = pkt.pack_no;
        send(sfd, &ack, sizeof(ack), 0);
    }
    fclose(fp);
    close(sfd);
    return 0;
}