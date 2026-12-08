/* Q8(a): TCP "Say Hello to Each Other" - CLIENT. Type 'bye' to end the chat.
 * Build : gcc client.c -o client        (Windows/MinGW: add -lws2_32)
 * Run   : ./client [server_ip]          (default 127.0.0.1) */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s;
    char filename[100];
    char buffer[1024];
    char status[3] = {0};

    struct sockaddr_in server = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr *)&server, sizeof(server));

    printf("Enter filename available on server: ");
    scanf("%99s", filename);

    send(s, filename, strlen(filename) + 1, 0);

    recv(s, status, 2, 0);

    if(strcmp(status, "OK") != 0) {
        printf("File not found on server.\n");
        close(s);
        return 0;
    }

    FILE *fp = fopen("received_file", "wb");

    if(fp == NULL) {
        printf("Cannot create output file.\n");
        close(s);
        return 1;
    }

    int bytes;

    while((bytes = recv(s, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, 1, bytes, fp);
    }

    fclose(fp);

    printf("File received successfully.\n");

    close(s);

    return 0;
}
