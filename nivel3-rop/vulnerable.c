#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void vulnerable() {
    char buffer[64];
    read(0, buffer, 200);
    printf("[*] Buffer contains: %.20s...\n", buffer);
}

int main() {
    printf("[*] Program started (NX enabled)\n");
    printf("[*] system() is at address: %p\n", (void*)system);
    printf("[*] Send your payload via stdin:\n");
    fflush(stdout);

    vulnerable();

    printf("\n[*] Program finished normally\n");
    return 0;
}
