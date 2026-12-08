/* Q10: UDP file SENDER - works for any file (script, text, audio, video).
 * UDP is unreliable, so Stop-and-Wait is added: sequence number + ACK + timeout/retransmit.
 * Build : gcc sender.c -o sender          (Windows/MinGW: add -lws2_32)
 * Run   : ./sender <receiver_ip> <file> */
#include <stdint.h>
#include "net.h"
#define PORT 9090
#define BLK 1024
#define RETRY 20

static void put32(char *p, int v) { uint32_t t = htonl((uint32_t)v); memcpy(p, &t, 4); }

/* Send one packet and wait for its ACK; returns 1 on success. */
static int send_reliable(int s, struct sockaddr_in *to, const char *pkt, int len, int seq) {
    char ack[8];
    uint32_t a;
    int tries, n;
    for (tries = 0; tries < RETRY; tries++) {
        sendto(s, pkt, len, 0, (struct sockaddr *)to, sizeof *to);
        n = recvfrom(s, ack, sizeof ack, 0, NULL, NULL);
        if (n >= 4) { memcpy(&a, ack, 4); if ((int)ntohl(a) == seq) return 1; }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    char pkt[8 + BLK];
    struct sockaddr_in to;
    const char *base, *b2;
    FILE *f;
    int s, seq = 0, len;
    long total = 0;

    if (argc < 3) { printf("Usage: %s <receiver_ip> <file>\n", argv[0]); return 1; }
    if (!(f = fopen(argv[2], "rb"))) { perror("fopen"); return 1; }
    s = udp_socket();
    set_timeout(s, 500);
    fill_addr(&to, argv[1], PORT);

    base = strrchr(argv[2], '/');
    b2 = strrchr(argv[2], '\\');
    if (b2 && (!base || b2 > base)) base = b2;
    base = base ? base + 1 : argv[2];
    len = (int)strlen(base);
    if (len > 200) len = 200;
    memcpy(pkt + 8, base, (size_t)len);          /* packet 0 carries the file name */

    for (;;) {                                   /* packet = [seq:4][len:4][data] */
        put32(pkt, seq);
        put32(pkt + 4, len);
        if (!send_reliable(s, &to, pkt, 8 + len, seq)) { printf("No ACK - receiver not reachable.\n"); return 1; }
        if (seq > 0 && len == 0) break;          /* empty packet = end of file, acknowledged */
        seq++;
        len = (int)fread(pkt + 8, 1, BLK, f);
        total += len;
    }
    printf("Sent %ld bytes of '%s'.\n", total, base);
    fclose(f);
    CLOSE(s);
    return 0;
}
