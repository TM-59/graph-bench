/* Maximum flow by shortest augmenting paths: docs/theory/02-max-flow.md. */
#include "flow.h"

#include <math.h>
#include <stdlib.h>

/* The residual network: arc 2e is edge e with what is left of its capacity, arc 2e + 1 the way back
 * with the flow that can be undone. The arcs that leave v are arc[first[v]] .. arc[first[v + 1] - 1]. */
typedef struct {
    double *left;
    int *first, *arc, *queue, *via;
} Residual;

static int tail(const Graph *g, int a)
{
    return a % 2 ? g->to[a / 2] : g->from[a / 2];
}

static int head(const Graph *g, int a)
{
    return a % 2 ? g->from[a / 2] : g->to[a / 2];
}

static void release(Residual *r)
{
    free(r->left);
    free(r->first);
    free(r->arc);
    free(r->queue);
    free(r->via);
}

static int build(Residual *r, const Graph *g)
{
    size_t n = (size_t)g->n, arcs = 2 * (size_t)g->m;
    r->left = malloc((arcs + 1) * sizeof *r->left);
    r->first = calloc(n + 2, sizeof *r->first);
    r->arc = malloc((arcs + 1) * sizeof *r->arc);
    r->queue = malloc(n * sizeof *r->queue);
    r->via = malloc(n * sizeof *r->via);
    if (!r->left || !r->first || !r->arc || !r->queue || !r->via) {
        return -1;
    }
    /* Counting sort of the arcs by their tail; first is shifted by one place while filling. */
    for (int a = 0; a < 2 * g->m; a++) {
        r->left[a] = a % 2 ? 0 : g->weight[a / 2];
        r->first[tail(g, a) + 2]++;
    }
    for (int v = 0; v < g->n; v++) {
        r->first[v + 2] += r->first[v + 1];
    }
    for (int a = 0; a < 2 * g->m; a++) {
        r->arc[r->first[tail(g, a) + 1]++] = a;
    }
    return 0;
}

/* Breadth-first search from s: marks the reached vertices in side and the arc into each in via. */
static void search(Residual *r, const Graph *g, int s, int *side)
{
    int begin = 0, end = 0;
    for (int v = 0; v < g->n; v++) {
        side[v] = 0;
    }
    side[s] = 1;
    r->queue[end++] = s;
    while (begin < end) {
        int u = r->queue[begin++];
        for (int i = r->first[u]; i < r->first[u + 1]; i++) {
            int a = r->arc[i], v = head(g, a);
            if (!side[v] && r->left[a] > 0) {
                side[v] = 1;
                r->via[v] = a;
                r->queue[end++] = v;
            }
        }
    }
}

double max_flow(const Graph *g, int s, int t, double *flow, int *side)
{
    if (s < 0 || t < 0 || s >= g->n || t >= g->n || s == t) {
        return -1;
    }
    for (int e = 0; e < g->m; e++) {
        if (!(g->weight[e] >= 0) || isinf(g->weight[e])) {
            return -1;
        }
    }
    Residual r;
    double value = 0;
    if (build(&r, g) != 0) {
        release(&r);
        return -1;
    }
    for (search(&r, g, s, side); side[t]; search(&r, g, s, side)) {
        double step = INFINITY;
        for (int v = t; v != s; v = tail(g, r.via[v])) {
            step = fmin(step, r.left[r.via[v]]);
        }
        for (int v = t; v != s; v = tail(g, r.via[v])) {
            r.left[r.via[v]] -= step; /* exactly 0 on the narrowest arc */
            r.left[r.via[v] ^ 1] += step;
        }
        value += step;
    }
    for (int e = 0; e < g->m; e++) {
        flow[e] = r.left[2 * e + 1];
    }
    release(&r);
    return value;
}

double cut_capacity(const Graph *g, const int *side)
{
    double sum = 0;
    for (int e = 0; e < g->m; e++) {
        if (side[g->from[e]] && !side[g->to[e]]) {
            sum += g->weight[e];
        }
    }
    return sum;
}
