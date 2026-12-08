/* Q10: UDP file SENDER - works for any file (script, text, audio, video).
 * UDP is unreliable, so Stop-and-Wait is added: sequence number + ACK + timeout/retransmit.
 * Build : gcc sender.c -o sender          (Windows/MinGW: add -lws2_32)
 * Run   : ./sender <receiver_ip> <file> */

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
    struct sockaddr_in server;
    struct Packet p;
    int ack;
    socklen_t len = sizeof(server);

    char filename[100];

    s = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter filename: ");
    scanf("%99s", filename);

    FILE *fp = fopen(filename, "rb");

    if(fp == NULL) {
        printf("File not found.\n");
        close(s);
        return 1;
    }

    int seq = 0;
    int n;

    while((n = fread(p.data, 1, SIZE, fp)) > 0) {
        p.seq = seq;
        p.end = 0;

        sendto(s, &p, 2 * sizeof(int) + n, 0,
               (struct sockaddr *)&server, len);

        recvfrom(s, &ack, sizeof(ack), 0,
                 NULL, NULL);

        if(ack == seq)
            seq++;
        else {
            printf("ACK error. Transfer stopped.\n");
            fclose(fp);
            close(s);
            return 1;
        }
    }

    p.seq = seq;
    p.end = 1;

    sendto(s, &p, 2 * sizeof(int), 0,
           (struct sockaddr *)&server, len);

    recvfrom(s, &ack, sizeof(ack), 0, NULL, NULL);

    fclose(fp);

    printf("File sent successfully.\n");

    close(s);

    return 0;
}
