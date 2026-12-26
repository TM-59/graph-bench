CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/paths.c
HEADERS := src/paths.h

.PHONY: all test check clean theory-figs
all: test_paths theory_figs

test_paths: $(MODEL) tests/test_paths.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_paths.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_paths
	./test_paths

# Regenerates the figures of docs/theory and docs/theory/figures/values.md.
theory_figs: $(MODEL) src/svg.c tests/theory_figs.c $(HEADERS) src/svg.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) src/svg.c tests/theory_figs.c $(LDLIBS)

theory-figs: theory_figs
	mkdir -p docs/theory/figures
	./theory_figs docs/theory/figures

# Build and tests.
check: all test

clean:
	rm -f test_paths theory_figs
