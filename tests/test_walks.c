/* Euler and Hamilton paths against theory: docs/theory/04-euler-hamilton.md (S06, S07).
 * Existence is decided here again by plain searches, independently of src/walks.c. */
#include "../src/walks.h"
#include "check.h"

static int edge_count(const SimpleGraph *g)
{
    int twice = 0;
    for (int v = 0; v < g->n; v++) {
        twice += simple_degree(g, v);
    }
    return twice / 2;
}

static int odd_count(const SimpleGraph *g)
{
    int odd = 0;
    for (int v = 0; v < g->n; v++) {
        odd += simple_degree(g, v) % 2;
    }
    return odd;
}

/* Whether the vertices with an edge lie in one component, from repeated spreading. */
static int edges_connected(const SimpleGraph *g)
{
    int seen[SIMPLE_MAX] = {0}, start = 0;
    while (start < g->n && simple_degree(g, start) == 0) {
        start++;
    }
    if (start == g->n) {
        return 1;
    }
    seen[start] = 1;
    for (int round = 0; round < g->n; round++) {
        for (int u = 0; u < g->n; u++) {
            for (int v = 0; v < g->n; v++) {
                seen[v] = seen[v] || (seen[u] && simple_has_edge(g, u, v));
            }
        }
    }
    for (int v = 0; v < g->n; v++) {
        if (!seen[v] && simple_degree(g, v) > 0) {
            return 0;
        }
    }
    return 1;
}

/* The walk of length vertices uses every edge of g exactly once. */
static int is_euler_path(SimpleGraph g, const int *walk, int length)
{
    if (length != edge_count(&g) + 1) {
        return 0;
    }
    for (int i = 0; i + 1 < length; i++) {
        int u = walk[i], v = walk[i + 1];
        if (!simple_has_edge(&g, u, v)) {
            return 0;
        }
        g.adj[u] &= ~(UINT32_C(1) << v);
        g.adj[v] &= ~(UINT32_C(1) << u);
    }
    return 1;
}

static void test_euler_path_iff_degrees(void)
{
    int bad = 0, found = 0;
    for (int n = 1; n <= 6; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            int walk[EULER_MAX], length = euler_path(&g, walk);
            int want = edges_connected(&g) && odd_count(&g) <= 2;
            bad += (length > 0) != want || (length > 0 && !is_euler_path(g, walk, length));
            found += length > 0;
        }
    }
    printf("  %d graphs with an Euler path\n", found);
    CHECK(found > 1000);
    CHECK(bad == 0);
}

/* Whether some walk from v uses the left edges, by trying every next edge. */
static int walk_exists(SimpleGraph *g, int v, int left)
{
    for (int u = 0; left > 0 && u < g->n; u++) {
        if (simple_has_edge(g, v, u)) {
            g->adj[u] ^= UINT32_C(1) << v;
            g->adj[v] ^= UINT32_C(1) << u;
            int found = walk_exists(g, u, left - 1);
            simple_add_edge(g, u, v);
            if (found) {
                return 1;
            }
        }
    }
    return left == 0;
}

static void test_euler_path_by_search(void)
{
    int bad = 0;
    for (int n = 1; n <= 5; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            int walk[EULER_MAX], want = 0;
            for (int v = 0; v < n && !want; v++) {
                want = walk_exists(&g, v, edge_count(&g));
            }
            bad += (euler_path(&g, walk) > 0) != want;
        }
    }
    CHECK(bad == 0);
}

/* Every vertex once along edges, and back to the start for a cycle. */
static int is_hamilton(const SimpleGraph *g, const int *order, int cycle)
{
    uint32_t seen = 0;
    for (int i = 0; i < g->n; i++) {
        seen |= UINT32_C(1) << order[i];
        if (i > 0 && !simple_has_edge(g, order[i - 1], order[i])) {
            return 0;
        }
    }
    return seen == (UINT32_C(1) << g->n) - 1 &&
           (!cycle || (g->n >= 3 && simple_has_edge(g, order[g->n - 1], order[0])));
}

/* Tries every order of the vertices from position i on. */
static int some_order(const SimpleGraph *g, int *order, int i, int cycle)
{
    if (i == g->n) {
        return is_hamilton(g, order, cycle);
    }
    for (int j = i; j < g->n; j++) {
        int t = order[i];
        order[i] = order[j];
        order[j] = t;
        int found = some_order(g, order, i + 1, cycle);
        order[j] = order[i];
        order[i] = t;
        if (found) {
            return 1;
        }
    }
    return 0;
}

static void test_hamilton_by_permutations(void)
{
    int bad = 0, found[2] = {0, 0};
    for (int n = 1; n <= 6; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            for (int cycle = 0; cycle <= 1; cycle++) {
                int order[SIMPLE_MAX], start[SIMPLE_MAX];
                for (int v = 0; v < n; v++) {
                    start[v] = v;
                }
                int got = hamilton_path(&g, cycle, order);
                bad += got != some_order(&g, start, 0, cycle);
                bad += got && !is_hamilton(&g, order, cycle);
                found[cycle] += got;
            }
        }
    }
    printf("  %d graphs with a Hamilton path, %d with a cycle\n", found[0], found[1]);
    CHECK(found[1] > 1000 && found[0] > found[1]);
    CHECK(bad == 0);
}

static int ore_condition(const SimpleGraph *g)
{
    for (int v = 0; v < g->n; v++) {
        for (int u = 0; u < v; u++) {
            if (!simple_has_edge(g, u, v) && simple_degree(g, u) + simple_degree(g, v) < g->n) {
                return 0;
            }
        }
    }
    return g->n >= 3;
}

static void test_ore_condition(void)
{
    int bad = 0, small = 0, large = 0, order[SIMPLE_MAX];
    for (int n = 3; n <= 6; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            if (ore_condition(&g)) {
                small++;
                bad += !hamilton_path(&g, 1, order);
            }
        }
    }
    for (uint64_t seed = 1; large < 200; seed++) {
        SimpleGraph g = simple_random(7 + (int)(seed % 6), 0.75, seed);
        if (ore_condition(&g)) {
            large++;
            bad += !hamilton_path(&g, 1, order);
        }
    }
    printf("  %d small graphs satisfy the condition\n", small);
    CHECK(small > 100);
    CHECK(bad == 0);
}

static SimpleGraph bipartite(int a, int b)
{
    SimpleGraph g = {a + b, {0}};
    for (int u = 0; u < a; u++) {
        for (int v = a; v < a + b; v++) {
            simple_add_edge(&g, u, v);
        }
    }
    return g;
}

static void test_dirac_bound_is_sharp(void)
{
    int order[SIMPLE_MAX];
    for (int k = 1; k <= 6; k++) {
        SimpleGraph odd = bipartite(k, k + 1), even = bipartite(k, k);
        CHECK(!hamilton_path(&odd, 1, order) && hamilton_path(&odd, 0, order));
        CHECK(hamilton_path(&even, 1, order) == (k >= 2));
    }
}

int main(void)
{
    RUN(test_euler_path_iff_degrees);
    RUN(test_euler_path_by_search);
    RUN(test_hamilton_by_permutations);
    RUN(test_ore_condition);
    RUN(test_dirac_bound_is_sharp);
    CHECK_DONE();
}
