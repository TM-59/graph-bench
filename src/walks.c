/* Euler paths by Hierholzer's algorithm and Hamilton paths over the sets of vertices:
 * docs/theory/04-euler-hamilton.md. */
#include "walks.h"

#include <stdlib.h>

/* Takes the edge uv away. */
static void remove_edge(SimpleGraph *g, int u, int v)
{
    g->adj[u] &= ~(UINT32_C(1) << v);
    g->adj[v] &= ~(UINT32_C(1) << u);
}

int euler_path(const SimpleGraph *g, int *walk)
{
    SimpleGraph left = *g;
    int stack[EULER_MAX], depth = 0, length = 0, edges = 0, start = 0;
    for (int v = g->n - 1; v >= 0; v--) {
        int d = simple_degree(g, v);
        edges += d;
        /* An odd vertex if there is one, otherwise any vertex with an edge. */
        if (d % 2 == 1 || (d > 0 && simple_degree(g, start) % 2 == 0)) {
            start = v;
        }
    }
    edges /= 2;
    stack[depth++] = start;
    while (depth > 0) {
        int v = stack[depth - 1], u = 0;
        if (left.adj[v] == 0) {
            walk[length++] = v;
            depth--;
            continue;
        }
        while (!simple_has_edge(&left, v, u)) {
            u++;
        }
        remove_edge(&left, u, v);
        stack[depth++] = u;
    }
    if (length != edges + 1) {
        return 0;
    }
    /* With too many odd vertices the pieces do not join up: walk it again, removing the edges. */
    left = *g;
    for (int i = 0; i + 1 < length; i++) {
        if (!simple_has_edge(&left, walk[i], walk[i + 1])) {
            return 0;
        }
        remove_edge(&left, walk[i], walk[i + 1]);
    }
    return length;
}

int hamilton_path(const SimpleGraph *g, int cycle, int *order)
{
    if (g->n < 1 || g->n > 20 || (cycle && g->n < 3)) {
        return 0;
    }
    uint32_t all = (UINT32_C(1) << g->n) - 1, ends = 0;
    /* last[set]: the vertices at which a path through exactly this set can end. */
    uint32_t *last = calloc((size_t)all + 1, sizeof *last);
    if (!last) {
        return 0;
    }
    for (int v = 0; v < (cycle ? 1 : g->n); v++) {
        last[UINT32_C(1) << v] = UINT32_C(1) << v;
    }
    for (uint32_t set = 1; set <= all; set++) {
        for (int v = 0; last[set] && v < g->n; v++) {
            if (!(set >> v & 1) && (last[set] & g->adj[v])) {
                last[set | UINT32_C(1) << v] |= UINT32_C(1) << v;
            }
        }
    }
    ends = cycle ? last[all] & g->adj[0] : last[all];
    for (uint32_t set = all, i = (uint32_t)g->n; ends && i-- > 0;) {
        int v = 0;
        while (!(ends >> v & 1)) {
            v++;
        }
        order[i] = v;
        set ^= UINT32_C(1) << v;
        ends = i ? last[set] & g->adj[v] : 1;
    }
    free(last);
    return ends != 0;
}
