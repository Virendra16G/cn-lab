/* Q2: TCP Client - sends Hello to the server and prints the reply.
 * Build : gcc client.c -o client        (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]          (default 127.0.0.1) */
#include "net.h"
#define PORT 8080

int main(int argc, char *argv[]) {
    const char *ip = argc > 1 ? argv[1] : "127.0.0.1";
    char buf[256];
    int s = tcp_connect(ip, PORT), n;

    if (s < 0) return 1;
    send(s, "Hello from Client", 17, 0);
    n = recv(s, buf, sizeof buf - 1, 0);
    if (n > 0) { buf[n] = '\0'; printf("Server says: %s\n", buf); }
    CLOSE(s);
    return 0;
}
