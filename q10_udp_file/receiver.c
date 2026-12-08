/* Q10: UDP file RECEIVER - saves each incoming file as received_<name>. Press Ctrl+C to stop.
 * Build : gcc receiver.c -o receiver      (Windows/MinGW: add -lws2_32)
 * Run   : ./receiver   (start first, then run ./sender on the other machine) */
#include <stdint.h>
#include "net.h"
#define PORT 9090
#define BLK 1024

int main(void) {
    char pkt[8 + BLK], name[256] = "", ack[4];
    struct sockaddr_in from;
    socklen_t fl;
    uint32_t t;
    FILE *f = NULL;
    int s = udp_bind(PORT), n, seq, len, expect = 0;
    long total = 0;

    printf("Receiver ready on UDP port %d ...\n", PORT);
    for (;;) {
        fl = sizeof from;
        n = recvfrom(s, pkt, sizeof pkt, 0, (struct sockaddr *)&from, &fl);
        if (n < 8) continue;
        memcpy(&t, pkt, 4);     seq = (int)ntohl(t);
        memcpy(&t, pkt + 4, 4); len = (int)ntohl(t);
        if (len < 0 || len > n - 8) continue;

        t = htonl((uint32_t)seq);                /* ACK every packet, even duplicates */
        memcpy(ack, &t, 4);
        sendto(s, ack, 4, 0, (struct sockaddr *)&from, fl);
        if (seq != expect) continue;             /* duplicate packet: already stored */

        if (seq == 0) {                          /* file name packet */
            memcpy(name, "received_", 9);
            memcpy(name + 9, pkt + 8, (size_t)len);
            name[9 + len] = '\0';
            if (!(f = fopen(name, "wb"))) { perror("fopen"); return 1; }
            printf("Receiving '%s' ...\n", name);
        } else if (len == 0) {                   /* end of file */
            fclose(f);
            printf("Done: %ld bytes saved.\n", total);
            f = NULL; total = 0; expect = 0;
            continue;
        } else {
            fwrite(pkt + 8, 1, (size_t)len, f);
            total += len;
        }
        expect++;
    }
}
