/* Site percolation with a union-find forest: docs/theory/06-percolation.md. */
#include "percolation.h"

#include <limits.h>
#include <stdlib.h>

/* splitmix64 */
static uint64_t next(uint64_t *state)
{
    uint64_t z = (*state += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

void site_order(int L, uint64_t *state, int *order)
{
    int sites = L * L;
    for (int i = 0; i < sites; i++) {
        order[i] = i;
    }
    for (int i = sites - 1; i > 0; i--) {
        int j = (int)(next(state) % (uint64_t)(i + 1)), t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
}

/* The root of i; every other node on the way is hung one level higher. */
static int root(int *parent, int i)
{
    while (parent[i] >= 0) {
        if (parent[parent[i]] >= 0) {
            parent[i] = parent[parent[i]];
        }
        i = parent[i];
    }
    return i;
}

/* Merges the clusters of i and j, the smaller below the larger, unless j is not occupied. A root
 * holds minus the size of its cluster. */
static void merge(int *parent, int i, int j)
{
    if (parent[j] == INT_MIN) {
        return;
    }
    i = root(parent, i);
    j = root(parent, j);
    if (i != j) {
        int big = parent[i] <= parent[j] ? i : j, small = i + j - big;
        parent[big] += parent[small];
        parent[small] = big;
    }
}

int spanning_count(int L, const int *order)
{
    int sites = L * L, top = sites, bottom = sites + 1, k = 0;
    int *parent = malloc(((size_t)sites + 2) * sizeof *parent);
    if (!parent) {
        return -1;
    }
    for (int i = 0; i < sites; i++) {
        parent[i] = INT_MIN; /* not occupied yet */
    }
    parent[top] = parent[bottom] = -1;
    while (root(parent, top) != root(parent, bottom)) {
        int s = order[k++], row = s / L, col = s % L;
        parent[s] = -1;
        merge(parent, s, row > 0 ? s - L : top);
        merge(parent, s, row < L - 1 ? s + L : bottom);
        if (col > 0) {
            merge(parent, s, s - 1);
        }
        if (col < L - 1) {
            merge(parent, s, s + 1);
        }
    }
    free(parent);
    return k;
}

double line_at_zero(int count, const double *x, const double *y, const double *sigma)
{
    double w = 0, wx = 0, wy = 0, wxx = 0, wxy = 0;
    for (int i = 0; i < count; i++) {
        double q = 1 / (sigma[i] * sigma[i]);
        w += q;
        wx += q * x[i];
        wy += q * y[i];
        wxx += q * x[i] * x[i];
        wxy += q * x[i] * y[i];
    }
    return (wxx * wy - wx * wxy) / (w * wxx - wx * wx);
}
