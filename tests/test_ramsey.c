/* Small Ramsey numbers against exhaustive counts: docs/theory/05-ramsey.md (S08).
 * Triangles are counted here one by one, independently of src/ramsey.c. */
#include "../src/ramsey.h"
#include "check.h"

static uint32_t colourings(int n)
{
    return UINT32_C(1) << (n * (n - 1) / 2);
}

/* Triples whose three edges have the same colour, red being the edges of the graph. */
static int count_triangles(const SimpleGraph *red)
{
    int count = 0;
    for (int a = 0; a < red->n; a++) {
        for (int b = a + 1; b < red->n; b++) {
            for (int c = b + 1; c < red->n; c++) {
                int edges = simple_has_edge(red, a, b) + simple_has_edge(red, b, c) +
                            simple_has_edge(red, a, c);
                count += edges == 0 || edges == 3;
            }
        }
    }
    return count;
}

static void test_ramsey_3_3(void)
{
    SimpleGraph red;
    for (int n = 1; n <= 6; n++) {
        long want = 0, got = good_colourings(n, 3, 3, &red);
        for (uint32_t code = 0; code < colourings(n); code++) {
            SimpleGraph g = simple_from_code(n, code);
            want += count_triangles(&g) == 0;
        }
        printf("  K%d: %ld colourings without a triangle of one colour\n", n, got);
        CHECK(got == want);
        CHECK((got > 0) == (n < 6));
    }
    CHECK(good_colourings(5, 3, 3, &red) > 0 && red.n == 5 && count_triangles(&red) == 0);
    for (int v = 0; v < 5; v++) {
        CHECK(simple_degree(&red, v) == 2);
    }
}

static void test_ramsey_3_4(void)
{
    SimpleGraph red;
    CHECK(good_colourings(8, 3, 4, &red) > 0);
    CHECK(good_colourings(9, 3, 4, &red) == 0);
}

static void test_goodman_minimum(void)
{
    const int want[8] = {0, 0, 0, 0, 0, 0, 2, 4};
    int bad = 0;
    for (int n = 3; n <= 7; n++) {
        int least = 1000;
        for (uint32_t code = 0; code < colourings(n); code++) {
            SimpleGraph g = simple_from_code(n, code);
            int k = one_colour_triangles(&g);
            least = k < least ? k : least;
            bad += n < 7 && k != count_triangles(&g);
        }
        CHECK(least == want[n]);
    }
    CHECK(bad == 0);
}

int main(void)
{
    RUN(test_ramsey_3_3);
    RUN(test_ramsey_3_4);
    RUN(test_goodman_minimum);
    CHECK_DONE();
}
