#define _GNU_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void secret() {
    printf("\n[+] SECRET FUNCTION REACHED!\n");
    printf("[+] Buffer Overflow successful!\n");
    printf("[+] In a real exploit, this would be a shell.\n");
    exit(0);
}

void vulnerable() {
    char buffer[64];


    read(0, buffer, 200);
    printf("[*] Buffer contains: %.20s...\n", buffer);
}

int main() {
    printf("[*] Program started\n");
    printf("[*] secret() is at address: %p\n", (void*)secret);
    printf("[*] Send your payload via stdin:\n");
    fflush(stdout);

    vulnerable();

    printf("\n[*] Program finished normally - no exploit\n");
    return 0;
}
