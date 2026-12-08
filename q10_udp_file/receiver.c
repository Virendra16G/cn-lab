/* Q10: UDP file RECEIVER - saves each incoming file as received_<name>. Press Ctrl+C to stop.
 * Build : gcc receiver.c -o receiver      (Windows/MinGW: add -lws2_32)
 * Run   : ./receiver   (start first, then run ./sender on the other machine) */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090
#define SIZE 1024

struct Packet {
    int seq;
    int end;
    char data[SIZE];
};

int main() {
    int s;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);
    struct Packet p;

    s = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));

    FILE *fp = fopen("received_file", "wb");

    if(fp == NULL) {
        perror("File open");
        close(s);
        return 1;
    }

    int expected = 0;

    printf("UDP File Server Waiting...\n");

    while(1) {
        int n = recvfrom(s, &p, sizeof(p), 0,
                         (struct sockaddr *)&client, &len);

        if(n < sizeof(int) * 2) {
            printf("Invalid packet received.\n");
            break;
        }

        if(p.seq == expected) {
            if(p.end == 0)
                fwrite(p.data, 1, n - 2 * sizeof(int), fp);

            expected++;
        }

        int ack = expected - 1;

        sendto(s, &ack, sizeof(ack), 0,
               (struct sockaddr *)&client, len);

        if(p.end == 1 && p.seq == expected - 1)
            break;
    }

    fclose(fp);
    printf("File received successfully.\n");

    close(s);
    return 0;
}
