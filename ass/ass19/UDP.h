#ifndef COMMON_H
#define COMMON_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 5500
#define DATA_SIZE 64
#define CMD_SIZE 256

typedef struct {                /* command request packet */
    char command[CMD_SIZE];
    uint32_t times;
} cmd_packet;

typedef struct {                /* data packet */
    char data[DATA_SIZE];
    uint32_t pack_no;
    uint32_t n_flag;            /* valid bytes; less than 64 means last packet */
} data_packet;

typedef struct {                /* ACK packet, layout as in the slides */
    char data[DATA_SIZE];
    uint32_t pack_no;
} ack_packet;

static void set_timeout(int fd, int sec)    /* 0 means wait forever */
{
    struct timeval tv = { sec, 0 };
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
}
#endif