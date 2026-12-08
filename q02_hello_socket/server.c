#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
typedef SOCKET socket_t;
#define CLOSE closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
typedef int socket_t;
#define CLOSE close
#endif

int main()
{
    socket_t s, c;
    struct sockaddr_in addr;
    char msg[100];
    int opt = 1;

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
    addr.sin_port = htons(8080);

    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 5);

    printf("Waiting for client...\n");

    c = accept(s, NULL, NULL);

    int n = recv(c, msg, sizeof(msg)-1, 0);
    if (n > 0) {
        msg[n] = '\0';
        printf("Client: %s\n", msg);
        send(c, "Hello from Server", 17, 0);
    }

    CLOSE(c);
    CLOSE(s);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}