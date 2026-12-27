# 3. Graph colouring and Brooks' theorem

A proper colouring gives the two ends of every edge different colours; the smallest number of colours is the chromatic number $\chi(G)$. Timetables, register allocation and frequency plans are colourings in disguise. Finding $\chi$ is hard in general, but the largest degree bounds it, and Brooks' theorem says exactly when the obvious bound can be improved. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S05 — Brooks' theorem

**Statement.** Let $G$ be a connected simple graph with largest degree $\Delta$. Then $\chi(G) \le \Delta + 1$, and

$$\chi(G) \le \Delta \quad \text{unless } G \text{ is a complete graph or a cycle of odd length},$$

in which case $\chi(G) = \Delta + 1$.

![Chromatic number against the largest degree](figures/brooks.svg)

*Figure: the chromatic number against the largest degree for 400 connected random graphs with 6 to 14 vertices (blue), for the complete graphs with 1 to 9 vertices and the odd cycles with 5 to 13 (red), with the lines $\chi = \Delta$ and $\chi = \Delta + 1$. Only the exceptions reach the upper line. A random graph that happens to be an exception is drawn in red.*

**Assumptions and where they break.** The graph is simple (no loops, no parallel edges) and connected. For a graph with several components the theorem holds for each of them, so $\chi \le \Delta$ can fail when one component is complete with degree $\Delta$. A single vertex and a single edge are the complete graphs $K_1$ and $K_2$, and the triangle is both complete and an odd cycle.

**Proof outline.** Colouring the vertices one after another with the smallest free colour uses at most $\Delta + 1$ colours. If the vertices can be ordered so that each one except the last has a neighbour later in the order, only the last can need colour $\Delta + 1$; this works at once when some vertex has degree below $\Delta$. For a $\Delta$-regular graph that is neither complete nor an odd cycle, a vertex with two non-adjacent neighbours whose removal leaves the graph connected is put last and the two neighbours first, with the same colour, so that the last vertex sees at most $\Delta - 1$ colours. See Brooks, "On colouring the nodes of a network", *Proceedings of the Cambridge Philosophical Society* 37 (1941) 194–197; Lovász, "Three short proofs in graph theory", *Journal of Combinatorial Theory B* 19 (1975) 269–271.

**Code.** `chromatic_number` in `src/colouring.c` looks for a colouring with 1, 2, … colours by backtracking, always taking the uncoloured vertex that sees the most colours, and returns the first number that works with the colouring found; `largest_degree` returns $\Delta$.

**Numerical check.** `test_chromatic_number`: on every labelled graph with up to 5 vertices the chromatic number equals the smallest $k$ for which one of the $k^n$ assignments, tried one by one in the test, is proper, and the returned colouring is proper with that many colours. `test_brooks_small_graphs`: on every connected labelled graph with up to 6 vertices, $\chi \le \Delta$ exactly when the graph is neither complete nor an odd cycle, and $\chi = \Delta + 1$ otherwise. `test_brooks_random_graphs`: the same on 500 connected random graphs with 7 to 16 vertices, and on $K_n$ and the odd cycles up to 15 vertices.
