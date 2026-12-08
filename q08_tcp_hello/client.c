/* Q8(a): TCP "Say Hello to Each Other" - CLIENT. Type 'bye' to end the chat.
 * Build : gcc client.c -o client        (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]          (default 127.0.0.1) */
#include "net.h"
#define PORT 8081

int main(int argc, char *argv[]) {
    const char *ip = argc > 1 ? argv[1] : "127.0.0.1";
    char buf[256];
    int s = tcp_connect(ip, PORT), n;

    if (s < 0) return 1;
    for (;;) {
        n = recv(s, buf, sizeof buf - 1, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        printf("Server: %s\n", buf);
        if (!strcmp(buf, "bye")) break;
        printf("Client: ");
        if (!fgets(buf, sizeof buf, stdin)) break;
        buf[strcspn(buf, "\r\n")] = '\0';
        if (!buf[0]) strcpy(buf, "...");
        send(s, buf, (int)strlen(buf), 0);
        if (!strcmp(buf, "bye")) break;
    }
    CLOSE(s);
    return 0;
}
