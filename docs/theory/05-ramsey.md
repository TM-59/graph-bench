# 5. Small Ramsey numbers

Among any six people there are three who all know each other or three who are all strangers; among five there need not be. Ramsey's theorem says that such a number exists for every size, but only a few are known. The smallest ones are within reach of a complete search. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S08 — R(3, 3) = 6

**Statement.** $R(s, t)$ is the smallest $n$ such that every colouring of the edges of the complete graph $K_n$ in red and blue contains a red $K_s$ or a blue $K_t$. Then

$$R(3, 3) = 6, \qquad R(3, 4) = 9.$$

More precisely (Goodman), every colouring of $K_6$ has at least 2 triangles of one colour and every colouring of $K_7$ at least 4, and these numbers are attained.

![The colouring of K5 without a triangle of one colour](figures/ramsey-k5.svg)

*Figure: the colouring of $K_5$ found by the search, with the vertices placed in the order of its red cycle. The red edges form the pentagon and the blue edges the pentagram; both are cycles of length 5, so neither contains a triangle.*

![Triangles of one colour over all colourings of K5 and K6](figures/ramsey-triangles.svg)

*Figure: the share of all $2^{10}$ colourings of $K_5$ and all $2^{15}$ colourings of $K_6$ with a given number of triangles of one colour. $K_5$ starts at 0, $K_6$ at 2.*

**Assumptions and where they break.** The colouring uses exactly two colours and gives one to every edge. The search is exhaustive and therefore a proof for the sizes it covers, but its cost grows like $2^{n(n-1)/2}$: $R(4, 4) = 18$ is already far out of its reach, and $R(5, 5)$ is not known.

**Proof outline.** In $K_6$ a vertex has 5 edges, so at least 3 of one colour, say red, to $a, b, c$. If one of $ab, bc, ca$ is red it closes a red triangle, otherwise $abc$ is blue. The pentagon with its pentagram shows $R(3, 3) > 5$. For Goodman's bound count the pairs of edges of different colours that meet at a vertex: with $r_v$ red edges there are $r_v (n - 1 - r_v)$ at $v$, every triangle with both colours contains exactly 2 such pairs, and so the number of triangles of one colour is $\binom{n}{3} - \frac12 \sum_v r_v (n - 1 - r_v)$, at least $20 - \frac12 \cdot 6 \cdot 6 = 2$ for $n = 6$. See Greenwood and Gleason, "Combinatorial relations and chromatic graphs", *Canadian Journal of Mathematics* 7 (1955) 1–7; Goodman, "On sets of acquaintances and strangers at any party", *American Mathematical Monthly* 66 (1959) 778–783.

**Code.** `good_colourings` in `src/ramsey.c` adds one vertex after another, tries every way to colour its edges to the earlier ones, drops a choice as soon as it completes a red $K_s$ or a blue $K_t$, and counts the colourings that reach $n$ vertices; it returns the first one. `one_colour_triangles` evaluates Goodman's formula.

**Numerical check.** `test_ramsey_3_3`: the numbers of colourings of $K_1, \dots, K_6$ without a triangle of one colour equal the counts over all $2^{n(n-1)/2}$ colourings made in the test triangle by triangle, are positive up to $K_5$ and 0 for $K_6$, and the colouring returned for $K_5$ has two edges of each colour at every vertex. `test_ramsey_3_4`: a colouring exists for $K_8$ and none for $K_9$. `test_goodman_minimum`: the formula equals the direct count on every colouring of $K_3, \dots, K_6$, and its minimum over all colourings is 0, 2 and 4 for $K_5$, $K_6$ and $K_7$.
