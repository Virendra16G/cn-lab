/* Q9: TCP multi-service SERVER - (b) File transfer, (c) Arithmetic calculator, (d) Trigonometry calculator.
 * Build : gcc server.c -o server -lm      (Windows/MinGW: gcc server.c -o server -lws2_32)
 * Run   : ./server   (files are served from the current folder) */
#include <math.h>
#include "net.h"
#define PORT 8082
#define PI 3.14159265358979323846

static void reply(int c, const char *s) { send(c, s, (int)strlen(s), 0); }

static void send_file(int c, const char *name) {
    char buf[1024];
    size_t r;
    FILE *f = strstr(name, "..") ? NULL : fopen(name, "rb");
    if (!f) { reply(c, "E"); return; }          /* status byte: E = error */
    reply(c, "O");                              /* status byte: O = ok    */
    while ((r = fread(buf, 1, sizeof buf, f)) > 0) send(c, buf, (int)r, 0);
    fclose(f);
}

static void arithmetic(int c, double x, char op, double y) {
    char out[96];
    double r = 0;
    switch (op) {
        case '+': r = x + y; break;
        case '-': r = x - y; break;
        case '*': r = x * y; break;
        case '/': if (y == 0) { reply(c, "Error: divide by zero"); return; } r = x / y; break;
        case '%': if ((long)y == 0) { reply(c, "Error: modulo by zero"); return; } r = (double)((long)x % (long)y); break;
        default:  reply(c, "Error: unknown operator"); return;
    }
    sprintf(out, "%g %c %g = %g", x, op, y, r);
    reply(c, out);
}

static void trig(int c, const char *fn, double x) {
    char out[96];
    double r, rad = x * PI / 180.0;             /* input angle is in degrees */
    if      (!strcmp(fn, "sin"))  r = sin(rad);
    else if (!strcmp(fn, "cos"))  r = cos(rad);
    else if (!strcmp(fn, "tan"))  r = tan(rad);
    else if (!strcmp(fn, "asin")) r = asin(x) * 180.0 / PI;   /* result in degrees */
    else if (!strcmp(fn, "acos")) r = acos(x) * 180.0 / PI;
    else if (!strcmp(fn, "atan")) r = atan(x) * 180.0 / PI;
    else { reply(c, "Error: unknown function"); return; }
    sprintf(out, "%s(%g) = %g", fn, x, r);
    reply(c, out);
}

int main(void) {
    char req[512], cmd[16], name[256], fn[16], op;
    double x, y;
    int s = tcp_listen(PORT), c, n;

    printf("Server listening on port %d ...\n", PORT);
    for (;;) {
        c = (int)accept(s, NULL, NULL);
        if (c < 0) continue;
        n = recv(c, req, sizeof req - 1, 0);
        if (n > 0) {
            req[n] = '\0';
            printf("Request: %s\n", req);
            sscanf(req, "%15s", cmd);
            if (!strcmp(cmd, "HELLO")) reply(c, "Hello Client!");
            else if (!strcmp(cmd, "GET")  && sscanf(req, "%*s %255s", name) == 1) send_file(c, name);
            else if (!strcmp(cmd, "CALC") && sscanf(req, "%*s %lf %c %lf", &x, &op, &y) == 3) arithmetic(c, x, op, y);
            else if (!strcmp(cmd, "TRIG") && sscanf(req, "%*s %15s %lf", fn, &x) == 2) trig(c, fn, x);
            else reply(c, "Error: bad request");
        }
        CLOSE(c);
    }
}
