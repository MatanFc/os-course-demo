#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    char line[256];
    char *args[64];
    int total = 0, failed = 0;

    while (fgets(line, sizeof line, stdin)) {
        int n = 0;
        char *tok = strtok(line, " \t\n");
        while (tok && n < 63) {
            args[n++] = tok;
            tok = strtok(NULL, " \t\n");
        }
        args[n] = NULL;
        if (n == 0) {
            continue;
        }

        fflush(stdout);
        int pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            printf("command not found\n");
            exit(127);
        }
        int status;
        wait(&status);
        total++;
        printf("[%s] exit %d\n", args[0], WEXITSTATUS(status));
        if (WEXITSTATUS(status) != 0) {
            failed++;
        }
    }
    printf("summary: %d run, %d failed\n", total, failed);
    return 0;
}
