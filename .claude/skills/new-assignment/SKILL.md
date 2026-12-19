---
name: new-assignment
description: Create a new OS course assignment with handout, skeleton, reference solution, tests and rubric. Use when asked to create, draft or write an assignment, exercise or homework.
argument-hint: <topic and requirements>
---

Create a new assignment for: $ARGUMENTS

Follow the conventions in CLAUDE.md. Work in this order:

1. **Study the reference.** Read `assignments/ex1-processes` end to end: handout, skeleton, solution,
   Makefile, tests and rubric. Match its structure, tone and level of detail.
2. **Pick the folder name** `assignments/exN-<topic>`, with N one higher than the last existing assignment.
3. **Specify before coding.** Write `handout/README.md` first: exact output formats, exit codes,
   and what happens on every error. If a requirement can't be tested, rewrite it until it can.
4. **Write the reference solution** in `solution/`, following every C convention in CLAUDE.md.
5. **Derive the skeleton** from the solution by removing the core logic. Keep parsing and boilerplate
   that are not the point of the exercise. The skeleton must compile with the course flags.
6. **Write the tests** in `tests/cases/`. Cover at least:
   - the normal case, and output order when stdout is redirected to a file
   - empty input, and input without a trailing newline
   - every error path the handout promises (bad command, failing system call, signal, ...)
   - a very long input line (over 1000 characters)
   - every exit code the handout specifies
7. **Write `RUBRIC.md`** in the format of ex1: criteria with points totalling exactly 100, at least
   20 points for error handling and process/resource handling, and the deductions section.
8. **Verify.** From the assignment folder run `make test`, `make check`, and
   `make test SRC=handout/skeleton/<file>.c` (the skeleton must compile; its tests may fail).
   Do not finish while the solution fails any test or `make check` reports anything.
9. **Test the handout on a "student".** Copy only the new `handout/` folder to a fresh temporary
   folder (`mktemp -d`), then delegate to the `student-simulator` subagent with that folder's path.
   Fix every *blocking* ambiguity it reports in `handout/README.md` (and in the tests, if the fix
   changes behaviour), then run step 8 again.
10. **Report** in a short summary: estimated student hours, topics covered, the ambiguities the
    simulator found and how you resolved them.
