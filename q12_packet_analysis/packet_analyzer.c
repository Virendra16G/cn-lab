/* Q12: Analyse Ethernet, IP, TCP and UDP headers of a packet captured in Wireshark.
 * In Wireshark: right-click packet -> Copy -> ...as a Hex Stream, then paste it here (option 3).
 * Build : gcc packet_analyzer.c -o packet_analyzer
 * Run   : ./packet_analyzer */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAXP 2000

typedef unsigned char u8;

/* Sample frames (Ethernet + IPv4 + TCP SYN / UDP datagram) */
static const char *SAMPLE_TCP =
    "001a2b3c4d5e00aabbccddee0800" "450000281c46400040060000c0a8010ac0a80101"
    "c3500050" "00000001" "00000000" "50027210" "00000000";
static const char *SAMPLE_UDP =
    "001a2b3c4d5e00aabbccddee0800" "450000201c47000040110000c0a8010a08080808"
    "04d20035000c0000" "74657374";

static unsigned r16(const u8 *p) { return ((unsigned)p[0] << 8) | p[1]; }
static unsigned long r32(const u8 *p) {
    return ((unsigned long)p[0] << 24) | ((unsigned long)p[1] << 16) | ((unsigned long)p[2] << 8) | p[3];
}
static void mac(const char *t, const u8 *p) {
    printf("%s%02x:%02x:%02x:%02x:%02x:%02x\n", t, p[0], p[1], p[2], p[3], p[4], p[5]);
}
static void ipv4(const char *t, const u8 *p) { printf("%s%u.%u.%u.%u\n", t, p[0], p[1], p[2], p[3]); }

static void payload(const u8 *p, int n) {
    int i;
    printf("Payload         : %d byte(s)", n);
    for (i = 0; i < n && i < 16; i++) printf("%s%02x", i ? " " : "  ", p[i]);
    printf("\n");
}

static int hex2bytes(const char *s, u8 *out) {
    int n = 0, hi = -1, v;
    for (; *s && n < MAXP; s++) {
        if (!isxdigit((unsigned char)*s)) continue;
        v = isdigit((unsigned char)*s) ? *s - '0' : tolower((unsigned char)*s) - 'a' + 10;
        if (hi < 0) hi = v; else { out[n++] = (u8)(hi * 16 + v); hi = -1; }
    }
    return n;
}

static void analyse(const u8 *p, int n) {
    static const char *fname[] = {"FIN", "SYN", "RST", "PSH", "ACK", "URG"};
    unsigned type, ihl, proto, off, len;
    int i;

    if (n < 14) { printf("Frame too short.\n"); return; }
    printf("\n=== 1. Ethernet II ===\n");
    mac("Destination MAC : ", p);
    mac("Source MAC      : ", p + 6);
    type = r16(p + 12);
    printf("EtherType       : 0x%04x (%s)\n", type,
           type == 0x0800 ? "IPv4" : type == 0x0806 ? "ARP" : type == 0x86dd ? "IPv6" : "Other");
    if (type != 0x0800 || n < 34) { printf("(Only IPv4 payloads are decoded further.)\n"); return; }

    p += 14; n -= 14;
    ihl = (p[0] & 15u) * 4; proto = p[9];
    printf("\n=== 2. IP (IPv4) ===\n");
    printf("Version         : %u\nHeader length   : %u bytes\nTOS / DSCP      : 0x%02x\n", p[0] >> 4, ihl, p[1]);
    printf("Total length    : %u\nIdentification  : 0x%04x (%u)\n", r16(p + 2), r16(p + 4), r16(p + 4));
    printf("Flags           : %s%s\nFragment offset : %u\n", (p[6] & 0x40) ? "DF " : "", (p[6] & 0x20) ? "MF" : "", (r16(p + 6) & 0x1fff) * 8);
    printf("TTL             : %u\nProtocol        : %u (%s)\nHeader checksum : 0x%04x\n", p[8], proto,
           proto == 6 ? "TCP" : proto == 17 ? "UDP" : proto == 1 ? "ICMP" : "Other", r16(p + 10));
    ipv4("Source IP       : ", p + 12);
    ipv4("Destination IP  : ", p + 16);
    if (ihl < 20 || n < (int)ihl + 8) return;
    p += ihl; n -= (int)ihl;

    if (proto == 6 && n >= 20) {
        off = (p[12] >> 4) * 4u;
        printf("\n=== 3. TCP ===\n");
        printf("Source port     : %u\nDestination port: %u\n", r16(p), r16(p + 2));
        printf("Sequence number : %lu\nAck number      : %lu\nHeader length   : %u bytes\n", r32(p + 4), r32(p + 8), off);
        printf("Flags           :");
        for (i = 0; i < 6; i++) if (p[13] & (1 << i)) printf(" %s", fname[i]);
        printf("\nWindow size     : %u\nChecksum        : 0x%04x\nUrgent pointer  : %u\n", r16(p + 14), r16(p + 16), r16(p + 18));
        if ((int)off <= n) payload(p + off, n - (int)off);
    } else if (proto == 17) {
        len = r16(p + 4);
        printf("\n=== 4. UDP ===\n");
        printf("Source port     : %u\nDestination port: %u\nLength          : %u\nChecksum        : 0x%04x\n", r16(p), r16(p + 2), len, r16(p + 6));
        if (len >= 8 && (int)len <= n) payload(p + 8, (int)len - 8);
    } else printf("\nProtocol %u is not decoded by this program.\n", proto);
}

int main(void) {
    static char line[5000];
    u8 pkt[MAXP];
    int ch, n;

    printf("1. Sample TCP packet   2. Sample UDP packet   3. Paste Wireshark hex stream\nChoice: ");
    if (!fgets(line, sizeof line, stdin)) return 1;
    ch = atoi(line);
    if (ch == 1) n = hex2bytes(SAMPLE_TCP, pkt);
    else if (ch == 2) n = hex2bytes(SAMPLE_UDP, pkt);
    else {
        printf("Paste hex stream and press Enter:\n");
        if (!fgets(line, sizeof line, stdin)) return 1;
        n = hex2bytes(line, pkt);
    }
    analyse(pkt, n);
    return 0;
}
