/* Q2: TCP Client - sends Hello to the server and prints the reply.
 * Build : gcc client.c -o client        (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]          (default 127.0.0.1) */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr *)&server,
            sizeof(server));

    send(sock, "Hello Server", 12, 0);

    recv(sock, buffer, sizeof(buffer) - 1, 0);

    printf("Server says: %s\n", buffer);

    close(sock);

    return 0;
}
