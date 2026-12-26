# 1. Shortest paths: Dijkstra and Bellman–Ford

A shortest path from a source $s$ to every vertex is the basic computation on a weighted graph: routes on a road map, arbitrage in a table of exchange rates, the critical path of a project. Two classical algorithms compute it. Dijkstra's algorithm is fast but needs non-negative weights; Bellman–Ford is slower, works with negative weights and notices when a cycle of negative weight makes the question meaningless. Both rest on one fact, optimal substructure. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S01 — Optimal substructure, and Dijkstra equals Bellman–Ford on non-negative weights

**Statement.** If $s = v_0 \to v_1 \to \dots \to v_k$ is a shortest path from $s$ to $v_k$, then every prefix $v_0 \to \dots \to v_i$ is a shortest path from $s$ to $v_i$. Hence, when no negative cycle is reachable from $s$, the distances satisfy the Bellman equations

$$\delta(s, s) = 0, \qquad \delta(s, v) = \min_{(u, v) \in E} \big(\delta(s, u) + w(u, v)\big) \quad (v \ne s \text{ reachable}),$$

and $\delta(s, v) \le \delta(s, u) + w(u, v)$ holds on every edge. If every weight is non-negative, Dijkstra's algorithm, which settles the vertices in order of increasing distance, returns $\delta(s, \cdot)$; so does Bellman–Ford, and the two agree.

![Distances from Dijkstra against Bellman–Ford](figures/agreement.svg)

*Figure: for one random graph with 200 vertices and 800 edges of weights in $[0, 10]$, the distance to each reachable vertex from Dijkstra's algorithm (horizontal) and from Bellman–Ford (vertical), on the line $y = x$.*

**Assumptions and where they break.** The prefix property needs only that a shortest path exists, that is, no negative cycle on the way. Dijkstra's algorithm needs $w \ge 0$: once a vertex is settled its distance is final, which fails when a later negative edge could lead back to it with a smaller total (S02). Weights of 0 are allowed and are included in the checks.

**Proof outline.** If a prefix to $v_i$ were not shortest, replacing it by a shorter path to $v_i$ would give a shorter path to $v_k$ (cut and paste). For Dijkstra: let $u$ be the first vertex settled with a tentative distance $d(u) > \delta(s, u)$, and $y$ the first unsettled vertex on a shortest path to $u$, with predecessor $x$ already settled; then $d(y) = \delta(s, y) \le \delta(s, u) < d(u)$ because weights are non-negative, so $y$, not $u$, would have been taken first. See Cormen, Leiserson, Rivest and Stein, *Introduction to Algorithms*, 3rd edition, lemma 24.1 and theorem 24.6.

**Code.** `dijkstra` in `src/paths.c` keeps the tentative distances in a binary heap (a vertex may be pushed again when its distance falls; stale entries are skipped) and records each vertex's predecessor; `bellman_ford` relaxes every edge in rounds until a round changes nothing; `shortest_path` reads a path back from the predecessors.

**Numerical check.** `test_dijkstra_matches_bellman_ford`: on 200 random graphs with $n$ from 2 to 60 and weights in $[0, 10]$, both algorithms equal the Floyd–Warshall distances computed in the test, unreachable vertices included, and Bellman–Ford reports no negative cycle. `test_optimal_substructure`: on the same graphs $\delta(s, s) = 0$, no edge violates $\delta(s, v) \le \delta(s, u) + w(u, v)$, and along the path to every reachable vertex read from the predecessors of Dijkstra's algorithm the weight of every prefix equals the distance of its last vertex.

## S02 — Bellman–Ford with negative weights, in at most n − 1 rounds

**Statement.** Let no negative cycle be reachable from $s$. Starting from $d(s) = 0$ and $d(v) = +\infty$ otherwise, and relaxing every edge, $d(v) \leftarrow \min\big(d(v), d(u) + w(u, v)\big)$, in rounds, after round $i$ every vertex whose shortest path has at most $i$ edges has $d(v) = \delta(s, v)$. Since a shortest path has at most $n - 1$ edges, at most $n - 1$ rounds change anything and $d = \delta$ afterwards. The bound is attained: on the path $0 \to 1 \to \dots \to n - 1$ with its edges relaxed in reverse order, each round fixes one more vertex and all $n - 1$ rounds are needed; relaxed in order, one round suffices.

![Rounds of Bellman–Ford against the number of vertices](figures/rounds.svg)

*Figure: the number of rounds that changed a distance, for random graphs with negative weights and no negative cycle (dots) and for the path with its edges in reverse order (line $n - 1$), against $n$. Random graphs need far fewer rounds than the bound.*

**Assumptions and where they break.** The weights may be negative; only a negative cycle reachable from $s$ breaks the statement (S03). Dijkstra's algorithm does not apply here: it can settle a vertex too early, so `dijkstra` refuses a graph with a negative weight instead of returning wrong distances. The test graphs get negative weights without negative cycles by a potential $\phi$: $w(u, v) + \phi(u) - \phi(v)$ changes the weight of every path from $s$ to $v$ by $\phi(s) - \phi(v)$ and of every cycle by 0 (the reweighting of Johnson's algorithm, used here backwards).

**Proof outline.** By induction on $i$: if the shortest path to $v$ has $i$ edges and ends with $(u, v)$, its prefix to $u$ is shortest (S01) with $i - 1$ edges, so $d(u) = \delta(s, u)$ after round $i - 1$, and relaxing $(u, v)$ in round $i$ gives $d(v) \le \delta(s, u) + w(u, v) = \delta(s, v)$; $d$ never falls below $\delta$ because every value it takes is the weight of a real path. On the reversed path, in round $i$ only the edge $(i - 1, i)$ has a finite tail before it is relaxed. See Cormen et al., lemma 24.2.

**Code.** `bellman_ford` in `src/paths.c` counts the rounds that changed a distance and stops after the first round that changes nothing; `relax_passes` runs a given number of rounds without stopping and returns the distances; `dijkstra` returns $-1$ on a negative weight.

**Numerical check.** `test_bellman_ford_negative_weights`: on 200 random graphs with potential-shifted weights, Bellman–Ford equals Floyd–Warshall and equals Dijkstra's distances on the unshifted weights plus $\phi(s) - \phi(v)$, uses at most $n - 1$ rounds, `relax_passes` with $n - 1$ passes gives the same distances, and `dijkstra` refuses every graph that has a negative weight. `test_bellman_ford_rounds_bound_is_tight`: on the path with $n = 50$, reverse order takes exactly 49 rounds and forward order exactly 1.

## S03 — Negative cycles

**Statement.** Bellman–Ford, run for $n$ rounds, still changes a distance in round $n$ if and only if a cycle of negative weight is reachable from $s$. In that case following the predecessors from a vertex changed in round $n$ for $n$ steps lands on a cycle, and that cycle has negative weight; the distances of its vertices, and of every vertex reached through it, fall without bound as more rounds are run: if the cycle has $k$ edges, every $k$ further rounds lower each of its distances by at least the cycle weight, so $\delta = -\infty$ there and no shortest path exists.

![The smallest distance after each round, with and without a negative cycle](figures/negative-cycle.svg)

*Figure: the tentative distance of one vertex of a planted reachable cycle of weight $-1$ after each round, in a random graph with 33 vertices: it falls without bound, here by the cycle weight in every round because the three edges of the cycle are stored in their order around it. With that cycle given weight $+1$ the same distance settles at 1 after the first round.*

**Assumptions and where they break.** Only cycles reachable from $s$ count: a negative cycle elsewhere in the graph does not change any distance from $s$ and is not reported. A cycle of weight exactly 0 is not negative and does not prevent convergence. With floating-point weights a cycle whose weight is negative only by rounding could be reported; the test weights are not that close.

**Proof outline.** If no negative cycle is reachable, $d = \delta$ after $n - 1$ rounds (S02) and $d(v) \le d(u) + w(u, v)$ on every edge, so round $n$ changes nothing. Conversely, if a reachable cycle $v_0 \to \dots \to v_k = v_0$ has negative weight and no edge could be relaxed, summing $d(v_i) \le d(v_{i-1}) + w(v_{i-1}, v_i)$ around it gives $0 \le \sum w$, a contradiction. A vertex changed in round $n$ has a predecessor walk of $n$ steps, which must repeat a vertex; a cycle in the predecessor graph has negative weight (Cormen et al., lemma 24.16 and theorem 24.4).

**Code.** `bellman_ford` in `src/paths.c` returns 1 when round $n$ still changes a distance; `negative_cycle` runs it and returns the vertices of the cycle found by following the predecessors; `relax_passes` gives the distances after a fixed number of rounds.

**Numerical check.** `test_negative_cycle_detection`: on 300 random graphs with weights in $[-k, 10]$, $k = 0, \dots, 9$ in turn, the flag of `bellman_ford` equals the Floyd–Warshall criterion "some vertex reachable from $s$ lies on a negative cycle" ($D_{vv} < 0$), and each answer occurs at least 30 times; for every flagged graph the cycle of `negative_cycle` consists of edges of the graph and has negative weight, and the distance of every vertex of that cycle after $2n$ passes is below its distance after $n$ passes (the smallest distance over all vertices need not fall: it can sit at a vertex that the cycle does not reach); a planted cycle of weight $-1$ unreachable from $s$, and a reachable cycle of weight 0, are not flagged.
