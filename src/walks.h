/* Walks through every edge and paths through every vertex of small graphs.
 * Theory: docs/theory/04-euler-hamilton.md. */
#ifndef WALKS_H
#define WALKS_H

#include "simple.h"

/* The most vertices an Euler path can list: one more than the edges of the largest graph. */
enum { EULER_MAX = SIMPLE_MAX * (SIMPLE_MAX - 1) / 2 + 1 };

/* Hierholzer's algorithm. Writes a walk that uses every edge once and returns its number of
 * vertices, or 0 when the algorithm does not produce one. */
int euler_path(const SimpleGraph *g, int *walk);

/* Writes a path through every vertex, closed by an edge when cycle != 0, and returns 1; returns 0
 * when there is none, when n > 20 or when memory runs out. */
int hamilton_path(const SimpleGraph *g, int cycle, int *order);

#endif
