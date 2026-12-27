/* Simple undirected graphs as neighbour masks. */
#include "simple.h"

void simple_add_edge(SimpleGraph *g, int u, int v)
{
    if (u != v) {
        g->adj[u] |= UINT32_C(1) << v;
        g->adj[v] |= UINT32_C(1) << u;
    }
}

int simple_has_edge(const SimpleGraph *g, int u, int v)
{
    return (int)(g->adj[u] >> v & 1);
}

int simple_degree(const SimpleGraph *g, int v)
{
    int d = 0;
    for (uint32_t m = g->adj[v]; m; m &= m - 1) {
        d++;
    }
    return d;
}

int simple_connected(const SimpleGraph *g)
{
    uint32_t seen = 1, before = 0;
    while (seen != before) {
        before = seen;
        for (int v = 0; v < g->n; v++) {
            if (seen >> v & 1) {
                seen |= g->adj[v];
            }
        }
    }
    return seen == UINT32_MAX >> (SIMPLE_MAX - g->n);
}

SimpleGraph simple_from_code(int n, uint32_t code)
{
    SimpleGraph g = {n, {0}};
    for (int v = 1; v < n; v++) {
        for (int u = 0; u < v; u++, code >>= 1) {
            if (code & 1) {
                simple_add_edge(&g, u, v);
            }
        }
    }
    return g;
}

/* splitmix64 */
static uint64_t next(uint64_t *state)
{
    uint64_t z = (*state += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

SimpleGraph simple_random(int n, double p, uint64_t seed)
{
    SimpleGraph g = {n, {0}};
    for (int v = 1; v < n; v++) {
        for (int u = 0; u < v; u++) {
            if ((double)(next(&seed) >> 11) / 9007199254740992.0 < p) {
                simple_add_edge(&g, u, v);
            }
        }
    }
    return g;
}
