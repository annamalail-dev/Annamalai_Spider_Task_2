#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "network.h"

int main() {
    char input[256];
    char *args[10];

    while (1) {
        printf("nittalk> ");
        fgets(input, sizeof(input), stdin);

        input[strcspn(input, "\n")] = 0;

        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL) {
            i++;
            args[i] = strtok(NULL, " ");
        }

        if (args[0] == NULL)
            continue;

        if (strcmp(args[0], "exit") == 0)
            break;

        if (strcmp(args[0], "nittalk") == 0) {

            if (args[1] == NULL) {
                printf("Usage:\n");
                printf("nittalk -listen <port>\n");
                printf("nittalk -s <IP> -f <file>\n");
                continue;
            }

            if (strcmp(args[1], "-listen") == 0) {
                int port = atoi(args[2]);
                run_listener(port);
            }

            else if (strcmp(args[1], "-s") == 0) {
                char *ip = args[2];

                if (args[3] && strcmp(args[3], "-f") == 0) {
                    run_sender(ip, args[4], 4443);
                } else {
                    printf("Usage: nittalk -s <IP> -f <file>\n");
                }
            }
        }
    }

    return 0;
}
