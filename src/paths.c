/* Single-source shortest paths: docs/theory/01-shortest-paths.md. */
#include "paths.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

int graph_init(Graph *g, int n, int capacity)
{
    size_t c = (size_t)(capacity > 0 ? capacity : 1);
    g->n = n;
    g->m = 0;
    g->cap = capacity;
    g->from = malloc(c * sizeof *g->from);
    g->to = malloc(c * sizeof *g->to);
    g->weight = malloc(c * sizeof *g->weight);
    if (!g->from || !g->to || !g->weight) {
        graph_free(g);
        return -1;
    }
    return 0;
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

/* splitmix64. */
static uint64_t mix(uint64_t *s)
{
    uint64_t z = (*s += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

int graph_random(Graph *g, int n, int m, double wmin, double wmax, uint64_t seed)
{
    long most = (long)n * (n - 1);
    if (m > most) {
        m = (int)most;
    }
    if (m < 0) {
        m = 0;
    }
    if (graph_init(g, n, m) != 0) {
        return -1;
    }
    unsigned char *used = calloc((size_t)n * (size_t)n, 1);
    if (!used) {
        graph_free(g);
        return -1;
    }
    uint64_t s = seed;
    while (g->m < m) {
        int u = (int)(mix(&s) % (uint64_t)n), v = (int)(mix(&s) % (uint64_t)n);
        if (u == v || used[(size_t)u * n + v]) {
            continue;
        }
        used[(size_t)u * n + v] = 1;
        double t = (double)(mix(&s) >> 11) / 9007199254740992.0;
        graph_add_edge(g, u, v, wmin + (wmax - wmin) * t);
    }
    free(used);
    return 0;
}

/* The edges grouped by tail (compressed rows): the edges out of u are order[start[u] .. start[u+1]). */
static int out_edges(const Graph *g, int **start, int **order)
{
    *start = calloc((size_t)g->n + 1, sizeof **start);
    *order = malloc((size_t)(g->m > 0 ? g->m : 1) * sizeof **order);
    if (!*start || !*order) {
        free(*start);
        free(*order);
        return -1;
    }
    for (int e = 0; e < g->m; e++) {
        (*start)[g->from[e] + 1]++;
    }
    for (int u = 0; u < g->n; u++) {
        (*start)[u + 1] += (*start)[u];
    }
    int *fill = malloc((size_t)g->n * sizeof *fill);
    if (!fill) {
        free(*start);
        free(*order);
        return -1;
    }
    memcpy(fill, *start, (size_t)g->n * sizeof *fill);
    for (int e = 0; e < g->m; e++) {
        (*order)[fill[g->from[e]]++] = e;
    }
    free(fill);
    return 0;
}

typedef struct {
    double key;
    int vertex;
} Entry;

static void heap_push(Entry *h, int *size, double key, int vertex)
{
    int i = (*size)++;
    while (i > 0 && h[(i - 1) / 2].key > key) {
        h[i] = h[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    h[i].key = key;
    h[i].vertex = vertex;
}

static Entry heap_pop(Entry *h, int *size)
{
    Entry top = h[0], last = h[--(*size)];
    int i = 0;
    for (;;) {
        int c = 2 * i + 1;
        if (c >= *size) {
            break;
        }
        if (c + 1 < *size && h[c + 1].key < h[c].key) {
            c++;
        }
        if (h[c].key >= last.key) {
            break;
        }
        h[i] = h[c];
        i = c;
    }
    h[i] = last;
    return top;
}

int dijkstra(const Graph *g, int source, double *dist, int *pred)
{
    for (int e = 0; e < g->m; e++) {
        if (g->weight[e] < 0) {
            return -1;
        }
    }
    int *start, *order;
    if (out_edges(g, &start, &order) != 0) {
        return -1;
    }
    /* A vertex is pushed at most once per edge into it, plus the source. */
    Entry *heap = malloc((size_t)(g->m + 1) * sizeof *heap);
    char *done = calloc((size_t)g->n, 1);
    if (!heap || !done) {
        free(start);
        free(order);
        free(heap);
        free(done);
        return -1;
    }
    for (int v = 0; v < g->n; v++) {
        dist[v] = INFINITY;
        pred[v] = -1;
    }
    int size = 0;
    dist[source] = 0;
    heap_push(heap, &size, 0, source);
    while (size > 0) {
        Entry top = heap_pop(heap, &size);
        int u = top.vertex;
        if (done[u] || top.key > dist[u]) {
            continue; /* a stale entry */
        }
        done[u] = 1;
        for (int i = start[u]; i < start[u + 1]; i++) {
            int e = order[i], v = g->to[e];
            double d = dist[u] + g->weight[e];
            if (d < dist[v]) {
                dist[v] = d;
                pred[v] = u;
                heap_push(heap, &size, d, v);
            }
        }
    }
    free(start);
    free(order);
    free(heap);
    free(done);
    return 0;
}

/* One round: relax every edge in the stored order; returns the last vertex whose distance fell, or -1. */
static int relax_round(const Graph *g, double *dist, int *pred)
{
    int changed = -1;
    for (int e = 0; e < g->m; e++) {
        int u = g->from[e], v = g->to[e];
        double d = dist[u] + g->weight[e];
        if (d < dist[v]) {
            dist[v] = d;
            if (pred) {
                pred[v] = u;
            }
            changed = v;
        }
    }
    return changed;
}

static void start_distances(const Graph *g, int source, double *dist, int *pred)
{
    for (int v = 0; v < g->n; v++) {
        dist[v] = INFINITY;
        if (pred) {
            pred[v] = -1;
        }
    }
    dist[source] = 0;
}

int bellman_ford(const Graph *g, int source, double *dist, int *pred, int *rounds)
{
    start_distances(g, source, dist, pred);
    int changing = 0;
    /* Rounds 1..n-1 settle every distance when no negative cycle is reachable; round n tells. */
    for (int round = 1; round <= g->n; round++) {
        if (relax_round(g, dist, pred) < 0) {
            break;
        }
        if (round == g->n) {
            if (rounds) {
                *rounds = changing;
            }
            return 1;
        }
        changing++;
    }
    if (rounds) {
        *rounds = changing;
    }
    return 0;
}

int relax_passes(const Graph *g, int source, int passes, double *dist)
{
    start_distances(g, source, dist, NULL);
    int changing = 0;
    for (int k = 0; k < passes; k++) {
        changing += relax_round(g, dist, NULL) >= 0;
    }
    return changing;
}

int shortest_path(const int *pred, int source, int target, int *path, int max)
{
    int k = 0;
    for (int v = target; v != -1; v = pred[v]) {
        if (k >= max) {
            return -1;
        }
        path[k++] = v;
        if (v == source) {
            break;
        }
    }
    if (k == 0 || path[k - 1] != source) {
        return -1;
    }
    for (int i = 0; i < k / 2; i++) {
        int t = path[i];
        path[i] = path[k - 1 - i];
        path[k - 1 - i] = t;
    }
    return k;
}

int negative_cycle(const Graph *g, int source, int *cycle, int max)
{
    double *dist = malloc((size_t)g->n * sizeof *dist);
    int *pred = malloc((size_t)g->n * sizeof *pred);
    if (!dist || !pred) {
        free(dist);
        free(pred);
        return -1;
    }
    start_distances(g, source, dist, pred);
    int v = -1;
    for (int round = 1; round <= g->n; round++) {
        v = relax_round(g, dist, pred);
        if (v < 0) {
            break;
        }
    }
    int k = 0;
    if (v >= 0) {
        /* v fell in round n: n steps back along the predecessors land on the cycle. */
        for (int i = 0; i < g->n; i++) {
            v = pred[v];
        }
        int u = v;
        do {
            if (k >= max) {
                k = -1;
                break;
            }
            cycle[k++] = u;
            u = pred[u];
        } while (u != v);
        /* The predecessors run against the edges: reverse to the order of the edges. */
        for (int i = 0; k > 0 && i < k / 2; i++) {
            int t = cycle[i];
            cycle[i] = cycle[k - 1 - i];
            cycle[k - 1 - i] = t;
        }
    }
    free(dist);
    free(pred);
    return k;
}
