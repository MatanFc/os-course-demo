# ex1-processes
#   make                    build the reference solution
#   make test               run the tests
#   make check              run the tests with AddressSanitizer + UBSan
#   make test SRC=<file.c>  test any other source file (e.g. a submission)

CC      ?= cc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -g -D_POSIX_C_SOURCE=200809L
SANFLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer
SRC     ?= solution/myrun.c

all: build/myrun

build/myrun: FORCE
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $(SRC)

build/myrun-san: FORCE
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANFLAGS) -o $@ $(SRC)

test: build/myrun
	@./tests/run_tests.sh build/myrun

check: build/myrun-san
	@./tests/run_tests.sh build/myrun-san

clean:
	rm -rf build

FORCE:
.PHONY: all test check clean FORCE
