# ex1 — Rubric (100 points)

| # | Criterion | Points |
| --- | --- | --- |
| 1 | Automated tests (`make test`): 5 points per passing case, 9 cases | 45 |
| 2 | Correct process handling: `fork`/`execvp`/`waitpid`, no `system()`/`popen()`/`sh -c` | 15 |
| 3 | Exit status vs. signal reported correctly (`WIFEXITED` / `WIFSIGNALED`) | 10 |
| 4 | Output buffering: `fflush(stdout)` before `fork`, `_exit` (not `exit`) after a failed `execvp` | 10 |
| 5 | Error handling: return values of `fork`, `waitpid` and allocations checked; errors to `stderr` | 10 |
| 6 | Memory safety: `make check` clean (no AddressSanitizer / UBSan reports), no fixed-size line buffers | 5 |
| 7 | Code quality: readable, no compiler warnings under `-Wall -Wextra -Werror` | 5 |
| | **Total** | **100** |

## Deductions

- Uses `system()`, `popen()` or `sh -c`: criterion 2 scores 0, regardless of test results.
- Does not compile with the course flags: maximum grade 40.
- Late submission: 5 points per day, up to 3 days.
