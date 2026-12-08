/* Q3: Error detection & correction for 7/8-bit ASCII using Hamming code (even parity).
 * Build : gcc hamming.c -o hamming
 * Run   : ./hamming */
#include <stdio.h>

int main() {
    int b[8], p1, p2, p4;
    int s1, s2, s4, error;

    printf("Enter 4 data bits: ");
    scanf("%d%d%d%d", &b[3], &b[5],
          &b[6], &b[7]);

    // Even parity
    b[1] = b[3] ^ b[5] ^ b[7];
    b[2] = b[3] ^ b[6] ^ b[7];
    b[4] = b[5] ^ b[6] ^ b[7];

    printf("\nGenerated Hamming Code: ");
    for(int i = 1; i <= 7; i++)
        printf("%d", b[i]);

    printf("\nEnter error position (0 for no error): ");
    scanf("%d", &error);

    if(error >= 1 && error <= 7)
        b[error] = b[error] ^ 1;

    printf("Received Code: ");
    for(int i = 1; i <= 7; i++)
        printf("%d", b[i]);

    // Calculate syndrome
    s1 = b[1] ^ b[3] ^ b[5] ^ b[7];
    s2 = b[2] ^ b[3] ^ b[6] ^ b[7];
    s4 = b[4] ^ b[5] ^ b[6] ^ b[7];

    int position = s1 + (s2 * 2) + (s4 * 4);

    if(position == 0) {
        printf("\nNo error detected.");
    } else {
        printf("\nError detected at position: %d", position);

        b[position] = b[position] ^ 1;

        printf("\nCorrected Code: ");
        for(int i = 1; i <= 7; i++)
            printf("%d", b[i]);
    }

    return 0;
}
