/* Site percolation on the L x L square lattice. Theory: docs/theory/06-percolation.md. */
#ifndef PERCOLATION_H
#define PERCOLATION_H

#include <stdint.h>

/* Writes the L * L sites (row * L + column) in a random order; state is the generator's state. */
void site_order(int L, uint64_t *state, int *order);

/* The number of sites occupied when, taken in this order, they first join the top row to the bottom
 * row. Returns -1 when memory runs out. */
int spanning_count(int L, const int *order);

/* The value at x = 0 of the least-squares line through (x[i], y[i]) with standard errors sigma[i]. */
double line_at_zero(int count, const double *x, const double *y, const double *sigma);

#endif
