/* Q8(a): TCP "Say Hello to Each Other" - CLIENT. Type 'bye' to end the chat.
 * Build : gcc client.c -o client        (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]          (default 127.0.0.1) */
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define CLOSE closesocket
typedef SOCKET socket_t;
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#define CLOSE close
typedef int socket_t;
#endif

#define PORT 8081

int main(int argc, char *argv[])
{
    socket_t s;
    struct sockaddr_in addr;
    char buf[256];
    int n;

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif

    s = socket(AF_INET, SOCK_STREAM, 0);
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argc > 1 ? argv[1] : "127.0.0.1",
              &addr.sin_addr);

    if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("Connection failed\n");
        CLOSE(s);
        return 1;
    }

    while ((n = recv(s, buf, 255, 0)) > 0) {
        buf[n] = '\0';
        printf("Server: %s\n", buf);
        if (!strcmp(buf, "bye")) break;

        printf("Client: ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        send(s, buf, (int)strlen(buf), 0);

        if (!strcmp(buf, "bye")) break;
    }

    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}