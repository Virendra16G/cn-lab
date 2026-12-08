/* Q8(a): TCP "Say Hello to Each Other" - SERVER. Type 'bye' to end the chat.
 * Build : gcc server.c -o server        (Windows/MinGW: add -lws2_32)
 * Run   : ./server   (start first) */
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#define CLOSE closesocket
typedef SOCKET socket_t;
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define CLOSE close
typedef int socket_t;
#endif

#define PORT 8081

int main()
{
    socket_t s, c;
    struct sockaddr_in addr;
    char buf[256];
    int n, opt = 1;

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif

    s = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
               (const char *)&opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 5);

    printf("Waiting for client...\n");
    c = accept(s, NULL, NULL);

    send(c, "Hello Client!", 13, 0);

    while ((n = recv(c, buf, 255, 0)) > 0) {
        buf[n] = '\0';
        printf("Client: %s\n", buf);
        if (!strcmp(buf, "bye")) break;

        printf("Server: ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        send(c, buf, (int)strlen(buf), 0);

        if (!strcmp(buf, "bye")) break;
    }

    CLOSE(c);
    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}