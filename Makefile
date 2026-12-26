CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/paths.c
HEADERS := src/paths.h

.PHONY: all test check clean
all: test_paths

test_paths: $(MODEL) tests/test_paths.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_paths.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_paths
	./test_paths

# Build and tests.
check: all test

clean:
	rm -f test_paths theory_figs
