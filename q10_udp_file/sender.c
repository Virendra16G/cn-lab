/* Q10: UDP file SENDER - works for any file (script, text, audio, video).
 * UDP is unreliable, so Stop-and-Wait is added: sequence number + ACK + timeout/retransmit.
 * Build : gcc sender.c -o sender          (Windows/MinGW: add -lws2_32)
 * Run   : ./sender <receiver_ip> <file> */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#ifdef _WIN32
#include <winsock2.h>
#define CLOSE closesocket
typedef SOCKET sock_t;
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#define CLOSE close
typedef int sock_t;
#endif

#define PORT 9090
#define SIZE 1024

int main(int argc, char *argv[])
{
    sock_t s;
    struct sockaddr_in addr;
    char pkt[SIZE + 8], ack[4];
    uint32_t seq, len, a;
    FILE *f;
    int n, tries;

    if (argc < 3) {
        printf("Usage: sender <receiver_ip> <file>\n");
        return 1;
    }

    f = fopen(argv[2], "rb");
    if (!f) {
        printf("File not found\n");
        return 1;
    }

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
    DWORD timeout = 500;
    s = socket(AF_INET, SOCK_DGRAM, 0);
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char *)&timeout, sizeof(timeout));
#else
    struct timeval timeout = {0, 500000};
    s = socket(AF_INET, SOCK_DGRAM, 0);
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));
#endif

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &addr.sin_addr);

    const char *name = strrchr(argv[2], '/');
    const char *b = strrchr(argv[2], '\\');
    if (b && (!name || b > name)) name = b;
    name = name ? name + 1 : argv[2];

    int namelen = (int)strlen(name);
    if (namelen > 200) namelen = 200;

    seq = 0;
    len = namelen;
    memcpy(pkt + 8, name, len);

    while (1) {
        uint32_t t = htonl(seq);
        memcpy(pkt, &t, 4);
        t = htonl(len);
        memcpy(pkt + 4, &t, 4);

        for (tries = 0; tries < 20; tries++) {
            sendto(s, pkt, 8 + len, 0,
                   (struct sockaddr *)&addr, sizeof(addr));

            n = recvfrom(s, ack, 4, 0, NULL, NULL);
            if (n == 4) {
                memcpy(&a, ack, 4);
                if (ntohl(a) == seq) break;
            }
        }

        if (tries == 20) {
            printf("Receiver not responding\n");
            break;
        }

        if (seq > 0 && len == 0) break;

        seq++;
        len = (uint32_t)fread(pkt + 8, 1, SIZE, f);
    }

    printf("File transfer completed.\n");
    fclose(f);
    CLOSE(s);

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}