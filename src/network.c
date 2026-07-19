#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "network.h"

#define P 23
#define G 5

typedef struct {
    char filename[64];
    long filesize;
} FileHeader;
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp % 2)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}
unsigned int lcg_state;

void init_lcg(unsigned int seed) {
    lcg_state = seed;
}

unsigned char get_keystream_byte() {
    lcg_state = (1103515245 * lcg_state + 12345) % (1 << 31);
    return (unsigned char)(lcg_state % 256);
}
void run_listener(int port) {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, 3);

    printf("Listening on port %d...\n", port);

    client_fd = accept(server_fd, (struct sockaddr *)&addr, &addrlen);

    int b = rand() % 10 + 1;

    long long A;
    recv(client_fd, &A, sizeof(A), 0);

    long long B = mod_exp(G, b, P);
    send(client_fd, &B, sizeof(B), 0);

    long long K = mod_exp(A, b, P);
    printf("Shared Key: %lld\n", K);

    init_lcg(K);
    FileHeader header;
    recv(client_fd, &header, sizeof(header), 0);

    printf("Receiving: %s (%ld bytes)\n", header.filename, header.filesize);

    FILE *fp = fopen(header.filename, "wb");
    if (!fp) {
        perror("file open failed");
        return;
    }
    long received = 0;
    unsigned char enc, dec;

    while (received < header.filesize) {
        int n = recv(client_fd, &enc, 1, 0);
        if (n <= 0) break;

        dec = enc ^ get_keystream_byte();
        fputc(dec, fp);
        received++;
    }

    printf("File received successfully!\n");

    fclose(fp);
    close(client_fd);
    close(server_fd);
}
void run_sender(char *ip, char *filename, int port) {
    int sock;
    struct sockaddr_in serv_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &serv_addr.sin_addr);

    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("file open failed");
        return;
    }
    int a = rand() % 10 + 1;

    long long A = mod_exp(G, a, P);
    send(sock, &A, sizeof(A), 0);

    long long B;
    recv(sock, &B, sizeof(B), 0);

    long long K = mod_exp(B, a, P);
    printf("Shared Key: %lld\n", K);

    init_lcg(K);
    FileHeader header;
    memset(&header, 0, sizeof(header));
    char *base = strrchr(filename, '/');
    strncpy(header.filename, base ? base + 1 : filename, 63);

    fseek(fp, 0, SEEK_END);
    header.filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    send(sock, &header, sizeof(header), 0);
    unsigned char ch, enc;

    while ((ch = fgetc(fp)) != EOF) {
        enc = ch ^ get_keystream_byte();
        send(sock, &enc, 1, 0);
    }

    printf("File sent successfully!\n");

    fclose(fp);
    close(sock);
}
