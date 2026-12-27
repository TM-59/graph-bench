# 4. Euler and Hamilton paths

Two questions that sound alike: can a walk use every edge exactly once, and can a path visit every vertex exactly once? The first is answered by looking at the degrees; for the second no such criterion is known, only conditions that are enough. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S06 — Euler paths and the degree condition

**Statement.** A graph whose edges all lie in one component has a walk that uses every edge exactly once (an Euler path) if and only if it has 0 or 2 vertices of odd degree. With 0 the walk is closed; with 2 it starts at one odd vertex and ends at the other.

![Share of graphs with an Euler path against the number of odd vertices](figures/euler.svg)

*Figure: for every connected labelled graph with 4, 5 and 6 vertices, the share in which Hierholzer's algorithm finds an Euler path, against the number of vertices of odd degree. It is 1 for 0 and 2 odd vertices and 0 for 4 and 6.*

**Assumptions and where they break.** Vertices without edges do not matter, but two components with edges rule the walk out however the degrees are. The number of odd vertices is always even, because the degrees add up to twice the number of edges, so 1 and 3 never occur. A graph without edges has the empty walk.

**Proof outline.** Each passage of the walk through a vertex uses two edges, so only its two ends can have odd degree. Conversely, start at an odd vertex if there is one and walk along unused edges until stuck; by parity this happens only at the other odd vertex, or at the start when there is none. If edges are left, one of them touches the walk because the edges are connected; the walk from there closes up, and it is spliced in. See Hierholzer, "Ueber die Möglichkeit, einen Linienzug ohne Wiederholung und ohne Unterbrechung zu umfahren", *Mathematische Annalen* 6 (1873) 30–32; Diestel, *Graph Theory*, 5th edition, theorem 1.8.1.

**Code.** `euler_path` in `src/walks.c` runs Hierholzer's algorithm with a stack from an odd vertex, or from any vertex with an edge, and then looks at what came out: it walks the result again, removing each edge it passes, and reports success only when every step finds an edge that is still there and none is left. It never consults the degree condition.

**Numerical check.** `test_euler_path_iff_degrees`: on every labelled graph with up to 6 vertices, connected or not, the algorithm succeeds exactly when the edges lie in one component and 0 or 2 degrees are odd, and every walk it returns uses each edge once. `test_euler_path_by_search`: on every labelled graph with up to 5 vertices the answer agrees with a search through all walks written in the test.

## S07 — Hamilton cycles: the conditions of Dirac and Ore

**Statement.** Let $G$ be a simple graph with $n \ge 3$ vertices. If $\deg u + \deg v \ge n$ for every two vertices that are not joined (Ore), then $G$ has a cycle through every vertex exactly once. In particular this holds when every degree is at least $n / 2$ (Dirac). The bound cannot be lowered: for odd $n = 2k + 1$ the complete bipartite graph $K_{k, k+1}$ has smallest degree $k = (n - 1)/2$ and no such cycle.

![Share of graphs with a Hamilton cycle against the smallest degree](figures/hamilton.svg)

*Figure: the share of all labelled graphs with 5 and with 6 vertices that have a Hamilton cycle, against the smallest degree. From $n / 2$ on, that is from 3 in both cases, it is 1; below, some graphs have none.*

**Assumptions and where they break.** The conditions are sufficient, not necessary: a cycle of length $n \ge 5$ is its own Hamilton cycle although every degree is 2. The search takes a time and a memory of order $2^n$, so it serves for small graphs only.

**Proof outline.** Suppose the theorem fails and add edges as long as there is no Hamilton cycle. For two vertices $u, v$ not joined, adding $uv$ would create one, so there is a path $u = x_1, \dots, x_n = v$ through all vertices. The sets $\{i : u x_{i+1} \in E\}$ and $\{i : v x_i \in E\}$ lie in $\{1, \dots, n - 1\}$ and have together at least $n$ elements, so they share an $i$; then $x_1 \dots x_i\, x_n \dots x_{i+1}\, x_1$ is a Hamilton cycle, a contradiction. In $K_{k, k+1}$ a cycle alternates between the sides and cannot visit the larger one completely. See Ore, "Note on Hamilton circuits", *American Mathematical Monthly* 67 (1960) 55; Diestel, *Graph Theory*, 5th edition, theorem 10.1.1.

**Code.** `hamilton_path` in `src/walks.c` fills, for every set of vertices, the possible last vertices of a path through exactly that set (Held and Karp), and reads a path back; asked for a cycle, it starts at vertex 0 and keeps only last vertices joined to it.

**Numerical check.** `test_hamilton_by_permutations`: on every labelled graph with up to 6 vertices the existence of a path and of a cycle agrees with going through all orders of the vertices, and every path or cycle returned visits each vertex once along edges. `test_ore_condition`: every labelled graph with 3 to 6 vertices that satisfies Ore's condition has a Hamilton cycle, and so do 200 random graphs with 7 to 12 vertices that satisfy it. `test_dirac_bound_is_sharp`: $K_{k, k+1}$ has no Hamilton cycle for $k = 1, \dots, 6$, but it has a Hamilton path, and $K_{k, k}$ has a cycle for $k = 2, \dots, 6$.
