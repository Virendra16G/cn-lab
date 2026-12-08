/* Q11: (a) Shortest-path routing, RIP, OSPF   (b) TCP vs UDP congestion analysis.
 * Build : gcc routing.c -o routing
 * Run   : ./routing */
#include <stdio.h>
#define N 6
#define INF 9999

static const char *nm = "ABCDEF";
/* Link costs between routers A..F (0 = no direct link) */
static const int cost[N][N] = {
    {0,  7,  9,  0,  0, 14},
    {7,  0, 10, 15,  0,  0},
    {9, 10,  0, 11,  0,  2},
    {0, 15, 11,  0,  6,  0},
    {0,  0,  0,  6,  0,  9},
    {14, 0,  2,  0,  9,  0}};

static void topology(void) {
    int i, j;
    printf("\nTopology (cost matrix):\n    ");
    for (i = 0; i < N; i++) printf("%4c", nm[i]);
    for (i = 0; i < N; i++) {
        printf("\n%4c", nm[i]);
        for (j = 0; j < N; j++) printf("%4d", cost[i][j]);
    }
    printf("\n");
}

/* Dijkstra: shortest distance and predecessor from src to every router */
static void dijkstra(int src, int *dist, int *prev) {
    int done[N] = {0}, i, u, v, k;
    for (i = 0; i < N; i++) { dist[i] = INF; prev[i] = -1; }
    dist[src] = 0;
    for (k = 0; k < N; k++) {
        u = -1;
        for (i = 0; i < N; i++) if (!done[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (dist[u] >= INF) break;
        done[u] = 1;
        for (v = 0; v < N; v++)
            if (cost[u][v] && dist[u] + cost[u][v] < dist[v]) { dist[v] = dist[u] + cost[u][v]; prev[v] = u; }
    }
}

static void print_path(int v, const int *prev) {
    if (prev[v] >= 0) { print_path(prev[v], prev); printf("->"); }
    printf("%c", nm[v]);
}

static int next_hop(int v, int src, const int *prev) {
    while (prev[v] >= 0 && prev[v] != src) v = prev[v];
    return v;
}

static void shortest_path(void) {
    int dist[N], prev[N], s, d;
    char a, b;
    topology();
    printf("\nSource and destination router (e.g. A E): ");
    if (scanf(" %c %c", &a, &b) != 2) return;
    s = a - 'A'; d = b - 'A';
    if (s < 0 || s >= N || d < 0 || d >= N) { printf("Invalid router.\n"); return; }
    dijkstra(s, dist, prev);
    printf("Shortest path cost %c -> %c = %d\nPath: ", a, b, dist[d]);
    print_path(d, prev);
    printf("\n");
}

/* OSPF = link-state: every router knows the whole map (costs) and runs Dijkstra itself */
static void ospf(void) {
    int dist[N], prev[N], r, d;
    topology();
    for (r = 0; r < N; r++) {
        dijkstra(r, dist, prev);
        printf("\nOSPF routing table of router %c\n%-6s %-6s %-9s %s\n", nm[r], "Dest", "Cost", "Next hop", "Path");
        for (d = 0; d < N; d++) {
            if (d == r) continue;
            printf("%-6c %-6d %-9c ", nm[d], dist[d], nm[next_hop(d, r, prev)]);
            print_path(d, prev);
            printf("\n");
        }
    }
}

/* RIP = distance-vector: metric is hop count, 16 means unreachable, tables exchanged with neighbours */
static void rip(void) {
    int d[N][N], nh[N][N], i, j, k, it = 0, changed;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            d[i][j] = (i == j) ? 0 : (cost[i][j] ? 1 : 16);
            nh[i][j] = (i == j || cost[i][j]) ? j : -1;
        }
    do {
        changed = 0;
        for (i = 0; i < N; i++)
            for (k = 0; k < N; k++) {
                if (!cost[i][k]) continue;               /* k is a neighbour of i */
                for (j = 0; j < N; j++)
                    if (d[k][j] + 1 < d[i][j]) { d[i][j] = d[k][j] + 1; nh[i][j] = k; changed = 1; }
            }
        printf("Exchange round %d : %s\n", ++it, changed ? "tables updated" : "no change (converged)");
    } while (changed);
    for (i = 0; i < N; i++) {
        printf("\nRIP routing table of router %c\n%-6s %-6s %s\n", nm[i], "Dest", "Hops", "Next hop");
        for (j = 0; j < N; j++)
            if (i != j) printf("%-6c %-6d %c\n", nm[j], d[i][j], nh[i][j] < 0 ? '-' : nm[nh[i][j]]);
    }
}

/* TCP (slow start + congestion avoidance, Tahoe on loss) versus UDP (constant rate, no feedback) */
static void congestion(void) {
    int cap = 16, udp = 24, ssth = 16, cwnd = 1, rtt, del, udel, tcpTot = 0, udpTot = 0;
    printf("\nBottleneck capacity = %d pkts/RTT, UDP sends %d pkts/RTT (no congestion control)\n\n", cap, udp);
    printf("RTT | TCP cwnd | TCP phase       | TCP delivered | UDP sent | UDP delivered | UDP lost\n");
    for (rtt = 1; rtt <= 25; rtt++) {
        const char *ph = cwnd < ssth ? "Slow start" : "Cong. avoidance";
        del = cwnd < cap ? cwnd : cap;
        udel = udp < cap ? udp : cap;
        tcpTot += del; udpTot += udel;
        printf("%3d | %8d | %-15s | %13d | %8d | %13d | %8d\n", rtt, cwnd, ph, del, udp, udel, udp - udel);
        if (cwnd > cap) {
            ssth = cwnd / 2; cwnd = 1;
            printf("    * TCP packet loss -> ssthresh = %d, cwnd reset to 1\n", ssth);
        } else if (cwnd < ssth) { cwnd *= 2; if (cwnd > ssth) cwnd = ssth; }
        else cwnd++;
    }
    printf("\nTCP delivered %d pkts (link utilisation %d%%): it backs off after each loss.\n", tcpTot, tcpTot * 100 / (25 * cap));
    printf("UDP delivered %d pkts but lost %d%% of what it sent: it never slows down.\n", udpTot, (udp - cap) * 100 / udp);
}

int main(void) {
    int ch;
    for (;;) {
        printf("\n1. Shortest path (Dijkstra)  2. RIP  3. OSPF  4. TCP vs UDP congestion  0. Exit\nChoice: ");
        if (scanf("%d", &ch) != 1 || ch == 0) break;
        switch (ch) {
            case 1: shortest_path(); break;
            case 2: topology(); rip(); break;
            case 3: ospf(); break;
            case 4: congestion(); break;
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
