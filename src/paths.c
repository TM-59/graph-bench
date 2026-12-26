/* Stubs: the model is not written yet, so every check against theory fails. */
#include "paths.h"

#include <math.h>
#include <stdlib.h>

int graph_init(Graph *g, int n, int capacity)
{
    g->n = n;
    g->m = 0;
    g->cap = capacity;
    g->from = calloc((size_t)(capacity > 0 ? capacity : 1), sizeof *g->from);
    g->to = calloc((size_t)(capacity > 0 ? capacity : 1), sizeof *g->to);
    g->weight = calloc((size_t)(capacity > 0 ? capacity : 1), sizeof *g->weight);
    return (g->from && g->to && g->weight) ? 0 : -1;
}

void graph_free(Graph *g)
{
    free(g->from);
    free(g->to);
    free(g->weight);
    g->from = g->to = NULL;
    g->weight = NULL;
    g->m = g->cap = 0;
}

int graph_add_edge(Graph *g, int from, int to, double weight)
{
    if (g->m >= g->cap || from < 0 || to < 0 || from >= g->n || to >= g->n) {
        return -1;
    }
    g->from[g->m] = from;
    g->to[g->m] = to;
    g->weight[g->m++] = weight;
    return 0;
}

int graph_random(Graph *g, int n, int m, double wmin, double wmax, uint64_t seed)
{
    (void)wmin;
    (void)wmax;
    (void)seed;
    return graph_init(g, n, m);
}

static void fill(const Graph *g, double *dist, int *pred)
{
    for (int v = 0; v < g->n; v++) {
        dist[v] = NAN;
        if (pred) {
            pred[v] = -2;
        }
    }
}

int dijkstra(const Graph *g, int source, double *dist, int *pred)
{
    (void)source;
    fill(g, dist, pred);
    return 0;
}

int bellman_ford(const Graph *g, int source, double *dist, int *pred, int *rounds)
{
    (void)source;
    fill(g, dist, pred);
    if (rounds) {
        *rounds = -1;
    }
    return -1;
}

int relax_passes(const Graph *g, int source, int passes, double *dist)
{
    (void)source;
    (void)passes;
    fill(g, dist, NULL);
    return -1;
}

int shortest_path(const int *pred, int source, int target, int *path, int max)
{
    (void)pred;
    (void)source;
    (void)target;
    (void)path;
    (void)max;
    return -1;
}

int negative_cycle(const Graph *g, int source, int *cycle, int max)
{
    (void)g;
    (void)source;
    (void)cycle;
    (void)max;
    return -1;
}
