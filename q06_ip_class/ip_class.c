/* Q6: Find the class and type of a given IPv4 address.
 * Build : gcc ip_class.c -o ip_class
 * Run   : ./ip_class */
#include <stdio.h>

int main(void) {
    unsigned a, b, c, d;
    char cls;
    const char *type, *mask;

    printf("Enter IPv4 address (a.b.c.d): ");
    if (scanf("%u.%u.%u.%u", &a, &b, &c, &d) != 4 || a > 255 || b > 255 || c > 255 || d > 255) {
        printf("Invalid IP address.\n");
        return 1;
    }

    if (a < 128)      { cls = 'A'; mask = "255.0.0.0"; }
    else if (a < 192) { cls = 'B'; mask = "255.255.0.0"; }
    else if (a < 224) { cls = 'C'; mask = "255.255.255.0"; }
    else if (a < 240) { cls = 'D'; mask = "N/A (multicast)"; }
    else              { cls = 'E'; mask = "N/A (reserved)"; }

    if (a == 255 && b == 255 && c == 255 && d == 255) type = "Limited broadcast";
    else if (a == 0)                                  type = "Unspecified / this network";
    else if (a == 127)                                type = "Loopback";
    else if (a == 10 || (a == 172 && b >= 16 && b <= 31) || (a == 192 && b == 168)) type = "Private";
    else if (a == 169 && b == 254)                    type = "Link-local (APIPA)";
    else if (cls == 'D')                              type = "Multicast";
    else if (cls == 'E')                              type = "Reserved / experimental";
    else                                              type = "Public";

    printf("\nAddress      : %u.%u.%u.%u\n", a, b, c, d);
    printf("Class        : %c\n", cls);
    printf("Type         : %s\n", type);
    printf("Default mask : %s\n", mask);
    switch (cls) {
        case 'A': printf("Network ID   : %u.0.0.0\nBroadcast    : %u.255.255.255\nHosts/net    : 16777214\n", a, a); break;
        case 'B': printf("Network ID   : %u.%u.0.0\nBroadcast    : %u.%u.255.255\nHosts/net    : 65534\n", a, b, a, b); break;
        case 'C': printf("Network ID   : %u.%u.%u.0\nBroadcast    : %u.%u.%u.255\nHosts/net    : 254\n", a, b, c, a, b, c); break;
        default:  break;
    }
    return 0;
}
