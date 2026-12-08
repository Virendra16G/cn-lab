/* Q9: TCP multi-service SERVER - (b) File transfer, (c) Arithmetic calculator, (d) Trigonometry calculator.
 * Build : gcc server.c -o server -lm      (Windows/MinGW: gcc server.c -o server -lws2_32)
 * Run   : ./server   (files are served from the current folder) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifdef _WIN32
#include <winsock2.h>
#define CLOSE closesocket
typedef SOCKET sock_t;
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define CLOSE close
typedef int sock_t;
#endif

#define PORT 8082
#define PI 3.14159265

void reply(sock_t c, char *msg)
{
    send(c, msg, (int)strlen(msg), 0);
}

void send_file(sock_t c, char *name)
{
    char b[1024];
    FILE *f = strstr(name, "..") ? NULL : fopen(name, "rb");

    if (!f) {
        send(c, "E", 1, 0);
        return;
    }

    send(c, "O", 1, 0);

    int n;
    while ((n = (int)fread(b, 1, sizeof(b), f)) > 0)
        send(c, b, n, 0);

    fclose(f);
}

void calculate(sock_t c, double x, char op, double y)
{
    char b[100];
    double r;

    switch (op) {
    case '+': r = x + y; break;
    case '-': r = x - y; break;
    case '*': r = x * y; break;
    case '/':
        if (y == 0) {
            reply(c, "Divide by zero");
            return;
        }
        r = x / y;
        break;
    default:
        reply(c, "Invalid operator");
        return;
    }

    sprintf(b, "Result = %g", r);
    reply(c, b);
}

void trigonometry(sock_t c, char *fn, double x)
{
    char b[100];
    double r, a = x * PI / 180;

    if (!strcmp(fn, "sin")) r = sin(a);
    else if (!strcmp(fn, "cos")) r = cos(a);
    else if (!strcmp(fn, "tan")) r = tan(a);
    else if (!strcmp(fn, "asin") && x >= -1 && x <= 1)
        r = asin(x) * 180 / PI;
    else if (!strcmp(fn, "acos") && x >= -1 && x <= 1)
        r = acos(x) * 180 / PI;
    else if (!strcmp(fn, "atan"))
        r = atan(x) * 180 / PI;
    else {
        reply(c, "Invalid function or value");
        return;
    }

    sprintf(b, "Result = %g", r);
    reply(c, b);
}

int main()
{
    sock_t s, c;
    struct sockaddr_in a;
    char req[512], cmd[20], name[200], fn[20], op;
    double x, y;
    int n, opt = 1;

#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2,2), &w);
#endif

    s = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
               (const char *)&opt, sizeof(opt));

    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_ANY);
    a.sin_port = htons(PORT);

    bind(s, (struct sockaddr *)&a, sizeof(a));
    listen(s, 5);

    printf("Server running on port %d\n", PORT);

    while (1) {
        c = accept(s, NULL, NULL);
        if (c < 0) continue;

        n = recv(c, req, sizeof(req)-1, 0);

        if (n > 0) {
            req[n] = '\0';
            sscanf(req, "%19s", cmd);

            if (!strcmp(cmd, "HELLO"))
                reply(c, "Hello Client!");

            else if (!strcmp(cmd, "GET") &&
                     sscanf(req, "%*s %199s", name) == 1)
                send_file(c, name);

            else if (!strcmp(cmd, "CALC") &&
                     sscanf(req, "%*s %lf %c %lf", &x, &op, &y) == 3)
                calculate(c, x, op, y);

            else if (!strcmp(cmd, "TRIG") &&
                     sscanf(req, "%*s %19s %lf", fn, &x) == 2)
                trigonometry(c, fn, x);

            else
                reply(c, "Invalid request");
        }

        CLOSE(c);
    }

    CLOSE(s);
    return 0;
}