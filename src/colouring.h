/* The chromatic number of small graphs by exact search. Theory: docs/theory/03-colouring.md. */
#ifndef COLOURING_H
#define COLOURING_H

#include "simple.h"

/* The smallest number of colours of a proper colouring; colour[v] is one with colours 0, 1, ... */
int chromatic_number(const SimpleGraph *g, int *colour);

/* The largest degree of a vertex. */
int largest_degree(const SimpleGraph *g);

#endif
