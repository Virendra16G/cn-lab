/* Q8(a): TCP "Say Hello to Each Other" - SERVER. Type 'bye' to end the chat.
 * Build : gcc server.c -o server        (Windows/MinGW: add -lws2_32)
 * Run   : ./server   (start first) */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s, c;
    char buffer[1024];
    char filename[100];

    struct sockaddr_in server = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));
    listen(s, 5);

    printf("File Server Waiting...\n");

    c = accept(s, NULL, NULL);

    recv(c, filename, sizeof(filename), 0);
    filename[sizeof(filename)-1] = '\0';

    FILE *fp = fopen(filename, "rb");

    if(fp == NULL) {
        send(c, "ERROR", 5, 0);
    } else {
        send(c, "OK", 2, 0);

        int bytes;
        while((bytes = fread(buffer, 1,
                             sizeof(buffer), fp)) > 0) {
            if(send(c, buffer, bytes, 0) <= 0)
                break;
        }

        fclose(fp);
        printf("File sent successfully.\n");
    }

    close(c);
    close(s);

    return 0;
}
