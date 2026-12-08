/* Q9: TCP multi-service CLIENT - Hello, File transfer, Arithmetic and Trigonometry calculator.
 * Build : gcc client.c -o client          (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]            (default 127.0.0.1)
 * Exam tip: everyone keeps option 2; keep option 3 OR option 4 as per your batch. */
#include "net.h"
#define PORT 8082

static const char *host = "127.0.0.1";

/* Send a text request and print the server's text reply. */
static void ask(const char *req) {
    char buf[512];
    int s = tcp_connect(host, PORT), n;
    if (s < 0) return;
    send(s, req, (int)strlen(req), 0);
    while ((n = recv(s, buf, sizeof buf - 1, 0)) > 0) { buf[n] = '\0'; printf("%s", buf); }
    printf("\n");
    CLOSE(s);
}

/* Download a file; it is saved as received_<name>. */
static void get_file(const char *name) {
    char buf[1024], req[300], out[300], st;
    const char *base = strrchr(name, '/'), *b2 = strrchr(name, '\\');
    int s = tcp_connect(host, PORT), n;
    long total = 0;
    FILE *f;
    if (s < 0) return;
    if (b2 && (!base || b2 > base)) base = b2;
    base = base ? base + 1 : name;
    sprintf(req, "GET %s", name);
    send(s, req, (int)strlen(req), 0);
    if (recv(s, &st, 1, 0) != 1 || st != 'O') { printf("Server: file not found.\n"); CLOSE(s); return; }
    sprintf(out, "received_%s", base);
    f = fopen(out, "wb");
    if (!f) { perror("fopen"); CLOSE(s); return; }
    while ((n = recv(s, buf, sizeof buf, 0)) > 0) { fwrite(buf, 1, (size_t)n, f); total += n; }
    fclose(f);
    CLOSE(s);
    printf("Saved %ld bytes to %s\n", total, out);
}

int main(int argc, char *argv[]) {
    char name[200], fn[16], op, req[128];
    double x, y;
    int ch;

    if (argc > 1) host = argv[1];
    for (;;) {
        printf("\n1. Hello   2. File transfer   3. Arithmetic   4. Trigonometry   0. Exit\nChoice: ");
        if (scanf("%d", &ch) != 1 || ch == 0) break;
        switch (ch) {
            case 1: ask("HELLO"); break;
            case 2:
                printf("File name on server: ");
                scanf("%199s", name);
                get_file(name);
                break;
            case 3:
                printf("Expression, e.g. 12 * 4  (+ - * / %%): ");
                if (scanf("%lf %c %lf", &x, &op, &y) == 3) { sprintf(req, "CALC %g %c %g", x, op, y); ask(req); }
                break;
            case 4:
                printf("Function (sin cos tan asin acos atan) and value (degrees): ");
                if (scanf("%15s %lf", fn, &x) == 2) { sprintf(req, "TRIG %s %g", fn, x); ask(req); }
                break;
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
