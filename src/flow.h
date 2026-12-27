/* Maximum flow and minimum cut on a directed graph whose weights are capacities.
 * Theory: docs/theory/02-max-flow.md. */
#ifndef FLOW_H
#define FLOW_H

#include "paths.h"

/* The value of a maximum flow from s to t, by shortest augmenting paths (Edmonds-Karp). flow[e] is
 * the flow on edge e and side[v] is 1 for the vertices reachable from s in the residual network, the
 * source side of a minimum cut. Returns -1 on a negative capacity, a bad vertex or when memory runs
 * out. */
double max_flow(const Graph *g, int s, int t, double *flow, int *side);

/* The sum of the capacities of the edges from side[v] != 0 to side[v] == 0. */
double cut_capacity(const Graph *g, const int *side);

#endif
