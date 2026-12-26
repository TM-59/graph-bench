/* Single-source shortest paths on a weighted directed graph: Dijkstra's algorithm and Bellman-Ford
 * with negative-cycle detection. Theory: docs/theory/01-shortest-paths.md. */
#ifndef PATHS_H
#define PATHS_H

#include <stdint.h>

/* A directed graph on the vertices 0..n-1 as a list of m weighted edges from[i] -> to[i]. */
typedef struct {
    int n, m, cap;
    int *from, *to;
    double *weight;
} Graph;

/* An empty graph on n vertices with room for capacity edges. Returns 0, or -1 when memory runs out. */
int graph_init(Graph *g, int n, int capacity);

/* Releases the memory of the graph. */
void graph_free(Graph *g);

/* Appends the edge from -> to. Returns 0, or -1 when the graph is full or a vertex is out of range. */
int graph_add_edge(Graph *g, int from, int to, double weight);

/* A random graph on n vertices with m distinct edges (no self-loops, no parallel edges; m is capped
 * at n (n - 1)) and weights uniform in [wmin, wmax], from the given seed. Returns 0 or -1. */
int graph_random(Graph *g, int n, int m, double wmin, double wmax, uint64_t seed);

/* Dijkstra's algorithm from source: dist[v] = delta(source, v) (INFINITY when unreachable) and pred[v]
 * the vertex before v on a shortest path (-1 for the source and unreachable vertices). Returns 0, or -1
 * without computing anything when an edge weight is negative (or memory runs out). */
int dijkstra(const Graph *g, int source, double *dist, int *pred);

/* Bellman-Ford from source with dist and pred as for dijkstra; *rounds (when rounds is not NULL) is
 * the number of rounds that changed a distance. Returns 1 when a negative cycle is reachable from
 * source (dist is then not the shortest distance), 0 otherwise, -1 when memory runs out. */
int bellman_ford(const Graph *g, int source, double *dist, int *pred, int *rounds);

/* The tentative distances after exactly passes rounds of relaxing every edge, without stopping
 * early. Returns the number of those rounds that changed a distance. */
int relax_passes(const Graph *g, int source, int passes, double *dist);

/* The path source -> ... -> target read back from pred into path (at most max vertices). Returns its
 * number of vertices, or -1 when target is unreachable or the path does not fit. */
int shortest_path(const int *pred, int source, int target, int *path, int max);

/* When a negative cycle is reachable from source, writes its vertices in the order of its edges
 * (cycle[k-1] -> cycle[0] closes it) and returns k; returns 0 when there is none, -1 on error. */
int negative_cycle(const Graph *g, int source, int *cycle, int max);

#endif
