/* Q10: UDP file RECEIVER - saves each incoming file as received_<name>. Press Ctrl+C to stop.
 * Build : gcc receiver.c -o receiver      (Windows/MinGW: add -lws2_32)
 * Run   : ./receiver   (start first, then run ./sender on the other machine) */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#ifdef _WIN32
#include <winsock2.h>
#define CLOSE closesocket
typedef SOCKET sock_t;
typedef int socklen_t;
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define CLOSE close
#endif

#define PORT 9090
#define SIZE 1024

int main()
{
    sock_t s;
    struct sockaddr_in addr, from;
    socklen_t fl;
    char pkt[SIZE + 8], name[220], ack[4];
    uint32_t seq, len, t;
    int n, expected = 0;
    FILE *f = NULL;
    long total = 0;

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif

    s = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("Bind failed\n");
        CLOSE(s);
        return 1;
    }

    printf("Receiver waiting on port %d...\n", PORT);

    while (1) {
        fl = sizeof(from);
        n = recvfrom(s, pkt, sizeof(pkt), 0,
                     (struct sockaddr *)&from, &fl);

        if (n < 8) continue;

        memcpy(&t, pkt, 4);
        seq = ntohl(t);
        memcpy(&t, pkt + 4, 4);
        len = ntohl(t);

        if (len > SIZE || len != (uint32_t)(n - 8))
            continue;

        t = htonl(seq);
        memcpy(ack, &t, 4);
        sendto(s, ack, 4, 0,
               (struct sockaddr *)&from, fl);

        if (seq != (uint32_t)expected)
            continue;

        if (seq == 0) {
            if (len == 0 || len > 200) continue;

            memcpy(name, "received_", 9);
            memcpy(name + 9, pkt + 8, len);
            name[9 + len] = '\0';

            f = fopen(name, "wb");
            if (!f) {
                printf("Cannot create file\n");
                continue;
            }

            printf("Receiving: %s\n", name);
        }
        else if (len == 0) {
            if (f) fclose(f);
            f = NULL;
            printf("Transfer complete: %ld bytes\n", total);
            total = 0;
            expected = 0;
            continue;
        }
        else if (f) {
            fwrite(pkt + 8, 1, len, f);
            total += len;
        }

        expected++;
    }

    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}