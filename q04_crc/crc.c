/* Q4: CRC (Cyclic Redundancy Check) for ASCII text using modulo-2 division.
 * Build : gcc crc.c -o crc
 * Run   : ./crc */
#include <stdio.h>
#include <string.h>
#define MAXB 1024

/* Modulo-2 (XOR) long division in place; remainder ends up in the last (len(g)-1) bits. */
static void divide(char *b, int total, const char *g) {
    int gl = (int)strlen(g), i, j;
    for (i = 0; i <= total - gl; i++)
        if (b[i] == '1')
            for (j = 0; j < gl; j++) b[i + j] = (b[i + j] == g[j]) ? '0' : '1';
}

int main(void) {
    const char *std[] = { "10001000000100001", "100000111" };   /* CRC-16-CCITT, CRC-8 */
    char text[100], data[MAXB], g[64], tx[MAXB], tmp[MAXB];
    int i, j, opt, L, gl, tl, pos, bad = 0;

    printf("Enter text: ");
    if (!fgets(text, sizeof text, stdin)) return 1;
    text[strcspn(text, "\r\n")] = '\0';
    for (L = 0, i = 0; text[i]; i++)
        for (j = 7; j >= 0; j--) data[L++] = (((unsigned char)text[i] >> j) & 1) + '0';
    data[L] = '\0';

    printf("1) CRC-16-CCITT   2) CRC-8   3) Custom generator\nChoice: ");
    scanf("%d", &opt);
    if (opt == 3) { printf("Generator bits (e.g. 1101): "); scanf("%63s", g); }
    else strcpy(g, std[opt == 2]);
    gl = (int)strlen(g);
    tl = L + gl - 1;

    /* ---- Sender: append (gl-1) zeros, divide, remainder = CRC ---- */
    strcpy(tmp, data);
    memset(tmp + L, '0', gl - 1);
    tmp[tl] = '\0';
    divide(tmp, tl, g);
    memcpy(tx, data, L);
    memcpy(tx + L, tmp + L, gl - 1);
    tx[tl] = '\0';
    printf("\nData bits   : %s\nGenerator   : %s\nCRC         : %s\nTransmitted : %s\n", data, g, tmp + L, tx);

    /* ---- Channel: optionally corrupt one bit ---- */
    printf("\nBit position to corrupt (1-%d, 0 = none): ", tl);
    scanf("%d", &pos);
    if (pos >= 1 && pos <= tl) tx[pos - 1] = (tx[pos - 1] == '0') ? '1' : '0';
    printf("Received    : %s\n", tx);

    /* ---- Receiver: divide whole frame, remainder must be all zeros ---- */
    strcpy(tmp, tx);
    divide(tmp, tl, g);
    for (i = L; i < tl; i++) if (tmp[i] == '1') bad = 1;
    printf("Remainder   : %s\n", tmp + L);
    printf(bad ? "Result: ERROR detected - frame rejected.\n" : "Result: No error - frame accepted.\n");
    return 0;
}
