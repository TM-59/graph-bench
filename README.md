# graph-bench

Discrete mathematics, graphs and optimisation in C11: colouring, shortest paths, percolation and linear programming, each theorem checked numerically.

Plain C11 with only `libm`. Every theorem the code relies on is stated in the theory handbook ([docs/theory](docs/theory/README.md)) with its assumptions, a proof outline or a reference, a figure, the function that implements it and the test that checks it numerically.

## Models

### Shortest paths: Dijkstra and Bellman–Ford

Both algorithms compute the distances $\delta(s, v)$ from one source on a weighted directed graph. They rest on optimal substructure: every prefix of a shortest path is a shortest path. Dijkstra's algorithm (binary heap) needs non-negative weights; Bellman–Ford relaxes every edge in rounds, needs at most $n - 1$ of them, and reports a negative cycle reachable from the source when round $n$ still changes a distance. Both are compared with the Floyd–Warshall algorithm written out in the tests ([src/paths.c](src/paths.c), theory in [docs/theory/01-shortest-paths.md](docs/theory/01-shortest-paths.md)).

![Rounds of Bellman–Ford against the number of vertices](docs/theory/figures/rounds.svg)

![Distance of a vertex on a planted cycle after each round](docs/theory/figures/negative-cycle.svg)

What `make test` compares with theory (measured on the current code; random graphs from fixed seeds):

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Dijkstra and Bellman–Ford against Floyd–Warshall, 200 graphs with weights in $[0, 10]$ (2539 reachable vertices) | largest relative difference $3.4 \times 10^{-16}$ | equal distances, same unreachable vertices | $1 \times 10^{-9}$ |
| Optimal substructure along the paths read from the predecessors | 11092 prefixes, 0 violations | every prefix weight equals the distance of its last vertex | $1 \times 10^{-9}$ |
| Bellman–Ford on 200 graphs with negative weights and no negative cycle (185 with a negative weight) | largest relative difference $1.9 \times 10^{-15}$ from Dijkstra on the unshifted weights; at most $n - 1$ rounds | $\delta_h(s, v) = \delta_g(s, v) + \phi(s) - \phi(v)$ | $1 \times 10^{-9}$ |
| Rounds on the path $0 \to \dots \to 49$ | 49 with the edges in reverse order, 1 in order | the bound $n - 1$ is attained | exact |
| Negative-cycle flag on 300 graphs with weights in $[-k, 10]$ | agrees with Floyd–Warshall on 300 of 300 (118 with a reachable negative cycle, 182 without) | flagged if and only if a negative cycle is reachable | exact |

Random graphs need few rounds: at most 8 for $n \le 100$ and $m = 3n$, against the bound 99 that the reversed path attains.

### Maximum flow and minimum cut

The largest flow a network with capacities carries from a source to a sink equals the smallest capacity of a set of edges that separates them (Ford and Fulkerson). The model augments along shortest residual paths and returns the flow and the cut it proves optimal; the test finds the minimum cut again by going through all of them ([src/flow.c](src/flow.c), theory in [docs/theory/02-max-flow.md](docs/theory/02-max-flow.md)).

![Capacity of every cut of a network and the value of the maximum flow](docs/theory/figures/max-flow.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Flow value on 300 random networks with integer capacities, $n \le 10$ | equal to the minimum over all $2^{n-2}$ cuts on 300 of 300 | max flow = min cut | exact |
| The same with real capacities, 100 networks | largest relative difference $2.1 \times 10^{-16}$ | max flow = min cut | $1 \times 10^{-12}$ |

### Colouring and Brooks' theorem

A connected graph with largest degree $\Delta$ can be coloured with $\Delta$ colours unless it is complete or a cycle of odd length (Brooks). The chromatic number is computed exactly by backtracking ([src/colouring.c](src/colouring.c), theory in [docs/theory/03-colouring.md](docs/theory/03-colouring.md)).

![Chromatic number against the largest degree](docs/theory/figures/brooks.svg)

### Euler and Hamilton paths

A connected graph has a walk that uses every edge once exactly when 0 or 2 of its degrees are odd; a cycle through every vertex is guaranteed when all degrees are at least $n / 2$ (Dirac, Ore). Hierholzer's algorithm and a search over the sets of vertices are compared with both statements ([src/walks.c](src/walks.c), theory in [docs/theory/04-euler-hamilton.md](docs/theory/04-euler-hamilton.md)).

![Share of graphs with a Hamilton cycle against the smallest degree](docs/theory/figures/hamilton.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Chromatic number of all 1099 labelled graphs with $n \le 5$ | equal to the smallest number of colours found by trying every assignment | — | exact |
| All 27476 connected labelled graphs with $n \le 6$, 500 random ones with $n \le 16$ | $\chi \le \Delta$ except for 18 small graphs, all complete or odd cycles | Brooks' theorem | exact |
| Euler path on all 33867 labelled graphs with $n \le 6$ | found on 16970, exactly those with connected edges and 0 or 2 odd degrees | the degree condition | exact |
| Hamilton cycle on the 2075 graphs with $3 \le n \le 6$ that satisfy Ore's condition | found on all | Ore's theorem | exact |
| $K_{k, k+1}$, $k \le 6$, smallest degree $(n - 1)/2$ | no Hamilton cycle | Dirac's bound is sharp | exact |

### Small Ramsey numbers

Every colouring of the edges of $K_6$ in two colours has a triangle of one colour, and one colouring of $K_5$, a pentagon with its pentagram, has none: $R(3, 3) = 6$. A complete search counts the colourings without such a triangle and also shows $R(3, 4) = 9$ ([src/ramsey.c](src/ramsey.c), theory in [docs/theory/05-ramsey.md](docs/theory/05-ramsey.md)).

![The colouring of K5 without a triangle of one colour](docs/theory/figures/ramsey-k5.svg)

### Site percolation

Sites of a square lattice are occupied in random order until the top row meets the bottom row. The mean occupation at that moment, extrapolated from four lattice sizes with the exponent $-3/4$, estimates the threshold $p_c$ ([src/percolation.c](src/percolation.c), theory in [docs/theory/06-percolation.md](docs/theory/06-percolation.md)).

![Spanning probability against the occupation probability](docs/theory/figures/spanning.svg)

| Check | Measured | Theory | Tolerance |
|---|---|---|---|
| Colourings of $K_1, \dots, K_6$ without a triangle of one colour | 1, 2, 6, 18, 12, 0, equal to the count over all $2^{n(n-1)/2}$ | $R(3, 3) = 6$ | exact |
| Colourings without a red $K_3$ and a blue $K_4$ | 17640 for $K_8$, 0 for $K_9$ | $R(3, 4) = 9$ | exact |
| Fewest triangles of one colour in $K_5$, $K_6$, $K_7$ | 0, 2, 4 | Goodman's bound | exact |
| Threshold from $L = 16, 32, 64, 128$, 4000 samples each | 0.593512, relative difference $1.3 \times 10^{-3}$ | $p_c = 0.592746$ | 0.5 % |
| Exponent of the width of the threshold | $-0.682$, off by 9.1 % | $-1/\nu = -3/4$ for $L \to \infty$ | 10 % |
| Spanning probability at $p_c$, $L = 64$ and 128 | 0.4988 and 0.5002 | $1/2$ | 0.05 |

The width exponent passes only narrowly: at these sizes it is still 9.1 % from its limit.

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory (a few seconds)
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Discrete mathematics, graphs and optimisation: Linear programming and duality, Convex optimisation convergence, Random graphs and the giant component.

## License

MIT, see [LICENSE](LICENSE).
