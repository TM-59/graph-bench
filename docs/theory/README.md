# Theory handbook

Why the program is correct, from the repository alone: every theorem the code relies on, each stated in Markdown **with a figure**, its assumptions, a proof outline or a reference, the place in the code that implements it, and the test that checks it numerically within a stated tolerance.

- Conventions: a directed graph $G = (V, E)$ has $n = \lvert V \rvert$ vertices numbered $0, \dots, n - 1$ and $m = \lvert E \rvert$ edges with real weights $w(u, v)$; the weight of a path is the sum of its edge weights; $\delta(s, v)$ is the smallest weight of a path from the source $s$ to $v$, $+\infty$ when there is none and $-\infty$ when a path can pass through a cycle of negative weight.
- The test graphs are random (a fixed seed, no self-loops, no parallel edges) and the reference distances are computed in the tests by the Floyd–Warshall algorithm, independently of `src/paths.c`.
- Figures and the numbers quoted in the text are produced by the code itself: `make theory-figs` rewrites [figures/](figures/) and [figures/values.md](figures/values.md).
- `make theory-check` fails when a statement has no figure, a link or figure is broken, a referenced function or test no longer exists, or a public function is missing from the tables below.

## Pages

1. [Shortest paths: Dijkstra and Bellman–Ford](01-shortest-paths.md) — optimal substructure, Dijkstra on non-negative weights, Bellman–Ford in at most $n - 1$ rounds, negative cycles

## How the pieces depend on each other

```mermaid
flowchart TD
    S01["S01 optimal substructure; Dijkstra = Bellman-Ford on non-negative weights"] --> S02["S02 Bellman-Ford with negative weights: at most n - 1 rounds, tight"]
    S02 --> S03["S03 Bellman-Ford flags exactly the negative cycles reachable from s"]
```

## Coverage: statement → page → figure → code → test

| ID | Statement | Page | Figure | Code | Test |
|---|---|---|---|---|---|
| S01 | Optimal substructure: every prefix of a shortest path is a shortest path, so $\delta(s, s) = 0$ and $\delta(s, v) = \min_{(u, v) \in E} \big(\delta(s, u) + w(u, v)\big)$; on non-negative weights Dijkstra's algorithm and Bellman–Ford both return $\delta$ | [1](01-shortest-paths.md) | `figures/agreement.svg` | `src/paths.c#dijkstra`, `src/paths.c#bellman_ford`, `src/paths.c#shortest_path` | `tests/test_paths.c#test_dijkstra_matches_bellman_ford`, `tests/test_paths.c#test_optimal_substructure` |
| S02 | With negative weights but no negative cycle reachable from $s$, Bellman–Ford returns $\delta$ after at most $n - 1$ rounds of relaxing every edge, and a path whose edges are stored in reverse order needs all $n - 1$; Dijkstra's algorithm does not apply | [1](01-shortest-paths.md) | `figures/rounds.svg` | `src/paths.c#bellman_ford`, `src/paths.c#relax_passes`, `src/paths.c#dijkstra` | `tests/test_paths.c#test_bellman_ford_negative_weights`, `tests/test_paths.c#test_bellman_ford_rounds_bound_is_tight` |
| S03 | Bellman–Ford reports a negative cycle if and only if one is reachable from $s$; the predecessors then contain a cycle of negative weight, and the distances of its vertices keep falling as more rounds are run | [1](01-shortest-paths.md) | `figures/negative-cycle.svg` | `src/paths.c#bellman_ford`, `src/paths.c#negative_cycle`, `src/paths.c#relax_passes` | `tests/test_paths.c#test_negative_cycle_detection` |

## Checks and tolerances

Distances are sums of at most $n - 1$ edge weights of size at most 10, so two exact computations can differ only by rounding; "equal" below means $\lvert a - b \rvert \le 10^{-9}(1 + \lvert b \rvert)$ and the same pattern of unreachable vertices.

| Test | What is compared | Tolerance |
|---|---|---|
| `test_dijkstra_matches_bellman_ford` | on 200 random graphs with $2 \le n \le 60$ and weights in $[0, 10]$ (one in ten edges of weight 0): Dijkstra and Bellman–Ford against Floyd–Warshall from a random source; Bellman–Ford reports no negative cycle | equal; exact |
| `test_optimal_substructure` | on the same graphs: $\delta(s, s) = 0$, $\delta(s, v) \le \delta(s, u) + w(u, v)$ on every edge, and along the path to every reachable $v$ read from the predecessors, the weight of every prefix equals the distance of its last vertex | $\varepsilon (1 + \lvert \delta \rvert)$ with $\varepsilon = 10^{-9}$ |
| `test_bellman_ford_negative_weights` | on 200 random graphs whose weights $w(u, v) + \phi(u) - \phi(v)$ (with $w \in [0, 10]$, $\phi \in [0, 20]$) are often negative but leave every cycle weight unchanged: Bellman–Ford against Floyd–Warshall and against Dijkstra on $w$ plus $\phi(s) - \phi(v)$; at most $n - 1$ rounds; `relax_passes` with $n - 1$ passes gives the same distances; Dijkstra refuses the negative weights | equal; exact; equal; exact |
| `test_bellman_ford_rounds_bound_is_tight` | the path $0 \to 1 \to \dots \to n - 1$ with $n = 50$: rounds with the edges stored in reverse order and in order | exactly $n - 1 = 49$ and 1 |
| `test_negative_cycle_detection` | on 300 random graphs with weights in $[-k, 10]$, $k = 0, 1, \dots, 9$ in turn: the flag of Bellman–Ford against "some $v$ reachable from $s$ has a negative Floyd–Warshall diagonal entry"; both answers occur at least 30 times; when flagged, the cycle from `negative_cycle` uses edges of the graph and has negative weight, and the distance of every vertex of that cycle after $2n$ passes is below its distance after $n$ passes; a planted cycle of weight $-1$ unreachable from $s$ and one of weight 0 are not flagged | exact |
| `test_worse_keeps_nan` | the helper `worse` that folds the largest error: `worse(NaN, 1)` and `worse(1, NaN)` are NaN, so an error seeded with NaN for a refused call stays NaN; `worse(1, 2)` and `worse(2, 1)` are 2 | exact |

## Public functions that state no law

These are plumbing; they appear here so that the check can tell "not a law" from "forgotten".

| Function | What it is |
|---|---|
| `src/paths.c#graph_init` | allocates an empty graph with room for a given number of edges |
| `src/paths.c#graph_free` | releases a graph |
| `src/paths.c#graph_add_edge` | appends one weighted edge |
| `src/paths.c#graph_random` | a random graph with a fixed seed, no self-loops and no parallel edges |
| `src/svg.c#svg_plot` | writes the line and point charts of this handbook (`make theory-figs`) |
