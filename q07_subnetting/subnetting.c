/* Q7: Subnetting - find subnet mask, hosts per subnet and the range of every subnet.
 * Build : gcc subnetting.c -o subnetting
 * Run   : ./subnetting */

#include <stdio.h>
#include <stdint.h>

int main() {
    unsigned int a, b, c, d;
    int prefix;

    printf("Enter IP address: ");
    scanf("%u.%u.%u.%u", &a, &b, &c, &d);

    printf("Enter prefix length (0-32): ");
    scanf("%d", &prefix);

    if(a > 255 || b > 255 || c > 255 ||
       d > 255 || prefix < 0 || prefix > 32) {
        printf("Invalid input");
        return 0;
    }

    uint32_t ip = (a << 24) | (b << 16) |
                  (c << 8) | d;

    uint32_t mask = (prefix == 0) ? 0 :
                    (0xFFFFFFFFu << (32 - prefix));

    uint32_t network = ip & mask;
    uint32_t broadcast = network | ~mask;

    printf("\nSubnet Mask: %u.%u.%u.%u",
        (mask >> 24) & 255,
        (mask >> 16) & 255,
        (mask >> 8) & 255,
        mask & 255);

    printf("\nNetwork ID: %u.%u.%u.%u",
        (network >> 24) & 255,
        (network >> 16) & 255,
        (network >> 8) & 255,
        network & 255);

    printf("\nBroadcast: %u.%u.%u.%u",
        (broadcast >> 24) & 255,
        (broadcast >> 16) & 255,
        (broadcast >> 8) & 255,
        broadcast & 255);

    if(prefix <= 30) {
        uint32_t first = network + 1;
        uint32_t last = broadcast - 1;

        printf("\nFirst Host: %u.%u.%u.%u",
            (first >> 24) & 255,
            (first >> 16) & 255,
            (first >> 8) & 255,
            first & 255);

        printf("\nLast Host: %u.%u.%u.%u",
            (last >> 24) & 255,
            (last >> 16) & 255,
            (last >> 8) & 255,
            last & 255);

        printf("\nUsable Hosts: %u",
            (1u << (32 - prefix)) - 2);
    }
    else if(prefix == 31) {
        printf("\nUsable addresses: 2 (point-to-point)");
    }
    else {
        printf("\nUsable addresses: 1");
    }

    return 0;
}
