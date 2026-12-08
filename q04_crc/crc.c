/* Q4: CRC (Cyclic Redundancy Check) for ASCII text using modulo-2 division.
 * Build : gcc crc.c -o crc
 * Run   : ./crc */

#include <stdio.h>
#include <string.h>

int main() {
    char data[100], gen[30], temp[130];
    int n, m;

    printf("Enter data bits: ");
    scanf("%99s", data);

    printf("Enter generator bits: ");
    scanf("%29s", gen);

    n = strlen(data);
    m = strlen(gen);

    strcpy(temp, data);

    // Append zeros
    for(int i = 0; i < m - 1; i++)
        temp[n + i] = '0';

    temp[n + m - 1] = '\0';

    // CRC division
    for(int i = 0; i < n; i++) {
        if(temp[i] == '1') {
            for(int j = 0; j < m; j++) {
                temp[i + j] =
                    (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    printf("CRC Remainder: ");
    for(int i = n; i < n + m - 1; i++)
        printf("%c", temp[i]);

    printf("\nTransmitted Code: %s", data);

    for(int i = n; i < n + m - 1; i++)
        printf("%c", temp[i]);

    printf("\n");

    return 0;
}
