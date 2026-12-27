/* Maximum flow against the minimum cut: docs/theory/02-max-flow.md (S04).
 * The minimum cut is found here by going through every set of vertices, independently of
 * src/flow.c. */
#include "../src/flow.h"
#include "check.h"

#include <math.h>
#include <stdlib.h>

enum { MAXN = 10, MAXM = 40 };

/* Capacity of the edges that leave the set given by the bits of mask. */
static double cut_of(const Graph *g, unsigned mask)
{
    double sum = 0;
    for (int e = 0; e < g->m; e++) {
        if ((mask >> g->from[e] & 1) && !(mask >> g->to[e] & 1)) {
            sum += g->weight[e];
        }
    }
    return sum;
}

/* The smallest capacity over the 2^(n-2) cuts that separate vertex 0 from vertex n - 1. */
static double minimum_cut(const Graph *g)
{
    double best = INFINITY;
    for (unsigned mask = 1; mask < 1u << (g->n - 1); mask += 2) {
        best = fmin(best, cut_of(g, mask));
    }
    return best;
}

/* The i-th network: 2 to 10 vertices, up to 4n edges, capacities in [0, 12], rounded when integer. */
static int network(Graph *g, int i, int integer)
{
    int n = 2 + i % (MAXN - 1), full = n * (n - 1), m = 1 + i * 7 % (4 * n);
    if (graph_random(g, n, m < full ? m : full, 0, 12, 500 + (uint64_t)i) != 0) {
        return -1;
    }
    for (int e = 0; integer && e < g->m; e++) {
        g->weight[e] = floor(g->weight[e]);
    }
    return 0;
}

/* S04: value = minimum over all cuts = capacity of the returned cut, exactly on integers. */
static void test_flow_equals_minimum_cut(void)
{
    int bad = 0, positive = 0;
    for (int i = 0; i < 300; i++) {
        Graph g;
        double flow[MAXM], value;
        int side[MAXN];
        if (network(&g, i, 1) != 0) {
            bad++;
            continue;
        }
        value = max_flow(&g, 0, g.n - 1, flow, side);
        bad += !(value == minimum_cut(&g) && value == cut_capacity(&g, side) && side[0] &&
                 !side[g.n - 1]);
        positive += value > 0;
        graph_free(&g);
    }
    printf("  %d of 300 networks carry a positive flow\n", positive);
    CHECK(positive >= 150);
    CHECK(bad == 0);
}

/* S04: capacities, conservation, integrality, and full and empty edges across the cut. */
static void test_flow_is_feasible(void)
{
    int bad = 0;
    for (int i = 0; i < 300; i++) {
        Graph g;
        double flow[MAXM], net[MAXN] = {0}, value;
        int side[MAXN];
        if (network(&g, i, 1) != 0) {
            bad++;
            continue;
        }
        value = max_flow(&g, 0, g.n - 1, flow, side);
        for (int e = 0; e < g.m; e++) {
            int u = g.from[e], v = g.to[e];
            net[u] += flow[e];
            net[v] -= flow[e];
            bad += !(flow[e] >= 0 && flow[e] <= g.weight[e] && flow[e] == floor(flow[e]));
            bad += side[u] && !side[v] && flow[e] != g.weight[e];
            bad += !side[u] && side[v] && flow[e] != 0;
        }
        bad += !(net[0] == value && net[g.n - 1] == -value);
        for (int v = 1; v < g.n - 1; v++) {
            bad += net[v] != 0;
        }
        graph_free(&g);
    }
    CHECK(bad == 0);
}

/* S04 with real capacities, where only rounding separates the two numbers. */
static void test_flow_real_capacities(void)
{
    double err = 0;
    for (int i = 0; i < 100; i++) {
        Graph g;
        double flow[MAXM];
        int side[MAXN];
        if (network(&g, i, 0) != 0) {
            err = INFINITY;
            continue;
        }
        double want = minimum_cut(&g), got = max_flow(&g, 0, g.n - 1, flow, side);
        double e = fabs(got - want) / (1 + want);
        err = e <= err ? err : e;
        graph_free(&g);
    }
    CHECK_LE(err, 1e-12);
    Graph g;
    double flow[1];
    int side[2];
    CHECK(graph_init(&g, 2, 1) == 0 && graph_add_edge(&g, 0, 1, -1.0) == 0);
    CHECK(max_flow(&g, 0, 1, flow, side) == -1);
    graph_free(&g);
}

int main(void)
{
    RUN(test_flow_equals_minimum_cut);
    RUN(test_flow_is_feasible);
    RUN(test_flow_real_capacities);
    CHECK_DONE();
}
