#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(void)
{
    char line[4096];
    int total = 0, failed = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        char cmd[1024] = "";
        char name[256] = "";
        char *tok = strtok(line, " \t\r\n");
        if (tok == NULL) {
            continue;
        }
        strcpy(name, tok);
        while (tok != NULL) {
            strcat(cmd, tok);
            strcat(cmd, " ");
            tok = strtok(NULL, " \t\r\n");
        }
        fflush(stdout);
        int status = system(cmd);
        total++;
        if (WIFSIGNALED(status)) {
            printf("[%s] signal %d\n", name, WTERMSIG(status));
            failed++;
        } else {
            printf("[%s] exit %d\n", name, WEXITSTATUS(status));
            if (WEXITSTATUS(status) != 0) {
                failed++;
            }
        }
    }
    printf("summary: %d run, %d failed\n", total, failed);
    return failed ? 1 : 0;
}
