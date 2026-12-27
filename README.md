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

## Running

```sh
make               # build the tests and the figure generator
make test          # the models against theory (under a second)
make check         # build, tests and the theory handbook check
make theory-figs   # regenerate docs/theory/figures and values.md
make theory-check  # docs/theory against the code
```

Needs a C11 compiler and `make`; the handbook check needs Python 3 (standard library only).

## Planned models

Discrete mathematics, graphs and optimisation: Graph colouring and Brooks' theorem, Euler and Hamilton paths, Small Ramsey numbers, Site percolation threshold, Linear programming and duality, Convex optimisation convergence, Random graphs and the giant component.

## License

MIT, see [LICENSE](LICENSE).
