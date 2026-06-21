#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void vulnerable() {
    char buffer[64];
    read(0, buffer, 200);

}

int main() {
    printf("[*] system() is at: %p\n", (void*)system);
    fflush(stdout);

    while(1) {
        pid_t pid = fork();
        if (pid == 0) {

            vulnerable();
            printf("OK\n");
            fflush(stdout);
            _exit(0);
        } else {
            int status;
            waitpid(pid, &status, 0);
            if (WIFSIGNALED(status)) {

                printf("CRASH\n");
            } else {
                printf("SAFE\n");
            }
            fflush(stdout);
        }
    }
    return 0;
}
