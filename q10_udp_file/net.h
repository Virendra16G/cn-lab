/* net.h - portable socket helpers (Windows / Linux / macOS) */
#ifndef NET_H
#define NET_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define socklen_t int
#define CLOSE closesocket
#define NET_INIT() do { WSADATA w_; WSAStartup(MAKEWORD(2, 2), &w_); } while (0)
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define CLOSE close
#define NET_INIT() ((void)0)
#endif

static inline void fill_addr(struct sockaddr_in *a, const char *ip, int port) {
    memset(a, 0, sizeof *a);
    a->sin_family = AF_INET;
    a->sin_addr.s_addr = ip ? inet_addr(ip) : htonl(INADDR_ANY);
    a->sin_port = htons((unsigned short)port);
}
static inline int tcp_listen(int port) {
    struct sockaddr_in a; int s, o = 1;
    NET_INIT();
    s = (int)socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (char *)&o, sizeof o);
    fill_addr(&a, NULL, port);
    if (bind(s, (struct sockaddr *)&a, sizeof a) < 0 || listen(s, 5) < 0) { perror("bind/listen"); exit(1); }
    return s;
}
static inline int tcp_connect(const char *ip, int port) {
    struct sockaddr_in a; int s;
    NET_INIT();
    s = (int)socket(AF_INET, SOCK_STREAM, 0);
    fill_addr(&a, ip, port);
    if (connect(s, (struct sockaddr *)&a, sizeof a) < 0) { perror("connect"); CLOSE(s); return -1; }
    return s;
}
static inline int udp_socket(void) { NET_INIT(); return (int)socket(AF_INET, SOCK_DGRAM, 0); }
static inline int udp_bind(int port) {
    struct sockaddr_in a; int s = udp_socket();
    fill_addr(&a, NULL, port);
    if (bind(s, (struct sockaddr *)&a, sizeof a) < 0) { perror("bind"); exit(1); }
    return s;
}
static inline void set_timeout(int s, int ms) {   /* receive timeout in milliseconds */
#ifdef _WIN32
    DWORD t = (DWORD)ms; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char *)&t, sizeof t);
#else
    struct timeval t; t.tv_sec = ms / 1000; t.tv_usec = (ms % 1000) * 1000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
#endif
}
#endif
