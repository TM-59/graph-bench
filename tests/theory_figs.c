/* Regenerates the figures of docs/theory and the measured values quoted there:
 *   ./theory_figs docs/theory/figures
 * Everything plotted is computed by the models in src; nothing is drawn by hand. */
#include "../src/colouring.h"
#include "../src/flow.h"
#include "../src/paths.h"
#include "../src/percolation.h"
#include "../src/ramsey.h"
#include "../src/svg.h"
#include "../src/walks.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char dir[512];
static FILE *values;

static const char *path(const char *name)
{
    static char buf[600];
    snprintf(buf, sizeof buf, "%s/%s", dir, name);
    return buf;
}

/* S01: Dijkstra against Bellman-Ford on one random graph with 200 vertices and 800 edges. */
static int agreement(void)
{
    enum { N = 200, M = 800 };
    static double dd[N], db[N], x[N], y[N], line[2] = {0, 0};
    static int pred[N];
    Graph g;
    if (graph_random(&g, N, M, 0, 10, 42) != 0) {
        return -1;
    }
    int rounds = 0, k = 0;
    dijkstra(&g, 0, dd, pred);
    bellman_ford(&g, 0, db, pred, &rounds);
    double worst = 0, far = 0;
    for (int v = 0; v < N; v++) {
        if (isfinite(dd[v])) {
            x[k] = dd[v];
            y[k++] = db[v];
            worst = fabs(dd[v] - db[v]) > worst ? fabs(dd[v] - db[v]) : worst;
            far = dd[v] > far ? dd[v] : far;
        }
    }
    line[1] = far;
    fprintf(values,
            "| agreement | n = 200, m = 800, source 0 | %d reachable, largest distance %.6f, largest "
            "difference %.1e, Bellman-Ford rounds %d |\n",
            k, far, worst, rounds);
    graph_free(&g);
    Series s[2] = {{"y = x", line, line, 2, "#888888", SVG_LINE},
                   {"vertices", x, y, k, "#1f77b4", SVG_DOTS}};
    Chart c = {"Distances from Dijkstra against Bellman-Ford", "Dijkstra", "Bellman-Ford", 0, 0, 0,
               0, NULL, 0, 5};
    return svg_plot(path("agreement.svg"), &c, s, 2);
}

/* S02: rounds of Bellman-Ford for random potential-shifted graphs and for the reversed path. */
static int rounds_figure(void)
{
    enum { K = 50 };
    static double n_of[K], r_of[K], ln[2] = {2, 100}, lr[2] = {1, 99}, dist[100];
    static int pred[100];
    uint64_t s = 7;
    int most = 0;
    for (int i = 0; i < K; i++) {
        int n = 2 * (i + 1);
        Graph g;
        if (graph_random(&g, n, 3 * n, 0, 10, 100 + (uint64_t)i) != 0) {
            return -1;
        }
        double phi[100];
        for (int v = 0; v < n; v++) {
            s = s * 6364136223846793005u + 1442695040888963407u;
            phi[v] = 20.0 * (double)(s >> 11) / 9007199254740992.0;
        }
        for (int e = 0; e < g.m; e++) {
            g.weight[e] += phi[g.from[e]] - phi[g.to[e]];
        }
        int r = 0;
        bellman_ford(&g, 0, dist, pred, &r);
        n_of[i] = n;
        r_of[i] = r;
        most = r > most ? r : most;
        if (n % 20 == 0) {
            fprintf(values, "| rounds | random graph, n = %d, m = %d | %d rounds (bound %d) |\n", n, 3 * n,
                    r, n - 1);
        }
        graph_free(&g);
    }
    Graph p;
    graph_init(&p, 100, 99);
    for (int i = 98; i >= 0; i--) {
        graph_add_edge(&p, i, i + 1, 1.0);
    }
    int r = 0;
    bellman_ford(&p, 0, dist, pred, &r);
    fprintf(values, "| rounds | reversed path, n = 100 | %d rounds (bound 99) |\n", r);
    fprintf(values, "| rounds | random graphs, n = 2..100 | at most %d rounds |\n", most);
    graph_free(&p);
    Series sr[2] = {{"reversed path: n - 1", ln, lr, 2, "#d62728", SVG_LINE},
                    {"random graphs, m = 3n", n_of, r_of, K, "#1f77b4", SVG_DOTS}};
    Chart c = {"Rounds of Bellman-Ford that changed a distance", "number of vertices n", "rounds", 0,
               100, 0, 100, NULL, 0, 5};
    return svg_plot(path("rounds.svg"), &c, sr, 2);
}

/* A random graph on 30 vertices plus the cycle 30 -> 31 -> 32 -> 30 of the given weight, entered from
 * vertex 0 and leading back to vertex 5. */
static int planted(Graph *g, double cycle)
{
    Graph r;
    if (graph_random(&r, 30, 90, 0, 10, 77) != 0 || graph_init(g, 33, r.m + 5) != 0) {
        return -1;
    }
    for (int e = 0; e < r.m; e++) {
        graph_add_edge(g, r.from[e], r.to[e], r.weight[e]);
    }
    graph_free(&r);
    graph_add_edge(g, 0, 30, 1.0);
    graph_add_edge(g, 30, 31, 1.0);
    graph_add_edge(g, 31, 32, 1.0);
    graph_add_edge(g, 32, 30, cycle - 2.0);
    graph_add_edge(g, 31, 5, 2.0);
    return 0;
}

/* S03: the distance of vertex 30 after each round, with the cycle of weight -1 and of weight +1. */
static int negative_figure(void)
{
    enum { R = 99 };
    static double k[R], down[R], up[R], dist[33];
    Graph neg, pos;
    if (planted(&neg, -1.0) != 0 || planted(&pos, 1.0) != 0) {
        return -1;
    }
    for (int i = 0; i < R; i++) {
        k[i] = i + 1;
        relax_passes(&neg, 0, i + 1, dist);
        down[i] = dist[30];
        relax_passes(&pos, 0, i + 1, dist);
        up[i] = dist[30];
    }
    int pred[33], cycle[33];
    int flag_neg = bellman_ford(&neg, 0, dist, pred, NULL);
    int flag_pos = bellman_ford(&pos, 0, dist, pred, NULL);
    int len = negative_cycle(&neg, 0, cycle, 33);
    fprintf(values,
            "| negative cycle | weight -1 | flagged %d; cycle of %d vertices starting at %d; d(30) after "
            "33, 66, 99 rounds = %.1f, %.1f, %.1f |\n",
            flag_neg, len, len > 0 ? cycle[0] : -1, down[32], down[65], down[98]);
    fprintf(values, "| negative cycle | weight +1 | flagged %d; d(30) after 33, 66, 99 rounds = %.1f, %.1f, %.1f |\n",
            flag_pos, up[32], up[65], up[98]);
    graph_free(&neg);
    graph_free(&pos);
    Series s[2] = {{"cycle weight +1", k, up, R, "#2ca02c", SVG_LINE},
                   {"cycle weight -1", k, down, R, "#d62728", SVG_LINE}};
    Chart c = {"Distance of a vertex on the planted cycle after each round", "round",
               "tentative distance of vertex 30", 0, 100, 0, 0, NULL, 0, 5};
    return svg_plot(path("negative-cycle.svg"), &c, s, 2);
}

static int ascending(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

/* S04: every cut of one random network in increasing order of capacity, and the maximum flow. */
static int max_flow_figure(void)
{
    enum { N = 10, M = 36, CUTS = 1 << (N - 2) };
    static double rank[CUTS], capacity[CUTS], flow[M], line[2] = {0, CUTS}, value[2];
    int side[N];
    Graph g;
    if (graph_random(&g, N, M, 1, 12, 21) != 0) {
        return -1;
    }
    for (int e = 0; e < M; e++) {
        g.weight[e] = floor(g.weight[e]);
    }
    for (int k = 0; k < CUTS; k++) {
        for (int v = 0; v < N; v++) {
            side[v] = v == 0 || (v < N - 1 && (k >> (v - 1) & 1));
        }
        rank[k] = k;
        capacity[k] = cut_capacity(&g, side);
    }
    qsort(capacity, CUTS, sizeof *capacity, ascending);
    value[0] = value[1] = max_flow(&g, 0, N - 1, flow, side);
    fprintf(values,
            "| max flow | n = %d, m = %d, integer capacities | flow %.0f; %d cuts from %.0f to %.0f |\n", N, M,
            value[0], CUTS, capacity[0], capacity[CUTS - 1]);
    graph_free(&g);
    Series s[2] = {{"capacity of a cut", rank, capacity, CUTS, "#1f77b4", SVG_DOTS},
                   {"value of the maximum flow", line, value, 2, "#d62728", SVG_LINE}};
    Chart c = {"No cut is smaller than the maximum flow", "cuts in increasing order of capacity",
               "capacity", 0, CUTS, 0, 0, NULL, 0, 8};
    return svg_plot(path("max-flow.svg"), &c, s, 2);
}

/* S05: chromatic number against largest degree for random graphs and for the exceptions. */
static int brooks_figure(void)
{
    enum { WANT = 400, EXTRA = 14 };
    static double x[2][WANT + EXTRA], y[2][WANT + EXTRA];
    int count[2] = {0, 0}, colour[SIMPLE_MAX], random_exceptions = 0;
    for (int i = 0, seed = 1; i < WANT + EXTRA; seed++) {
        SimpleGraph g = {0, {0}};
        if (i < WANT) {
            g = simple_random(6 + seed % 9, 0.2 + 0.08 * (seed % 10), 9000 + (uint64_t)seed);
        } else if (i < WANT + 9) {
            g = simple_random(i - WANT + 1, 1.0, 1);
        } else {
            g.n = 5 + 2 * (i - WANT - 9);
            for (int v = 0; v < g.n; v++) {
                simple_add_edge(&g, v, (v + 1) % g.n);
            }
        }
        if (!simple_connected(&g)) {
            continue;
        }
        int chi = chromatic_number(&g, colour), delta = largest_degree(&g), above = chi > delta;
        random_exceptions += above && i < WANT;
        x[above][count[above]] = delta;
        y[above][count[above]++] = chi;
        i++;
    }
    fprintf(values,
            "| brooks | %d random graphs, %d complete graphs and odd cycles | chi <= Delta: %d; "
            "chi = Delta + 1: %d, of which random %d |\n",
            WANT, EXTRA, count[0], count[1], random_exceptions);
    const double lx[2] = {0, 13}, equal[2] = {0, 13}, above[2] = {1, 14};
    Series s[4] = {{"chi = Delta + 1", lx, above, 2, "#d62728", SVG_LINE},
                   {"complete graphs and odd cycles", x[1], y[1], count[1], "#d62728", SVG_DOTS},
                   {"chi = Delta", lx, equal, 2, "#1f77b4", SVG_LINE},
                   {"other connected graphs", x[0], y[0], count[0], "#1f77b4", SVG_DOTS}};
    Chart c = {"Chromatic number against the largest degree", "largest degree Delta",
               "chromatic number chi", -1, 14, 0, 15, NULL, 0, 5};
    return svg_plot(path("brooks.svg"), &c, s, 4);
}

/* S06 and S07: over all labelled graphs, the share with an Euler path by the number of odd vertices
 * (connected graphs) and the share with a Hamilton cycle by the smallest degree. */
static int walks_figures(void)
{
    static double odd[3][4], euler[3][4], degree[2][6], hamilton[2][6];
    int walk[EULER_MAX], order[SIMPLE_MAX];
    for (int n = 4; n <= 6; n++) {
        int all_e[4] = {0}, yes_e[4] = {0}, all_h[6] = {0}, yes_h[6] = {0};
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            int odds = 0, least = n;
            for (int v = 0; v < n; v++) {
                int d = simple_degree(&g, v);
                odds += d % 2;
                least = d < least ? d : least;
            }
            if (simple_connected(&g)) {
                all_e[odds / 2]++;
                yes_e[odds / 2] += euler_path(&g, walk) > 0;
            }
            all_h[least]++;
            yes_h[least] += hamilton_path(&g, 1, order);
        }
        for (int k = 0; k <= n / 2; k++) {
            odd[n - 4][k] = 2 * k + 0.08 * (n - 5); /* side by side, so that no dot hides another */
            euler[n - 4][k] = (double)yes_e[k] / all_e[k];
            fprintf(values, "| euler | n = %d, %d odd vertices | %d of %d connected graphs |\n", n, 2 * k,
                    yes_e[k], all_e[k]);
        }
        for (int d = 0; n > 4 && d < n; d++) {
            degree[n - 5][d] = d;
            hamilton[n - 5][d] = (double)yes_h[d] / all_h[d];
            fprintf(values, "| hamilton | n = %d, smallest degree %d | %d of %d graphs |\n", n, d,
                    yes_h[d], all_h[d]);
        }
    }
    Series e[3] = {{"4 vertices", odd[0], euler[0], 3, "#2ca02c", SVG_DOTS},
                   {"5 vertices", odd[1], euler[1], 3, "#d62728", SVG_DOTS},
                   {"6 vertices", odd[2], euler[2], 4, "#1f77b4", SVG_DOTS}};
    Chart ce = {"Connected graphs with an Euler path", "number of vertices of odd degree",
                "share of the graphs", -1, 7, -0.5, 1.5, NULL, 0, 8};
    Series h[2] = {{"5 vertices", degree[0], hamilton[0], 5, "#d62728", SVG_LINE_DOTS},
                   {"6 vertices", degree[1], hamilton[1], 6, "#1f77b4", SVG_LINE_DOTS}};
    Chart ch = {"Graphs with a Hamilton cycle", "smallest degree", "share of the graphs", -1, 7,
                -0.5, 1.5, "n / 2 for n = 6", 3, 8};
    return svg_plot(path("euler.svg"), &ce, e, 3) | svg_plot(path("hamilton.svg"), &ch, h, 2);
}

/* The next neighbour of v on a cycle of g that was entered from the vertex from. */
static int onward(const SimpleGraph *g, int from, int v)
{
    int u = 0;
    while (u == from || !simple_has_edge(g, v, u)) {
        u++;
    }
    return u;
}

/* S08: the colouring of K5 drawn around its red cycle, and the triangles of one colour over all
 * colourings of K5 and K6. */
static int ramsey_figures(void)
{
    const double pi = acos(-1.0);
    static double x[2][6], y[2][6], number[2][21], share[2][21];
    SimpleGraph red, blue = {5, {0}};
    double px[5], py[5];
    if (good_colourings(5, 3, 3, &red) == 0) {
        return -1;
    }
    for (int k = 0, v = 0, from = -1; k < 5; k++) {
        int to = onward(&red, from, v);
        px[v] = sin(2 * pi * k / 5);
        py[v] = cos(2 * pi * k / 5);
        from = v;
        v = to;
    }
    for (int u = 0; u < 5; u++) {
        for (int v = 0; v < u; v++) {
            if (!simple_has_edge(&red, u, v)) {
                simple_add_edge(&blue, u, v);
            }
        }
    }
    for (int c = 0; c < 2; c++) {
        for (int k = 0, v = 0, from = -1; k < 6; k++) {
            int to = onward(c ? &blue : &red, from, v);
            x[c][k] = px[v];
            y[c][k] = py[v];
            from = v;
            v = to;
        }
    }
    for (int n = 5; n <= 6; n++) {
        uint32_t all = UINT32_C(1) << (n * (n - 1) / 2);
        for (uint32_t code = 0; code < all; code++) {
            SimpleGraph g = simple_from_code(n, code);
            share[n - 5][one_colour_triangles(&g)] += 1.0 / all;
        }
        for (int k = 0; k <= 20; k++) {
            number[n - 5][k] = k;
        }
        fprintf(values,
                "| ramsey | colourings of K%d | %ld without a triangle of one colour; share with 0, 1, 2 "
                "such triangles: %.6f, %.6f, %.6f |\n",
                n, good_colourings(n, 3, 3, &red), share[n - 5][0], share[n - 5][1], share[n - 5][2]);
    }
    fprintf(values, "| ramsey | colourings without a red K3 and a blue K4 | K8: %ld, K9: %ld |\n",
            good_colourings(8, 3, 4, &red), good_colourings(9, 3, 4, &red));
    Series k5[2] = {{"red edges: a pentagon", x[0], y[0], 6, "#d62728", SVG_LINE_DOTS},
                    {"blue edges: a pentagram", x[1], y[1], 6, "#1f77b4", SVG_LINE_DOTS}};
    /* Equal scales on both axes: the plot is 630 by 320. */
    Chart ck = {"A colouring of K5 without a triangle of one colour", "", "", -2.3625, 2.3625, -1.2,
                1.2, NULL, 0, 4};
    Series tri[2] = {{"K5", number[0], share[0], 11, "#d62728", SVG_LINE_DOTS},
                     {"K6", number[1], share[1], 21, "#1f77b4", SVG_LINE_DOTS}};
    Chart ct = {"Triangles of one colour over all colourings", "number of triangles of one colour",
                "share of the colourings", -1, 21, -0.03, 0.3, NULL, 0, 11};
    return svg_plot(path("ramsey-k5.svg"), &ck, k5, 2) |
           svg_plot(path("ramsey-triangles.svg"), &ct, tri, 2);
}

/* S09: the spanning probability of four lattices, and their mean thresholds against L^(-3/4). */
static int percolation_figures(void)
{
    enum { SIZES = 4, SAMPLES = 4000, LARGEST = 128, GRID = 61 };
    const double critical = 0.59274605079210;
    const int sizes[SIZES] = {16, 32, 64, LARGEST};
    const char *names[SIZES] = {"L = 16", "L = 32", "L = 64", "L = 128"};
    const char *colors[SIZES] = {"#2ca02c", "#ff7f0e", "#1f77b4", "#d62728"};
    static int order[LARGEST * LARGEST];
    static double grid[GRID], spans[SIZES][GRID];
    double x[SIZES], mean[SIZES], error[SIZES];
    uint64_t state = 2026;
    Series curves[SIZES];
    for (int i = 0; i < GRID; i++) {
        grid[i] = 0.45 + 0.3 * i / (GRID - 1);
    }
    for (int j = 0; j < SIZES; j++) {
        int L = sizes[j];
        double sum = 0, squares = 0;
        for (int k = 0; k < SAMPLES; k++) {
            site_order(L, &state, order);
            double p = spanning_count(L, order) / (L * L + 1.0);
            sum += p;
            squares += p * p;
            for (int i = 0; i < GRID; i++) {
                spans[j][i] += (p <= grid[i]) / (double)SAMPLES;
            }
        }
        x[j] = pow(L, -0.75);
        mean[j] = sum / SAMPLES;
        double deviation = sqrt(squares / SAMPLES - mean[j] * mean[j]);
        error[j] = deviation / sqrt(SAMPLES);
        fprintf(values, "| percolation | L = %d, %d samples | mean threshold %.6f +- %.6f, deviation %.6f |\n",
                L, SAMPLES, mean[j], error[j], deviation);
        curves[j] = (Series){names[j], grid, spans[j], GRID, colors[j], SVG_LINE};
    }
    /* The fitted line passes through its value at 0 and the weighted mean of the points. */
    double at_zero = line_at_zero(SIZES, x, mean, error), w = 0, wx = 0, wy = 0;
    for (int j = 0; j < SIZES; j++) {
        double q = 1 / (error[j] * error[j]);
        w += q;
        wx += q * x[j];
        wy += q * mean[j];
    }
    double fx[2] = {0, 0.14}, fy[2] = {at_zero, at_zero + 0.14 * (wy / w - at_zero) / (wx / w)};
    double ry[2] = {critical, critical};
    fprintf(values, "| percolation | L to infinity | p_c = %.6f (reference %.6f, relative difference %.2e) |\n",
            at_zero, critical, fabs(at_zero / critical - 1));
    Chart cs = {"Spanning probability of L x L lattices", "occupation probability p",
                "share of samples that span", 0.45, 0.75, 0, 1, "p_c = 0.592746", critical, 10};
    Series fit[3] = {{"mean threshold", x, mean, SIZES, "#1f77b4", SVG_DOTS},
                     {"weighted straight line", fx, fy, 2, "#1f77b4", SVG_LINE},
                     {"reference p_c = 0.592746", fx, ry, 2, "#d62728", SVG_LINE}};
    Chart cf = {"Mean threshold against the size of the lattice", "L^(-3/4)", "mean threshold", 0, 0.14,
                0.588, 0.595, NULL, 0, 7};
    return svg_plot(path("spanning.svg"), &cs, curves, SIZES) |
           svg_plot(path("threshold.svg"), &cf, fit, 3);
}

int main(int argc, char **argv)
{
    if (argc != 2 || strlen(argv[1]) >= sizeof dir) {
        fprintf(stderr, "usage: %s <output directory>\n", argv[0]);
        return 2;
    }
    strcpy(dir, argv[1]);
    values = fopen(path("values.md"), "w");
    if (!values) {
        perror("values.md");
        return 1;
    }
    fprintf(values, "# Measured values\n\nWritten by `make theory-figs` (tests/theory_figs.c); "
                    "do not edit by hand.\n\nRandom graphs from fixed seeds, no self-loops and no "
                    "parallel edges.\n\n| Figure | Point | Value |\n|---|---|---|\n");
    int bad = agreement() | rounds_figure() | negative_figure() | max_flow_figure() |
              brooks_figure() | walks_figures() | ramsey_figures() | percolation_figures();
    if (fclose(values) != 0 || bad) {
        fprintf(stderr, "theory_figs: could not write every figure\n");
        return 1;
    }
    return 0;
}
