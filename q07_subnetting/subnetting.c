/* Q7: Subnetting - find subnet mask, hosts per subnet and the range of every subnet.
 * Build : gcc subnetting.c -o subnetting
 * Run   : ./subnetting */
#include <stdio.h>
#include <stdint.h>

static const char *ips(uint32_t x, char *buf) {
    sprintf(buf, "%u.%u.%u.%u", (unsigned)(x >> 24), (unsigned)((x >> 16) & 255), (unsigned)((x >> 8) & 255), (unsigned)(x & 255));
    return buf;
}

int main(void) {
    unsigned a, b, c, d, subnets, i, count;
    uint32_t addr, mask, net, size;
    int def, borrow = 0, prefix;
    char t1[20], t2[20], t3[20], t4[20];

    printf("Enter network address (a.b.c.d): ");
    if (scanf("%u.%u.%u.%u", &a, &b, &c, &d) != 4 || a > 255 || b > 255 || c > 255 || d > 255) {
        printf("Invalid IP address.\n");
        return 1;
    }
    addr = ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)c << 8) | d;
    def = a < 128 ? 8 : a < 192 ? 16 : a < 224 ? 24 : 0;
    if (!def) { printf("Only class A, B and C addresses can be subnetted.\n"); return 1; }

    printf("Number of subnets required: ");
    if (scanf("%u", &subnets) != 1 || subnets < 1) { printf("Invalid number.\n"); return 1; }
    while ((1u << borrow) < subnets) borrow++;
    prefix = def + borrow;
    if (prefix > 30) { printf("Too many subnets for this class.\n"); return 1; }

    mask  = 0xFFFFFFFFu << (32 - prefix);
    net   = addr & (0xFFFFFFFFu << (32 - def));
    size  = 1u << (32 - prefix);
    count = 1u << borrow;

    printf("\nClass %c, default prefix /%d\n", a < 128 ? 'A' : a < 192 ? 'B' : 'C', def);
    printf("Subnet bits borrowed : %d\n", borrow);
    printf("New subnet mask      : %s  (/%d)\n", ips(mask, t1), prefix);
    printf("Subnets created      : %u\n", count);
    printf("Addresses per subnet : %u (usable hosts: %u)\n", size, size - 2);
    printf("Your address belongs to subnet #%u\n\n", (unsigned)((addr - net) / size));

    printf("%-4s %-16s %-16s %-16s %-16s\n", "No.", "Network", "First host", "Last host", "Broadcast");
    for (i = 0; i < count && i < 64; i++) {
        uint32_t n0 = net + i * size;
        printf("%-4u %-16s %-16s %-16s %-16s\n", i, ips(n0, t1), ips(n0 + 1, t2), ips(n0 + size - 2, t3), ips(n0 + size - 1, t4));
    }
    if (count > 64) printf("... (%u more subnets not shown)\n", count - 64);
    return 0;
}
