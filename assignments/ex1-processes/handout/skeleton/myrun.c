/*
 * myrun — ex1 skeleton.
 *
 * Fill in run_command(). Do not change the output format: the tests
 * compare your output to the expected output byte by byte.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define DELIMS " \t\r\n"

/* Provided: split line in place into a NULL-terminated argv array.
 * The caller frees the array (not the strings). Returns the number of
 * arguments, or -1 if memory allocation failed. */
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

/* TODO: run argv[0] with its arguments in a child process, wait for it,
 * and print "[<cmd>] exit <code>" or "[<cmd>] signal <sig>".
 * Return 1 if the command failed (non-zero exit or killed by a signal),
 * 0 if it succeeded. */
static int run_command(char **argv)
{
    (void)argv;
    return 0;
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
    free(line);

    printf("summary: %d run, %d failed\n", total, failed);
    return failed == 0 ? 0 : 1;
}
