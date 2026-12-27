/* Site percolation on the square lattice: docs/theory/06-percolation.md (S09).
 * Crossings are found here again by a flood fill, independently of src/percolation.c. */
#include "../src/percolation.h"
#include "check.h"

#include <math.h>

static const double P_C = 0.59274605079210; /* Jacobsen 2015 */

enum { SIZES = 4, SAMPLES = 4000, LARGEST = 128 };
static const int sizes[SIZES] = {16, 32, 64, LARGEST};
static int order[LARGEST * LARGEST];
static double mean[SIZES], deviation[SIZES], spanning[SIZES];

/* Whether the first k sites of the order join the top row to the bottom row, by flood fill. */
static int crosses(int L, int k)
{
    static int open[LARGEST * LARGEST], stack[LARGEST * LARGEST];
    int depth = 0;
    for (int i = 0; i < L * L; i++) {
        open[i] = 0;
    }
    for (int i = 0; i < k; i++) {
        open[order[i]] = 1;
    }
    for (int i = 0; i < L; i++) {
        if (open[i]) {
            open[i] = 0;
            stack[depth++] = i;
        }
    }
    while (depth > 0) {
        int s = stack[--depth], row = s / L, col = s % L;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        if (row == L - 1) {
            return 1;
        }
        for (int d = 0; d < 4; d++) {
            int r = row + dr[d], c = col + dc[d];
            if (r >= 0 && r < L && c >= 0 && c < L && open[r * L + c]) {
                open[r * L + c] = 0;
                stack[depth++] = r * L + c;
            }
        }
    }
    return 0;
}

static void test_spanning_count(void)
{
    uint64_t state = 3;
    int bad = 0;
    for (int i = 0; i < 300; i++) {
        int L = 1 + i % 12;
        site_order(L, &state, order);
        int k = spanning_count(L, order);
        bad += !(k >= L && k <= L * L && crosses(L, k) && !crosses(L, k - 1));
    }
    CHECK(bad == 0);
    double sum = 0;
    int count = 0;
    for (int code = 0; code < 256; code++) {
        int a = code & 3, b = code >> 2 & 3, c = code >> 4 & 3, d = code >> 6 & 3;
        if ((1 << a | 1 << b | 1 << c | 1 << d) == 15) {
            const int all[4] = {a, b, c, d};
            sum += spanning_count(2, all) / 5.0;
            count++;
        }
    }
    CHECK(count == 24);
    CHECK_REL(sum / count, 8.0 / 15.0, 1e-12);
}

static void test_line_at_zero(void)
{
    const double x[3] = {1, 2, 4}, y[3] = {5, 7, 11}, sigma[3] = {0.1, 0.5, 0.2};
    CHECK_REL(line_at_zero(3, x, y, sigma), 3.0, 1e-12);
}

/* The samples that test_threshold and test_scaling share. */
static void sample(void)
{
    uint64_t state = 2026;
    for (int j = 0; j < SIZES; j++) {
        int L = sizes[j], below = 0;
        double sum = 0, squares = 0;
        for (int i = 0; i < SAMPLES; i++) {
            site_order(L, &state, order);
            double p = spanning_count(L, order) / (L * L + 1.0);
            sum += p;
            squares += p * p;
            below += p <= P_C;
        }
        mean[j] = sum / SAMPLES;
        deviation[j] = sqrt(squares / SAMPLES - mean[j] * mean[j]);
        spanning[j] = (double)below / SAMPLES;
        printf("  L = %3d: mean %.6f, deviation %.6f, spanning at p_c %.4f\n", L, mean[j],
               deviation[j], spanning[j]);
    }
}

static void test_threshold(void)
{
    double x[SIZES], error[SIZES];
    sample();
    for (int j = 0; j < SIZES; j++) {
        x[j] = pow(sizes[j], -0.75);
        error[j] = deviation[j] / sqrt(SAMPLES);
    }
    double estimate = line_at_zero(SIZES, x, mean, error);
    CHECK_REL(estimate, P_C, 0.005);
}

static void test_scaling(void)
{
    double mx = 0, my = 0, xy = 0, xx = 0;
    for (int j = 0; j < SIZES; j++) {
        mx += log(sizes[j]) / SIZES;
        my += log(deviation[j]) / SIZES;
    }
    for (int j = 0; j < SIZES; j++) {
        xy += (log(sizes[j]) - mx) * (log(deviation[j]) - my);
        xx += (log(sizes[j]) - mx) * (log(sizes[j]) - mx);
    }
    double exponent = xy / xx;
    CHECK_REL(exponent, -0.75, 0.1);
    CHECK_LE(fabs(spanning[2] - 0.5), 0.05);
    CHECK_LE(fabs(spanning[3] - 0.5), 0.05);
}

int main(void)
{
    RUN(test_spanning_count);
    RUN(test_line_at_zero);
    RUN(test_threshold);
    RUN(test_scaling);
    CHECK_DONE();
}
