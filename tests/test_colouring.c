/* Exact colouring against Brooks' theorem: docs/theory/03-colouring.md (S05).
 * The chromatic number of small graphs is found here again by trying every assignment, and the
 * exceptions are recognised from the degrees alone. */
#include "../src/colouring.h"
#include "check.h"

static int is_proper(const SimpleGraph *g, const int *colour, int k)
{
    for (int v = 0; v < g->n; v++) {
        if (colour[v] < 0 || colour[v] >= k) {
            return 0;
        }
        for (int u = 0; u < v; u++) {
            if (simple_has_edge(g, u, v) && colour[u] == colour[v]) {
                return 0;
            }
        }
    }
    return 1;
}

/* The smallest k for which one of the k^n assignments is proper. */
static int by_enumeration(const SimpleGraph *g)
{
    for (int k = 1;; k++) {
        int colour[SIMPLE_MAX] = {0}, v = 0;
        while (v < g->n) {
            if (is_proper(g, colour, k)) {
                return k;
            }
            for (v = 0; v < g->n && ++colour[v] == k; v++) {
                colour[v] = 0;
            }
        }
    }
}

/* Complete graph, or cycle of odd length, from the degrees of a connected graph. */
static int is_exception(const SimpleGraph *g)
{
    int all_two = 1, complete = 1;
    for (int v = 0; v < g->n; v++) {
        int d = simple_degree(g, v);
        all_two = all_two && d == 2;
        complete = complete && d == g->n - 1;
    }
    return complete || (all_two && g->n % 2 == 1);
}

/* chi <= Delta without the exceptions, chi = Delta + 1 with them. */
static int brooks_holds(const SimpleGraph *g)
{
    int colour[SIMPLE_MAX], chi = chromatic_number(g, colour), delta = largest_degree(g);
    return is_proper(g, colour, chi) && (is_exception(g) ? chi == delta + 1 : chi <= delta);
}

static void test_chromatic_number(void)
{
    int bad = 0, graphs = 0;
    for (int n = 1; n <= 5; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            int colour[SIMPLE_MAX], chi = chromatic_number(&g, colour);
            bad += !(is_proper(&g, colour, chi) && chi == by_enumeration(&g));
            graphs++;
        }
    }
    CHECK(graphs == 1 + 2 + 8 + 64 + 1024);
    CHECK(bad == 0);
}

static void test_brooks_small_graphs(void)
{
    int bad = 0, connected = 0, exceptions = 0;
    for (int n = 1; n <= 6; n++) {
        for (uint32_t code = 0; code < 1u << (n * (n - 1) / 2); code++) {
            SimpleGraph g = simple_from_code(n, code);
            if (simple_connected(&g)) {
                connected++;
                exceptions += is_exception(&g);
                bad += !brooks_holds(&g);
            }
        }
    }
    printf("  %d connected graphs, %d exceptions\n", connected, exceptions);
    CHECK(connected == 1 + 1 + 4 + 38 + 728 + 26704); /* OEIS A001187 */
    CHECK(exceptions == 6 + 12);                      /* K1..K6 and the 4!/2 labelled 5-cycles */
    CHECK(bad == 0);
}

static void test_brooks_random_graphs(void)
{
    int bad = 0, tried = 0;
    for (uint64_t seed = 1; tried < 500; seed++) {
        SimpleGraph g = simple_random(7 + (int)(seed % 10), 0.15 + 0.07 * (double)(seed % 11), seed);
        if (simple_connected(&g)) {
            tried++;
            bad += !brooks_holds(&g);
        }
    }
    CHECK(bad == 0);
    for (int n = 3; n <= 15; n++) {
        SimpleGraph complete = simple_random(n, 1.0, 1), cycle = {n, {0}};
        for (int v = 0; v < n; v++) {
            simple_add_edge(&cycle, v, (v + 1) % n);
        }
        int colour[SIMPLE_MAX];
        CHECK(chromatic_number(&complete, colour) == n && brooks_holds(&complete));
        CHECK(chromatic_number(&cycle, colour) == 2 + n % 2 && brooks_holds(&cycle));
    }
}

int main(void)
{
    RUN(test_chromatic_number);
    RUN(test_brooks_small_graphs);
    RUN(test_brooks_random_graphs);
    CHECK_DONE();
}
