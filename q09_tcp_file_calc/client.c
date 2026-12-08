/* Q9: TCP multi-service CLIENT - Hello, File transfer, Arithmetic and Trigonometry calculator.
 * Build : gcc client.c -o client          (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]            (default 127.0.0.1)
 * Exam tip: everyone keeps option 2; keep option 3 OR option 4 as per your batch. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define CLOSE closesocket
typedef SOCKET sock_t;
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#define CLOSE close
typedef int sock_t;
#endif

#define PORT 8082

char host[50] = "127.0.0.1";

sock_t connect_server()
{
    struct sockaddr_in a;
#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif
    sock_t s = socket(AF_INET, SOCK_STREAM, 0);
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &a.sin_addr);

    if (connect(s, (struct sockaddr *)&a, sizeof(a)) < 0) {
        printf("Connection failed\n");
        CLOSE(s);
        return -1;
    }
    return s;
}

void ask(char *req)
{
    char b[512];
    int n;
    sock_t s = connect_server();
    if (s < 0) return;

    send(s, req, (int)strlen(req), 0);
    while ((n = recv(s, b, 511, 0)) > 0) {
        b[n] = '\0';
        printf("%s", b);
    }
    printf("\n");
    CLOSE(s);
}

void get_file(char *name)
{
    char b[1024], req[300], out[300];
    char status;
    int n;
    sock_t s = connect_server();

    if (s < 0) return;

    sprintf(req, "GET %s", name);
    send(s, req, (int)strlen(req), 0);

    if (recv(s, &status, 1, 0) != 1 || status != 'O') {
        printf("File not found\n");
        CLOSE(s);
        return;
    }

    sprintf(out, "received_%s", name);
    FILE *f = fopen(out, "wb");
    if (!f) {
        printf("Cannot create file\n");
        CLOSE(s);
        return;
    }

    while ((n = recv(s, b, sizeof(b), 0)) > 0)
        fwrite(b, 1, n, f);

    fclose(f);
    CLOSE(s);
    printf("File saved: %s\n", out);
}

int main(int argc, char *argv[])
{
    char name[200], fn[20], op, req[128];
    double x, y;
    int ch;

    if (argc > 1)
        strcpy(host, argv[1]);

    while (1) {
        printf("\n1. Hello\n2. File Transfer\n3. Arithmetic\n4. Trigonometry\n0. Exit\nChoice: ");
        scanf("%d", &ch);

        if (ch == 0) break;

        switch (ch) {
        case 1:
            ask("HELLO");
            break;

        case 2:
            printf("Enter filename: ");
            scanf("%199s", name);
            get_file(name);
            break;

        case 3:
            printf("Enter expression (10 + 5): ");
            scanf("%lf %c %lf", &x, &op, &y);
            sprintf(req, "CALC %g %c %g", x, op, y);
            ask(req);
            break;

        case 4:
            printf("Enter function and value: ");
            scanf("%19s %lf", fn, &x);
            sprintf(req, "TRIG %s %g", fn, x);
            ask(req);
            break;

        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}