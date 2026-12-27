/* Ramsey numbers by complete search: docs/theory/05-ramsey.md. */
#include "ramsey.h"

typedef struct {
    int n, s, t;
    SimpleGraph red, blue, *first;
    long found;
} Search;

/* Whether the vertices of set contain k that are pairwise joined in g. */
static int has_clique(const SimpleGraph *g, uint32_t set, int k)
{
    if (k <= 0) {
        return 1;
    }
    for (int v = 0; set >> v; v++) {
        /* v is the smallest vertex of the clique; the rest lies among its later neighbours. */
        if ((set >> v & 1) && has_clique(g, (set & g->adj[v]) >> v >> 1 << v << 1, k - 1)) {
            return 1;
        }
    }
    return 0;
}

/* Joins vertex v to the vertices before it in every way that leaves the colouring good. */
static void add_vertex(Search *x, int v)
{
    if (v == x->n) {
        if (x->found++ == 0) {
            *x->first = x->red;
        }
        return;
    }
    uint32_t before = (UINT32_C(1) << v) - 1;
    for (uint32_t set = 0; set <= before; set++) {
        if (has_clique(&x->red, set, x->s - 1) || has_clique(&x->blue, before & ~set, x->t - 1)) {
            continue;
        }
        SimpleGraph red = x->red, blue = x->blue;
        for (int u = 0; u < v; u++) {
            simple_add_edge(set >> u & 1 ? &x->red : &x->blue, u, v);
        }
        add_vertex(x, v + 1);
        x->red = red;
        x->blue = blue;
    }
}

long good_colourings(int n, int s, int t, SimpleGraph *red)
{
    Search x = {n, s, t, {n, {0}}, {n, {0}}, red, 0};
    add_vertex(&x, 0);
    return x.found;
}

int one_colour_triangles(const SimpleGraph *red)
{
    int n = red->n, mixed = 0;
    for (int v = 0; v < n; v++) {
        int r = simple_degree(red, v);
        mixed += r * (n - 1 - r);
    }
    return n * (n - 1) * (n - 2) / 6 - mixed / 2;
}
