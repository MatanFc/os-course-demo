---
name: grade
description: Grade a student submission against its assignment's rubric and draft feedback in Hebrew. Use when asked to grade, check or give feedback on a submission.
argument-hint: <path to submission folder, e.g. submissions/ex1/student_042>
---

Grade the submission at: $ARGUMENTS

The submission is read-only: never edit, move, compile in place or "fix" it.

1. **Find the assignment.** The folder `submissions/<exN>/...` belongs to `assignments/<exN>-*`.
   Read its `RUBRIC.md` and `handout/README.md`.
2. **Run the checks** from the assignment folder, pointing `SRC` at the submission's source file:
   - `make test SRC=<path>` and `make check SRC=<path>`
   - Search the source for forbidden calls (see CLAUDE.md).
   If a test hangs or crashes, find out why from the code. Don't stop at "timed out".
3. **Score every rubric criterion.** For each one, give the points and the evidence: a test name,
   or a file and line number. Apply the rubric's deductions section exactly.
4. **Write the feedback** to `grading/<exN>/<student_id>.md`, using
   [feedback-template.md](feedback-template.md). The feedback is in Hebrew, with code, function names
   and commands in English. Be specific and kind: say what to change, not only what is wrong.
5. **Reply** with the total score, the one most important issue, and anything you were unsure about.
   The lecturer reviews every grade before it is released, so flag judgment calls instead of hiding them.
