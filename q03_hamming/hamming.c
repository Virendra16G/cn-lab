/* Q3: Error detection & correction for 7/8-bit ASCII using Hamming code (even parity).
 * Build : gcc hamming.c -o hamming
 * Run   : ./hamming */
#include <stdio.h>
#define MAXN 20

static int is_pow2(int x) { return x && !(x & (x - 1)); }

/* Encode 'd' data bits of ch into code[1..n]; parity bits sit at positions 1,2,4,8. Returns n. */
static int encode(int ch, int d, int *code) {
    int r = 0, k, n, i, p, x;
    while ((1 << r) < d + r + 1) r++;
    n = d + r;
    k = d - 1;
    for (i = 1; i <= n; i++) code[i] = is_pow2(i) ? 0 : (ch >> k--) & 1;
    for (p = 1; p <= n; p <<= 1) {
        for (x = 0, i = 1; i <= n; i++) if (i & p) x ^= code[i];
        code[p] = x;
    }
    return n;
}

/* Syndrome: 0 = no error, otherwise the position of the single-bit error. */
static int syndrome(const int *code, int n) {
    int p, i, x, s = 0;
    for (p = 1; p <= n; p <<= 1) {
        for (x = 0, i = 1; i <= n; i++) if (i & p) x ^= code[i];
        if (x) s += p;
    }
    return s;
}

static int decode(const int *code, int n) {
    int i, v = 0;
    for (i = 1; i <= n; i++) if (!is_pow2(i)) v = (v << 1) | code[i];
    return v;
}

static void show(const char *label, const int *c, int n) {
    int i;
    printf("%s", label);
    for (i = 1; i <= n; i++) printf("%d", c[i]);
    printf("\n");
}

int main(void) {
    int code[MAXN], ch, bits, n, pos, s;
    char c;

    printf("Enter an ASCII character: ");
    scanf(" %c", &c);
    printf("Use 7-bit or 8-bit ASCII (7/8)? ");
    scanf("%d", &bits);
    if (bits != 7 && bits != 8) bits = 7;
    ch = (unsigned char)c & ((1 << bits) - 1);

    n = encode(ch, bits, code);
    printf("Data bits    : ");
    for (s = bits - 1; s >= 0; s--) printf("%d", (ch >> s) & 1);
    printf("\n");
    show("Hamming code : ", code, n);
    printf("(parity bits are at positions 1, 2, 4, 8)\n");

    printf("Bit position to corrupt (1-%d, 0 = no error): ", n);
    scanf("%d", &pos);
    if (pos >= 1 && pos <= n) code[pos] ^= 1;
    show("Received     : ", code, n);

    s = syndrome(code, n);
    if (s == 0) printf("No error detected.\n");
    else if (s <= n) {
        printf("Error detected at position %d -> corrected.\n", s);
        code[s] ^= 1;
        show("Corrected    : ", code, n);
    } else printf("Uncorrectable error.\n");
    printf("Decoded character: %c\n", decode(code, n));
    return 0;
}
