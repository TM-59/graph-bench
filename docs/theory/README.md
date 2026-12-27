# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: a directed graph $G = (V, E)$ has $n = \lvert V \rvert$ vertices numbered $0, \dots, n - 1$ and $m = \lvert E \rvert$ edges with real weights $w(u, v)$; the weight of a path is the sum of its edge weights; $\delta(s, v)$ is the smallest weight of a path from the source $s$ to $v$, $+\infty$ when there is none and $-\infty$ when a path can pass through a cycle of negative weight.
- The test graphs are random (a fixed seed, no self-loops, no parallel edges) and the reference distances are computed in the tests by the Floyd–Warshall algorithm, independently of `src/paths.c`.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [Shortest paths: Dijkstra and Bellman–Ford](01-shortest-paths.md) — optimal substructure, Dijkstra on non-negative weights, Bellman–Ford in at most $n - 1$ rounds, negative cycles
2. [Maximum flow and minimum cut](02-max-flow.md) — the value of a maximum flow equals the capacity of a minimum cut
3. [Graph colouring and Brooks' theorem](03-colouring.md) — the chromatic number is at most the largest degree, except for complete graphs and odd cycles
4. [Euler and Hamilton paths](04-euler-hamilton.md) — an Euler path exists exactly with 0 or 2 odd degrees; large degrees force a Hamilton cycle
5. [Small Ramsey numbers](05-ramsey.md) — $R(3, 3) = 6$ and $R(3, 4) = 9$ by complete search, and Goodman's bound on triangles of one colour
6. [The site percolation threshold](06-percolation.md) — $p_c$ of the square lattice from finite-size scaling

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 optimal substructure; Dijkstra = Bellman-Ford on non-negative weights"] --> S02["S02 Bellman-Ford with negative weights: at most n - 1 rounds, tight"]
    S02 --> S03["S03 Bellman-Ford flags exactly the negative cycles reachable from s"]
    S04["S04 max flow = min cut"]
    S05["S05 Brooks: chi <= Delta unless complete or an odd cycle"]
    S06["S06 Euler path: 0 or 2 odd degrees"]
    S07["S07 Ore and Dirac: large degrees give a Hamilton cycle"]
    S08["S08 R(3,3) = 6, R(3,4) = 9"]
    S09["S09 site percolation: p_c = 0.592746 on the square lattice"]
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | Optimal substructure: every prefix of a shortest path is a shortest path, so $\delta(s, s) = 0$ and $\delta(s, v) = \min_{(u, v) \in E} \big(\delta(s, u) + w(u, v)\big)$; on non-negative weights Dijkstra's algorithm and Bellman–Ford both return $\delta$ | [1](01-shortest-paths.md) | `figures/agreement.svg` | `src/paths.c#dijkstra`, `src/paths.c#bellman_ford`, `src/paths.c#shortest_path` | `tests/test_paths.c#test_dijkstra_matches_bellman_ford`, `tests/test_paths.c#test_optimal_substructure` |
| S02 | With negative weights but no negative cycle reachable from $s$, Bellman–Ford returns $\delta$ after at most $n - 1$ rounds of relaxing every edge, and a path whose edges are stored in reverse order needs all $n - 1$; Dijkstra's algorithm does not apply | [1](01-shortest-paths.md) | `figures/rounds.svg` | `src/paths.c#bellman_ford`, `src/paths.c#relax_passes`, `src/paths.c#dijkstra` | `tests/test_paths.c#test_bellman_ford_negative_weights`, `tests/test_paths.c#test_bellman_ford_rounds_bound_is_tight` |
| S03 | Bellman–Ford reports a negative cycle if and only if one is reachable from $s$; the predecessors then contain a cycle of negative weight, and the distances of its vertices keep falling as more rounds are run | [1](01-shortest-paths.md) | `figures/negative-cycle.svg` | `src/paths.c#bellman_ford`, `src/paths.c#negative_cycle`, `src/paths.c#relax_passes` | `tests/test_paths.c#test_negative_cycle_detection` |
| S04 | The maximum value of a flow from $s$ to $t$ equals the minimum capacity of a cut that separates them; the vertices reachable from $s$ in the residual network form a minimum cut, and integer capacities have an integer maximum flow | [2](02-max-flow.md) | `figures/max-flow.svg` | `src/flow.c#max_flow`, `src/flow.c#cut_capacity` | `tests/test_flow.c#test_flow_equals_minimum_cut`, `tests/test_flow.c#test_flow_is_feasible`, `tests/test_flow.c#test_flow_real_capacities` |
| S05 | A connected simple graph with largest degree $\Delta$ has $\chi \le \Delta$, unless it is complete or a cycle of odd length, where $\chi = \Delta + 1$ | [3](03-colouring.md) | `figures/brooks.svg` | `src/colouring.c#chromatic_number`, `src/colouring.c#largest_degree` | `tests/test_colouring.c#test_chromatic_number`, `tests/test_colouring.c#test_brooks_small_graphs`, `tests/test_colouring.c#test_brooks_random_graphs` |
| S06 | A graph whose edges lie in one component has a walk that uses every edge once if and only if 0 or 2 of its vertices have odd degree | [4](04-euler-hamilton.md) | `figures/euler.svg` | `src/walks.c#euler_path` | `tests/test_walks.c#test_euler_path_iff_degrees`, `tests/test_walks.c#test_euler_path_by_search` |
| S07 | A simple graph with $n \ge 3$ vertices in which $\deg u + \deg v \ge n$ for all $u, v$ not joined has a cycle through every vertex; the smallest degree $(n - 1)/2$ is not enough | [4](04-euler-hamilton.md) | `figures/hamilton.svg` | `src/walks.c#hamilton_path` | `tests/test_walks.c#test_hamilton_by_permutations`, `tests/test_walks.c#test_ore_condition`, `tests/test_walks.c#test_dirac_bound_is_sharp` |
| S08 | Every colouring of the edges of $K_6$ in two colours has a triangle of one colour, and one of $K_5$ has none: $R(3, 3) = 6$; likewise $R(3, 4) = 9$; $K_6$ always has at least 2 such triangles and $K_7$ at least 4 | [5](05-ramsey.md) | `figures/ramsey-k5.svg`, `figures/ramsey-triangles.svg` | `src/ramsey.c#good_colourings`, `src/ramsey.c#one_colour_triangles` | `tests/test_ramsey.c#test_ramsey_3_3`, `tests/test_ramsey.c#test_ramsey_3_4`, `tests/test_ramsey.c#test_goodman_minimum` |
| S09 | Site percolation on the square lattice has its threshold at $p_c = 0.592746\ldots$; the mean threshold of an $L \times L$ square approaches it and its width falls like $L^{-3/4}$, and the spanning probability at $p_c$ tends to $1/2$ | [6](06-percolation.md) | `figures/spanning.svg`, `figures/threshold.svg` | `src/percolation.c#site_order`, `src/percolation.c#spanning_count`, `src/percolation.c#line_at_zero` | `tests/test_percolation.c#test_spanning_count`, `tests/test_percolation.c#test_line_at_zero`, `tests/test_percolation.c#test_threshold`, `tests/test_percolation.c#test_scaling` |

## Checks and tolerances

Distances are sums of at most $n - 1$ edge weights of size at most 10, so two exact computations can differ only by rounding; "equal" below means $\lvert a - b \rvert \le 10^{-9}(1 + \lvert b \rvert)$ and the same pattern of unreachable vertices.

| Test | What is compared | Tolerance |
|---|---|---|
| `test_dijkstra_matches_bellman_ford` | on 200 random graphs with $2 \le n \le 60$ and weights in $[0, 10]$ (one in ten edges of weight 0): Dijkstra and Bellman–Ford against Floyd–Warshall from a random source; Bellman–Ford reports no negative cycle | equal; exact |
| `test_optimal_substructure` | on the same graphs: $\delta(s, s) = 0$, $\delta(s, v) \le \delta(s, u) + w(u, v)$ on every edge, and along the path to every reachable $v$ read from the predecessors, the weight of every prefix equals the distance of its last vertex | $\varepsilon (1 + \lvert \delta \rvert)$ with $\varepsilon = 10^{-9}$ |
| `test_bellman_ford_negative_weights` | on 200 random graphs whose weights $w(u, v) + \phi(u) - \phi(v)$ (with $w \in [0, 10]$, $\phi \in [0, 20]$) are often negative but leave every cycle weight unchanged: Bellman–Ford against Floyd–Warshall and against Dijkstra on $w$ plus $\phi(s) - \phi(v)$; at most $n - 1$ rounds; `relax_passes` with $n - 1$ passes gives the same distances; Dijkstra refuses the negative weights | equal; exact; equal; exact |
| `test_bellman_ford_rounds_bound_is_tight` | the path $0 \to 1 \to \dots \to n - 1$ with $n = 50$: rounds with the edges stored in reverse order and in order | exactly $n - 1 = 49$ and 1 |
| `test_negative_cycle_detection` | on 300 random graphs with weights in $[-k, 10]$, $k = 0, 1, \dots, 9$ in turn: the flag of Bellman–Ford against "some $v$ reachable from $s$ has a negative Floyd–Warshall diagonal entry"; both answers occur at least 30 times; when flagged, the cycle from `negative_cycle` uses edges of the graph and has negative weight, and the distance of every vertex of that cycle after $2n$ passes is below its distance after $n$ passes; a planted cycle of weight $-1$ unreachable from $s$ and one of weight 0 are not flagged | exact |
| `test_flow_equals_minimum_cut` | on 300 random networks with $2 \le n \le 10$ and integer capacities in $[0, 11]$: the flow value against the minimum over all $2^{n-2}$ cuts and against the capacity of the returned cut; at least 150 networks carry a positive flow | exact |
| `test_flow_is_feasible` | on the same networks: $0 \le f \le c$, conservation, integer values, full edges out of $S$ and empty edges into it | exact |
| `test_flow_real_capacities` | on 100 networks with real capacities in $[0, 12]$: the flow value against the minimum over all cuts; a negative capacity is refused | $1 \times 10^{-12} (1 + c(S))$; exact |
| `test_chromatic_number` | on all 1099 labelled graphs with $n \le 5$: `chromatic_number` against the smallest $k$ with a proper assignment among all $k^n$; the returned colouring is proper | exact |
| `test_brooks_small_graphs` | on all 27476 connected labelled graphs with $n \le 6$ (the counts 1, 1, 4, 38, 728, 26704 are checked): $\chi \le \Delta$ except for the 18 complete graphs and odd cycles, which have $\chi = \Delta + 1$ | exact |
| `test_brooks_random_graphs` | on 500 connected random graphs with $7 \le n \le 16$, on $K_n$ ($\chi = n$) and on the cycles $C_n$ ($\chi = 2$ or 3), $3 \le n \le 15$ | exact |
| `test_euler_path_iff_degrees` | on all 33867 labelled graphs with $n \le 6$: Hierholzer's algorithm succeeds if and only if the edges are connected and at most 2 degrees are odd; each walk returned uses every edge once | exact |
| `test_euler_path_by_search` | on all labelled graphs with $n \le 5$: the answer against a search through all walks | exact |
| `test_hamilton_by_permutations` | on all labelled graphs with $n \le 6$: existence of a path and of a cycle against going through all $n!$ orders; each one returned visits every vertex once along edges | exact |
| `test_ore_condition` | all labelled graphs with $3 \le n \le 6$, and 200 random graphs with $7 \le n \le 12$, that satisfy Ore's condition have a Hamilton cycle | exact |
| `test_dirac_bound_is_sharp` | $K_{k, k+1}$ has a Hamilton path and no Hamilton cycle, $K_{k, k}$ has a cycle if and only if $k \ge 2$, for $k \le 6$ | exact |
| `test_ramsey_3_3` | the number of colourings of $K_n$, $n \le 6$, without a triangle of one colour, against a count over all $2^{n(n-1)/2}$; positive for $n \le 5$, 0 for $n = 6$ | exact |
| `test_ramsey_3_4` | a colouring of $K_8$ without a red triangle and a blue $K_4$ exists; for $K_9$ there is none | exact |
| `test_goodman_minimum` | Goodman's formula against the triangles counted one by one on every colouring of $K_3, \dots, K_6$; the minimum over all colourings of $K_5, K_6, K_7$ is 0, 2, 4 | exact |
| `test_spanning_count` | on 300 random orders with $L \le 12$: a flood fill finds a crossing with $k$ occupied sites and none with $k - 1$; the mean of $k/5$ over the 24 orders of the $2 \times 2$ lattice against $8/15$ | exact; $1 \times 10^{-12}$ (relative) |
| `test_line_at_zero` | the weighted fit on three points of $y = 3 + 2x$ | $1 \times 10^{-12}$ (relative) |
| `test_threshold` | the threshold extrapolated from $L = 16, 32, 64, 128$ with 4000 samples each against $p_c = 0.59274605$ | 0.5 % |
| `test_scaling` | on the same samples: the slope of $\log \sigma_L$ against $\log L$ against $-3/4$; the share of samples that span at $p_c$ against $1/2$ for $L = 64$ and 128 | 10 %; 0.05 (absolute) |
| `test_worse_keeps_nan` | the helper `worse` that folds the largest error: `worse(NaN, 1)` and `worse(1, NaN)` are NaN, so an error seeded with NaN for a refused call stays NaN; `worse(1, 2)` and `worse(2, 1)` are 2 | exact |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/paths.c#graph_init` | allocates an empty graph with room for a given number of edges |
| `src/paths.c#graph_free` | releases a graph |
| `src/paths.c#graph_add_edge` | appends one weighted edge |
| `src/paths.c#graph_random` | a random graph with a fixed seed, no self-loops and no parallel edges |
| `src/simple.c#simple_add_edge` | joins two vertices of a simple graph |
| `src/simple.c#simple_has_edge` | whether two vertices are joined |
| `src/simple.c#simple_degree` | the number of neighbours of a vertex |
| `src/simple.c#simple_connected` | whether every vertex can be reached from vertex 0 |
| `src/simple.c#simple_from_code` | the labelled graph whose edges are the bits of a number, to go through all graphs with $n$ vertices |
| `src/simple.c#simple_random` | a random simple graph with a fixed seed |
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
