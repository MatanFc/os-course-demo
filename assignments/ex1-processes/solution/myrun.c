/*
 * myrun — reference solution for ex1 (processes).
 *
 * Reads commands from stdin, one per line, and runs each one in a child
 * process (fork + execvp), waiting for it before starting the next.
 * After each command prints "[<cmd>] exit <code>" or "[<cmd>] signal <sig>".
 * At end of input prints "summary: <n> run, <f> failed".
 * Exits 0 if every command succeeded, 1 otherwise.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define DELIMS " \t\r\n"

/* Split line in place into a NULL-terminated argv array (caller frees the
 * array, not the strings). Returns the number of arguments, or -1 on error. */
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

/* Run one command and report how it ended. Returns 1 if it failed. */
static int run_command(char **argv)
{
    /* Flush before fork, or buffered output may be printed twice or out of
     * order when stdout is a file or a pipe. */
    if (fflush(stdout) == EOF) {
        perror("fflush");
        exit(1);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "myrun: %s: %s\n", argv[0], strerror(errno));
        _exit(127); /* _exit: do not flush the parent's copied buffers */
    }

    int status;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            perror("waitpid");
            exit(1);
        }
    }

    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        printf("[%s] exit %d\n", argv[0], code);
        return code != 0;
    }
    if (WIFSIGNALED(status)) {
        printf("[%s] signal %d\n", argv[0], WTERMSIG(status));
        return 1;
    }
    return 1;
}

int main(void)
{
    char *line = NULL;
    size_t len = 0;
    int total = 0;
    int failed = 0;

    while (getline(&line, &len, stdin) != -1) {
        char **argv = NULL;
        int argc = split_args(line, &argv);
        if (argc < 0) {
            perror("malloc");
            free(line);
            return 1;
        }
        if (argc > 0) {
            total++;
            failed += run_command(argv);
        }
        free(argv);
    }
    if (ferror(stdin)) {
        perror("getline");
        free(line);
        return 1;
    }
    free(line);

    printf("summary: %d run, %d failed\n", total, failed);
    return failed == 0 ? 0 : 1;
}
