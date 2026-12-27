/* Two-colourings of the edges of complete graphs, given by the graph of the red edges.
 * Theory: docs/theory/05-ramsey.md. */
#ifndef RAMSEY_H
#define RAMSEY_H

#include "simple.h"

/* The number of colourings of K_n without a red K_s and without a blue K_t, by complete search; the
 * first one is written to red when there is any. */
long good_colourings(int n, int s, int t, SimpleGraph *red);

/* Goodman's formula for the number of triangles whose three edges have the same colour. */
int one_colour_triangles(const SimpleGraph *red);

#endif
