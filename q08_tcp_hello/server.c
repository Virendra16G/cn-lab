/* Q8(a): TCP "Say Hello to Each Other" - SERVER. Type 'bye' to end the chat.
 * Build : gcc server.c -o server        (Windows/MinGW: add -lws2_32)
 * Run   : ./server   (start first) */
#include "net.h"
#define PORT 8081

int main(void) {
    char buf[256];
    int s = tcp_listen(PORT), c, n;

    printf("Server listening on port %d ...\n", PORT);
    c = (int)accept(s, NULL, NULL);
    send(c, "Hello Client!", 13, 0);
    for (;;) {
        n = recv(c, buf, sizeof buf - 1, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        printf("Client: %s\n", buf);
        if (!strcmp(buf, "bye")) break;
        printf("Server: ");
        if (!fgets(buf, sizeof buf, stdin)) break;
        buf[strcspn(buf, "\r\n")] = '\0';
        if (!buf[0]) strcpy(buf, "...");
        send(c, buf, (int)strlen(buf), 0);
        if (!strcmp(buf, "bye")) break;
    }
    CLOSE(c);
    CLOSE(s);
    return 0;
}
