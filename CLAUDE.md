# Operating Systems course — course repository

## What this repo is
Assignments, reference solutions, tests and grading for a second-year Operating Systems course.
Students receive only an assignment's `handout/` folder. Nothing from `solution/`, `tests/` or
`RUBRIC.md` may ever appear in `handout/`, not even as a hint.

## Layout of every assignment
```
assignments/exN-<topic>/
  Makefile             copy from ex1-processes; keep the targets all / test / check / clean
  handout/README.md    student instructions
  handout/skeleton/    starter code; must compile with the course flags
  solution/            reference solution, never published
  tests/run_tests.sh   copy from ex1-processes
  tests/cases/         <name>.in, <name>.expected, optional <name>.code
  tests/helpers/       small scripts the test cases call
  RUBRIC.md            criteria with points, total exactly 100
```
`assignments/ex1-processes` is the reference for style, structure and tone.

## C conventions
- C11 + POSIX only. Course flags: `-std=c11 -Wall -Wextra -Werror -g -D_POSIX_C_SOURCE=200809L`
- Forbidden in solutions and skeletons: `system()`, `popen()`, and running commands through `sh -c`
- Check every system call's return value; on error call `perror()` and exit with status 1
- In a child process after a failed `exec*`, use `_exit`, never `exit`
- No fixed-size buffers for input of unknown length; use `getline`
- Solutions must pass `make check` (AddressSanitizer + UBSan) with zero reports
- Tests must run identically on macOS and Linux: no `timeout`, no GNU-only flags, bash 3.2 compatible

## Student-facing text (handout/README.md)
- Hebrew, with technical terms, function names, commands and code in English
- Same sections as ex1: topics, estimated hours, what to write, numbered requirements, what is forbidden, an example run, how to build and test
- Every requirement must be testable and match the tests exactly (output format, exit codes)

## Commands
```
make / make test / make check          from the repo root: all assignments
make test SRC=<file.c>                 inside an assignment: test any source file
```

## Department plugin
Creating assignments, grading and the student simulator come from the department's `cs-teaching`
plugin (`/cs-teaching:new-assignment`, `/cs-teaching:grade`). This file holds only what is
specific to this course.

## Grading
Submissions live in `submissions/<exN>/<student_id>/`. They are read-only: never edit, move or
"fix" a submission. Feedback to students is written in Hebrew.
