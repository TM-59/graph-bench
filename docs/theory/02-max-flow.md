# 2. Maximum flow and minimum cut

How much can a network carry from a source to a sink when every edge has a capacity? The answer is set by the narrowest place: a set of edges whose removal separates the two. The equality of the two numbers is the strong duality theorem of network flows. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S04 — Max-flow min-cut

**Statement.** Let $c(u, v) \ge 0$ be capacities on the edges of a directed graph and $s \ne t$ two vertices. A flow $f$ satisfies $0 \le f \le c$ on every edge and conserves the flow at every vertex except $s$ and $t$; its value $\lvert f \rvert$ is the net flow out of $s$. A cut is a set $S$ with $s \in S$, $t \notin S$, and its capacity $c(S)$ is the sum of $c(u, v)$ over the edges from $S$ to its complement. Then

$$\lvert f \rvert \le c(S) \quad \text{for every flow and every cut}, \qquad \max_f \lvert f \rvert = \min_S c(S).$$

If $f$ is maximum, the set $S$ of vertices reachable from $s$ in the residual network is a minimum cut: every edge leaving $S$ is full and every edge entering it is empty. With integer capacities there is a maximum flow with integer values.

![Capacity of every cut of a network and the value of the maximum flow](figures/max-flow.svg)

*Figure: the capacities of all 256 cuts of a random network with 10 vertices in increasing order (dots), and the value of the maximum flow (line). No cut is below the line, and the smallest cut lies on it.*

**Assumptions and where they break.** The capacities are finite and non-negative; `max_flow` refuses a negative capacity. The equality needs a maximum flow to exist, which holds because the flows form a compact set. The method of Ford and Fulkerson may fail to terminate on irrational capacities when it picks paths badly; taking a shortest augmenting path (Edmonds–Karp) bounds the number of augmentations by $nm/2$ whatever the capacities are.

**Proof outline.** Summing the conservation law over $S$ gives $\lvert f \rvert = f(S, \bar S) - f(\bar S, S) \le c(S)$. If the residual network has a path from $s$ to $t$, the flow can be increased along it, so a maximum flow has none. Let $S$ be the set reachable from $s$: an edge leaving $S$ must be full and an edge entering it empty, or its other end would be reachable, so $\lvert f \rvert = c(S)$. Augmenting an integer flow by an integer amount keeps it integer. See Ford and Fulkerson, "Maximal flow through a network", *Canadian Journal of Mathematics* 8 (1956) 399–404; Cormen, Leiserson, Rivest and Stein, *Introduction to Algorithms*, 3rd edition, theorems 26.6 and 26.8.

**Code.** `max_flow` in `src/flow.c` augments along shortest residual paths found by breadth-first search and returns the value, the flow on every edge and the set $S$; `cut_capacity` adds up the capacities of the edges that leave a set.

**Numerical check.** `test_flow_equals_minimum_cut`: on 300 random networks with 2 to 10 vertices and integer capacities the flow value equals the minimum of $c(S)$ over all $2^{n-2}$ cuts, enumerated in the test, and the cut returned by the model has the same capacity. `test_flow_is_feasible`: on the same networks the flow respects the capacities, is conserved, is an integer on every edge, fills the edges leaving $S$ and leaves the edges entering $S$ empty. `test_flow_real_capacities`: the equality holds on 100 networks with real capacities, and a negative capacity is refused.
