#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET socket_t;
#define CLOSE closesocket
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int socket_t;
#define CLOSE close
#endif

int main(int argc, char *argv[])
{
    socket_t s;
    struct sockaddr_in addr;
    char msg[100];

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif

    s = socket(AF_INET, SOCK_STREAM, 0);

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    inet_pton(AF_INET, argc > 1 ? argv[1] : "127.0.0.1",
              &addr.sin_addr);

    if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("Connection failed\n");
        CLOSE(s);
        return 1;
    }

    send(s, "Hello from Client", 17, 0);

    int n = recv(s, msg, sizeof(msg)-1, 0);
    if (n > 0) {
        msg[n] = '\0';
        printf("Server: %s\n", msg);
    }

    CLOSE(s);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}