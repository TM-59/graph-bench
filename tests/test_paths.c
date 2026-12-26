/* Shortest paths against theory: docs/theory/01-shortest-paths.md (S01-S03).
 * The reference distances come from the Floyd-Warshall algorithm and a breadth-first search written
 * out here again, independently of src/paths.c, so a wrong relaxation there cannot pass. */
#include "../src/paths.h"
#include "check.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXN 64

static double D[MAXN][MAXN];
static uint64_t state = 0x9e3779b97f4a7c15u;

/* splitmix64, for the sizes, sources and potentials of the test graphs. */
static uint64_t next(void)
{
    uint64_t z = (state += 0x9e3779b97f4a7c15u);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9u;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebu;
    return z ^ (z >> 31);
}

static double uniform(void)
{
    return (double)(next() >> 11) / 9007199254740992.0;
}

/* The larger of m and d, and NaN when either is NaN (fmax would drop it and let a NaN pass). */
static double worse(double m, double d)
{
    return (isnan(m) || isnan(d)) ? NAN : (d <= m ? m : d);
}

/* worse keeps a NaN held in either argument, so an error seeded with NaN for a refused call stays
 * NaN after finite values are folded in. */
static void test_worse_keeps_nan(void)
{
    CHECK(isnan(worse(NAN, 1.0)));
    CHECK(isnan(worse(1.0, NAN)));
    CHECK(worse(1.0, 2.0) == 2.0);
    CHECK(worse(2.0, 1.0) == 2.0);
}

/* All-pairs distances in D; D[v][v] < 0 exactly when v lies on a negative cycle. */
static void floyd_warshall(const Graph *g)
{
    for (int i = 0; i < g->n; i++) {
        for (int j = 0; j < g->n; j++) {
            D[i][j] = i == j ? 0 : INFINITY;
        }
    }
    for (int e = 0; e < g->m; e++) {
        if (g->weight[e] < D[g->from[e]][g->to[e]]) {
            D[g->from[e]][g->to[e]] = g->weight[e];
        }
    }
    for (int k = 0; k < g->n; k++) {
        for (int i = 0; i < g->n; i++) {
            for (int j = 0; j < g->n; j++) {
                if (D[i][k] + D[k][j] < D[i][j]) {
                    D[i][j] = D[i][k] + D[k][j];
                }
            }
        }
    }
}

static void reachable_from(const Graph *g, int s, int *seen)
{
    int queue[MAXN], head = 0, tail = 0;
    for (int v = 0; v < g->n; v++) {
        seen[v] = 0;
    }
    seen[s] = 1;
    queue[tail++] = s;
    while (head < tail) {
        int u = queue[head++];
        for (int e = 0; e < g->m; e++) {
            if (g->from[e] == u && !seen[g->to[e]]) {
                seen[g->to[e]] = 1;
                queue[tail++] = g->to[e];
            }
        }
    }
}

/* The weight of the edge u -> v, NaN when there is none. */
static double weight_of(const Graph *g, int u, int v)
{
    for (int e = 0; e < g->m; e++) {
        if (g->from[e] == u && g->to[e] == v) {
            return g->weight[e];
        }
    }
    return NAN;
}

/* Largest |a - b| / (1 + |b|) against row s of D; infinity when the unreachable vertices differ. */
static double distance_error(const Graph *g, const double *dist, int s, const double *shift)
{
    double err = 0;
    for (int v = 0; v < g->n; v++) {
        double want = D[s][v] + (shift ? shift[v] : 0);
        if (isinf(want) || isinf(dist[v])) {
            err = worse(err, (isinf(want) && isinf(dist[v]) && want > 0 && dist[v] > 0) ? 0 : INFINITY);
        } else {
            err = worse(err, fabs(dist[v] - want) / (1 + fabs(want)));
        }
    }
    return err;
}

/* The i-th graph of S01: n in 2..60, m up to 3n, weights in [0, 10], one edge in ten of weight 0. */
static int s01_graph(Graph *g, int i)
{
    int n = 2 + (int)(next() % 59), m = (int)(next() % (uint64_t)(3 * n + 1));
    if (graph_random(g, n, m, 0, 10, 1000 + (uint64_t)i) != 0) {
        return -1;
    }
    for (int e = 0; e < g->m; e += 10) {
        g->weight[e] = 0;
    }
    return (int)(next() % (uint64_t)n);
}

/* S01: Dijkstra and Bellman-Ford both equal Floyd-Warshall on non-negative weights. */
static void test_dijkstra_matches_bellman_ford(void)
{
    double dist_d[MAXN], dist_b[MAXN], err_d = 0, err_b = 0;
    int pred[MAXN], bad = 0, reached = 0;
    state = 1;
    for (int i = 0; i < 200; i++) {
        Graph g;
        int s = s01_graph(&g, i), rounds;
        if (s < 0 || dijkstra(&g, s, dist_d, pred) != 0 ||
            bellman_ford(&g, s, dist_b, pred, &rounds) != 0) {
            bad++;
        }
        floyd_warshall(&g);
        err_d = worse(err_d, distance_error(&g, dist_d, s, NULL));
        err_b = worse(err_b, distance_error(&g, dist_b, s, NULL));
        for (int v = 0; v < g.n; v++) {
            reached += isfinite(D[s][v]) && v != s;
        }
        graph_free(&g);
    }
    printf("  %d reachable vertices compared\n", reached);
    CHECK(bad == 0);
    CHECK(reached > 1000);
    CHECK_LE(err_d, 1e-9);
    CHECK_LE(err_b, 1e-9);
}

/* S01: the Bellman equations hold and every prefix of a shortest path is a shortest path. */
static void test_optimal_substructure(void)
{
    double dist[MAXN];
    int pred[MAXN], path[MAXN], violations = 0, prefixes = 0;
    state = 1;
    for (int i = 0; i < 200; i++) {
        Graph g;
        int s = s01_graph(&g, i);
        if (s < 0 || dijkstra(&g, s, dist, pred) != 0) {
            violations++;
            graph_free(&g);
            continue;
        }
        if (!(dist[s] == 0)) {
            violations++;
        }
        for (int e = 0; e < g.m; e++) {
            double du = dist[g.from[e]], dv = dist[g.to[e]];
            if (isfinite(du) && !(dv <= du + g.weight[e] + 1e-9 * (1 + fabs(dv)))) {
                violations++;
            }
        }
        for (int v = 0; v < g.n; v++) {
            if (!isfinite(dist[v])) {
                continue;
            }
            int k = shortest_path(pred, s, v, path, MAXN);
            if (k < 1 || path[0] != s || path[k - 1] != v) {
                violations++;
                continue;
            }
            double prefix = 0;
            for (int j = 1; j < k; j++) {
                prefix += weight_of(&g, path[j - 1], path[j]);
                if (!(fabs(prefix - dist[path[j]]) <= 1e-9 * (1 + fabs(dist[path[j]])))) {
                    violations++;
                }
                prefixes++;
            }
        }
        graph_free(&g);
    }
    printf("  %d prefixes checked, %d violations\n", prefixes, violations);
    CHECK(prefixes > 1000);
    CHECK(violations == 0);
}

/* S02: potential-shifted weights are often negative but leave every cycle unchanged. */
static void test_bellman_ford_negative_weights(void)
{
    double phi[MAXN], d[MAXN], dist_b[MAXN], dist_p[MAXN], back[MAXN];
    int pred[MAXN], bad = 0, negative = 0, refused = 0, over = 0;
    double err_fw = 0, err_shift = 0, err_pass = 0;
    state = 2;
    for (int i = 0; i < 200; i++) {
        Graph g, h;
        int n = 2 + (int)(next() % 59), m = (int)(next() % (uint64_t)(3 * n + 1));
        int s = (int)(next() % (uint64_t)n), rounds = -1;
        if (graph_random(&g, n, m, 0, 10, 5000 + (uint64_t)i) != 0 ||
            graph_random(&h, n, m, 0, 10, 5000 + (uint64_t)i) != 0) {
            bad++;
            continue;
        }
        for (int v = 0; v < n; v++) {
            phi[v] = 20 * uniform();
        }
        int has_negative = 0;
        for (int e = 0; e < h.m; e++) {
            h.weight[e] += phi[h.from[e]] - phi[h.to[e]];
            has_negative |= h.weight[e] < 0;
        }
        negative += has_negative;
        if (dijkstra(&g, s, d, pred) != 0 || bellman_ford(&h, s, dist_b, pred, &rounds) != 0) {
            bad++;
        }
        if (has_negative && dijkstra(&h, s, back, pred) == -1) {
            refused++;
        }
        if (!(rounds >= 0 && rounds <= n - 1)) {
            over++;
        }
        relax_passes(&h, s, n - 1, dist_p);
        floyd_warshall(&h);
        err_fw = worse(err_fw, distance_error(&h, dist_b, s, NULL));
        err_pass = worse(err_pass, distance_error(&h, dist_p, s, NULL));
        /* delta_h(s, v) = delta_g(s, v) + phi(s) - phi(v): Bellman-Ford on h against Dijkstra on g. */
        for (int v = 0; v < n; v++) {
            double want = d[v] + phi[s] - phi[v];
            if (isinf(d[v]) || isinf(dist_b[v])) {
                err_shift = worse(err_shift, (isinf(d[v]) && isinf(dist_b[v])) ? 0 : INFINITY);
            } else {
                err_shift = worse(err_shift, fabs(dist_b[v] - want) / (1 + fabs(want)));
            }
        }
        graph_free(&g);
        graph_free(&h);
    }
    printf("  %d of 200 graphs have a negative weight, Dijkstra refused %d\n", negative, refused);
    CHECK(bad == 0);
    CHECK(negative > 150 && refused == negative);
    CHECK(over == 0);
    CHECK_LE(err_fw, 1e-9);
    CHECK_LE(err_shift, 1e-9);
    CHECK_LE(err_pass, 1e-9);
}

/* S02: the path 0 -> 1 -> ... -> 49 needs 49 rounds in reverse order and 1 in order. */
static void test_bellman_ford_rounds_bound_is_tight(void)
{
    enum { N = 50 };
    double dist[N];
    int pred[N], reverse_rounds = -1, forward_rounds = -1, exact = 1;
    Graph r, f;
    graph_init(&r, N, N);
    graph_init(&f, N, N);
    for (int i = N - 2; i >= 0; i--) {
        graph_add_edge(&r, i, i + 1, 1.0);
    }
    for (int i = 0; i < N - 1; i++) {
        graph_add_edge(&f, i, i + 1, 1.0);
    }
    int flag_r = bellman_ford(&r, 0, dist, pred, &reverse_rounds);
    for (int v = 0; v < N; v++) {
        exact &= dist[v] == v;
    }
    int flag_f = bellman_ford(&f, 0, dist, pred, &forward_rounds);
    printf("  rounds: %d in reverse order, %d in order\n", reverse_rounds, forward_rounds);
    CHECK(flag_r == 0 && flag_f == 0 && exact);
    CHECK(reverse_rounds == N - 1);
    CHECK(forward_rounds == 1);
    graph_free(&r);
    graph_free(&f);
}

static double cycle_weight(const Graph *g, const int *cycle, int k)
{
    double w = 0;
    for (int j = 0; j < k; j++) {
        w += weight_of(g, cycle[j], cycle[(j + 1) % k]);
    }
    return w;
}

/* S03: the flag of Bellman-Ford against the negative diagonal of Floyd-Warshall. */
static void test_negative_cycle_detection(void)
{
    double dist[MAXN], late[MAXN];
    int pred[MAXN], seen[MAXN], cycle[MAXN], agree = 0, flagged = 0, clear = 0, cycles_ok = 0;
    int keeps_falling = 0;
    state = 3;
    for (int i = 0; i < 300; i++) {
        Graph g;
        int n = 2 + (int)(next() % 39), m = n + (int)(next() % (uint64_t)(2 * n + 1));
        int s = (int)(next() % (uint64_t)n);
        if (graph_random(&g, n, m, -(double)(i % 10), 10, 9000 + (uint64_t)i) != 0) {
            continue;
        }
        floyd_warshall(&g);
        reachable_from(&g, s, seen);
        int expect = 0;
        for (int v = 0; v < n; v++) {
            expect |= seen[v] && D[v][v] < 0;
        }
        int flag = bellman_ford(&g, s, dist, pred, NULL);
        agree += (flag == 1) == expect && (flag == 0 || flag == 1);
        if (expect) {
            flagged++;
            int k = negative_cycle(&g, s, cycle, MAXN);
            cycles_ok += k > 1 && cycle_weight(&g, cycle, k) < 0;
            relax_passes(&g, s, n, dist);
            relax_passes(&g, s, 2 * n, late);
            /* Every k rounds take each vertex of the cycle once more around it, so n more rounds
             * (n >= k) lower its distance by at least the cycle weight. */
            int falls = k > 1;
            for (int j = 0; j < k; j++) {
                falls &= late[cycle[j]] < dist[cycle[j]];
            }
            keeps_falling += falls;
        } else {
            clear++;
        }
        graph_free(&g);
    }
    printf("  %d graphs with a reachable negative cycle, %d without\n", flagged, clear);
    CHECK(agree == 300);
    CHECK(flagged >= 30 && clear >= 30);
    CHECK(flagged > 0 && cycles_ok == flagged);
    CHECK(flagged > 0 && keeps_falling == flagged);

    /* Planted: a cycle of weight -1 unreachable from 0, a reachable cycle of weight 0, a reachable
     * cycle of weight -1. */
    Graph u, z, r;
    graph_init(&u, 5, 4);
    graph_add_edge(&u, 0, 1, 1);
    graph_add_edge(&u, 2, 3, -1);
    graph_add_edge(&u, 3, 4, -1);
    graph_add_edge(&u, 4, 2, 1);
    graph_init(&z, 3, 3);
    graph_add_edge(&z, 0, 1, 1);
    graph_add_edge(&z, 1, 2, 1);
    graph_add_edge(&z, 2, 1, -1);
    graph_init(&r, 3, 3);
    graph_add_edge(&r, 0, 1, 1);
    graph_add_edge(&r, 1, 2, 1);
    graph_add_edge(&r, 2, 1, -2.5);
    int fu = bellman_ford(&u, 0, dist, pred, NULL);
    int unreachable_ok = fu == 0 && dist[1] == 1 && isinf(dist[2]);
    int fz = bellman_ford(&z, 0, dist, pred, NULL);
    int zero_ok = fz == 0 && dist[1] == 1 && dist[2] == 2;
    int fr = bellman_ford(&r, 0, dist, pred, NULL);
    int k = negative_cycle(&r, 0, cycle, MAXN);
    CHECK(unreachable_ok);
    CHECK(zero_ok);
    CHECK(fr == 1 && k == 2 && cycle_weight(&r, cycle, k) == -1.5);
    graph_free(&u);
    graph_free(&z);
    graph_free(&r);
}

int main(void)
{
    RUN(test_dijkstra_matches_bellman_ford);
    RUN(test_optimal_substructure);
    RUN(test_bellman_ford_negative_weights);
    RUN(test_bellman_ford_rounds_bound_is_tight);
    RUN(test_negative_cycle_detection);
    RUN(test_worse_keeps_nan);
    CHECK_DONE();
}
