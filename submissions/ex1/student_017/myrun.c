#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define DELIMS " \t\r\n"

static int split_args(char *line, char ***argv_out)
{
    size_t cap = 8;
    size_t n = 0;
    char **argv = malloc(cap * sizeof *argv);
    if (argv == NULL) {
        return -1;
    }
    char *save = NULL;
    for (char *tok = strtok_r(line, DELIMS, &save); tok != NULL;
         tok = strtok_r(NULL, DELIMS, &save)) {
        if (n + 1 >= cap) {
            cap *= 2;
            char **bigger = realloc(argv, cap * sizeof *argv);
            if (bigger == NULL) {
                free(argv);
                return -1;
            }
            argv = bigger;
        }
        argv[n++] = tok;
    }
    argv[n] = NULL;
    *argv_out = argv;
    return (int)n;
}

static int run_command(char **argv)
{
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        execvp(argv[0], argv);
        perror(argv[0]);
        exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        exit(1);
    }
    if (WIFEXITED(status)) {
        printf("[%s] exit %d\n", argv[0], WEXITSTATUS(status));
        return WEXITSTATUS(status) != 0;
    }
    printf("[%s] signal %d\n", argv[0], WTERMSIG(status));
    return 1;
}

int main(void)
{
    char *line = NULL;
    size_t len = 0;
    int total = 0, failed = 0;

    while (getline(&line, &len, stdin) != -1) {
        char **argv = NULL;
        int argc = split_args(line, &argv);
        if (argc < 0) {
            perror("malloc");
            return 1;
        }
        if (argc > 0) {
            total++;
            failed += run_command(argv);
        }
        free(argv);
    }
    free(line);
    printf("summary: %d run, %d failed\n", total, failed);
    return failed ? 1 : 0;
}
