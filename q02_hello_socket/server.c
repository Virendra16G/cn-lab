/* Q2: TCP Server - sends a Hello message to the client.
 * Build : gcc server.c -o server        (Windows/MinGW: add -lws2_32)
 * Run   : ./server   (then start ./client in another terminal) */
#include "net.h"
#define PORT 8080

int main(void) {
    char buf[256];
    int s = tcp_listen(PORT), c, n;

    printf("Server waiting on port %d ...\n", PORT);
    c = (int)accept(s, NULL, NULL);
    n = recv(c, buf, sizeof buf - 1, 0);
    if (n > 0) { buf[n] = '\0'; printf("Received : %s\n", buf); }
    send(c, "Hello from Server", 17, 0);
    printf("Hello message sent.\n");
    CLOSE(c);
    CLOSE(s);
    return 0;
}
