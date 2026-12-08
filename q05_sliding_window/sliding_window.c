/* Q5: Sliding Window Protocol simulation - Go-Back-N and Selective Repeat.
 * Sender and receiver are simulated peer-to-peer inside one program.
 * Build : gcc sliding_window.c -o sliding_window
 * Run   : ./sliding_window */
#include <stdio.h>
#define MAXF 100

static void go_back_n(int n, int w, int lost) {
    int base = 0, expected = 0, top, i, done = 0, round = 0;
    while (base < n) {
        top = (base + w < n) ? base + w : n;
        printf("\n-- Round %d : window [%d..%d] --\n", ++round, base, top - 1);
        for (i = base; i < top; i++) {
            printf("Sender   : sent frame %d\n", i);
            if (i == lost && !done) { done = 1; printf("Network  : frame %d LOST\n", i); }
            else if (i == expected) { printf("Receiver : frame %d accepted, ACK %d sent\n", i, i); expected++; }
            else printf("Receiver : frame %d out of order -> discarded (expecting %d)\n", i, expected);
        }
        if (expected < top) printf("Sender   : TIMEOUT -> go back to frame %d and resend the window\n", expected);
        base = expected;
    }
    printf("\nAll %d frames delivered (Go-Back-N).\n", n);
}

static void selective_repeat(int n, int w, int lost) {
    int ack[MAXF] = {0}, sent[MAXF] = {0}, base = 0, top, i, gap, done = 0, round = 0;
    while (base < n) {
        top = (base + w < n) ? base + w : n;
        printf("\n-- Round %d : window [%d..%d] --\n", ++round, base, top - 1);
        gap = 0;
        for (i = base; i < top; i++) {
            if (ack[i]) continue;
            if (sent[i]) printf("Sender   : TIMEOUT, resend only frame %d\n", i);
            else printf("Sender   : sent frame %d\n", i);
            sent[i] = 1;
            if (i == lost && !done) { done = 1; gap = 1; printf("Network  : frame %d LOST\n", i); }
            else {
                ack[i] = 1;
                printf("Receiver : frame %d received%s, ACK %d sent\n", i, gap ? " (buffered, out of order)" : "", i);
            }
        }
        while (base < n && ack[base]) base++;
        printf("Sender   : window slides, base = %d\n", base);
    }
    printf("\nAll %d frames delivered (Selective Repeat).\n", n);
}

int main(void) {
    int mode, n, w, lost;
    printf("1) Go-Back-N   2) Selective Repeat\nChoice: ");
    scanf("%d", &mode);
    printf("Total frames (max %d): ", MAXF);
    scanf("%d", &n);
    printf("Window size: ");
    scanf("%d", &w);
    printf("Frame number to lose once (-1 = none): ");
    scanf("%d", &lost);
    if (n < 1 || n > MAXF || w < 1) { printf("Invalid input.\n"); return 1; }
    if (mode == 1) go_back_n(n, w, lost);
    else selective_repeat(n, w, lost);
    return 0;
}
