#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void vulnerable() {
    char buffer[64];
    read(0, buffer, 200);
    printf("[*] Buffer: %.20s...\n", buffer);
}

int main() {

    printf("[*] ASLR enabled — addresses change every run!\n");
    printf("[*] system() is at: %p\n", (void*)system);
    printf("[*] Send payload:\n");
    fflush(stdout);

    vulnerable();

    printf("[*] Finished normally\n");
    return 0;
}
