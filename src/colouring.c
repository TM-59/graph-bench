/* Exact colouring by backtracking: docs/theory/03-colouring.md. */
#include "colouring.h"

/* Extends a partial colouring (colour[v] < 0 when open) to all vertices with k colours, of which the
 * first used are taken. Returns 1 when it succeeds and leaves colour as it was when it fails. */
static int extend(const SimpleGraph *g, int *colour, int k, int used)
{
    int pick = -1, most = -1;
    uint32_t taken = 0;
    for (int v = 0; v < g->n; v++) {
        if (colour[v] < 0) {
            uint32_t seen = 0;
            int count = 0;
            for (int u = 0; u < g->n; u++) {
                if (simple_has_edge(g, v, u) && colour[u] >= 0 && !(seen >> colour[u] & 1)) {
                    seen |= UINT32_C(1) << colour[u];
                    count++;
                }
            }
            if (count > most) {
                most = count;
                pick = v;
                taken = seen;
            }
        }
    }
    if (pick < 0) {
        return 1;
    }
    /* The colours not used yet are interchangeable, so only the first of them is tried. */
    for (int c = 0; c < k && c <= used; c++) {
        if (!(taken >> c & 1)) {
            colour[pick] = c;
            if (extend(g, colour, k, c == used ? used + 1 : used)) {
                return 1;
            }
        }
    }
    colour[pick] = -1;
    return 0;
}

int chromatic_number(const SimpleGraph *g, int *colour)
{
    for (int v = 0; v < g->n; v++) {
        colour[v] = -1;
    }
    int k = g->n > 0;
    while (!extend(g, colour, k, 0)) {
        k++;
    }
    return k;
}

int largest_degree(const SimpleGraph *g)
{
    int most = 0;
    for (int v = 0; v < g->n; v++) {
        int d = simple_degree(g, v);
        most = d > most ? d : most;
    }
    return most;
}
