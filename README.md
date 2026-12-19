# Operating Systems — course repository

Assignments, reference solutions, tests and grading material for the Operating Systems course.

```
assignments/<exN-topic>/   one folder per assignment
submissions/<exN>/         student submissions to grade (anonymized)
```

## Common commands

```
make           build every assignment's reference solution
make test      run every assignment's tests
make check     run the tests with AddressSanitizer + UBSan
```

Inside an assignment folder, `make test SRC=<file.c>` tests any source file, for example a submission:

```
cd assignments/ex1-processes
make test SRC=../../submissions/ex1/student_017/myrun.c
```

Requirements: a C compiler (`cc`), `make` and `bash`. On macOS, install the Xcode Command Line Tools (`xcode-select --install`).
