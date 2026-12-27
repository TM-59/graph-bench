# 6. The site percolation threshold

Switch the sites of a square lattice on at random, each with probability $p$. For small $p$ the occupied sites form small islands; above a sharp threshold $p_c$ one cluster crosses the lattice. No formula for the threshold of site percolation on the square lattice is known, so its value is itself the result of computations. Every measured number quoted here is taken from [figures/values.md](figures/values.md), which `make theory-figs` regenerates.

## S09 — The threshold from finite-size scaling

**Statement.** Let $R_L(p)$ be the probability that the occupied sites of an $L \times L$ square connect its top row with its bottom row through nearest neighbours. As $L \to \infty$, $R_L(p)$ tends to 0 for $p < p_c$ and to 1 for $p > p_c$ with

$$p_c = 0.59274605\ldots$$

Near the threshold $R_L(p)$ depends on $(p - p_c) L^{1/\nu}$ only, with $\nu = 4/3$. Hence the mean threshold of the finite lattices approaches $p_c$ as

$$\langle p \rangle_L = \int_0^1 \big(1 - R_L(p)\big)\, dp = p_c + A\, L^{-1/\nu} + \dots,$$

the standard deviation $\sigma_L$ of the threshold falls like $L^{-1/\nu} = L^{-3/4}$, and $R_L(p_c)$ tends to $1/2$ on the square.

![Spanning probability against the occupation probability](figures/spanning.svg)

*Figure: the share of samples that span at a given occupation, for $L = 16$, 32, 64 and 128. The curves get steeper with $L$ and cross close to $p_c$ (dashed line) at a height close to $1/2$.*

![Mean threshold against the size of the lattice](figures/threshold.svg)

*Figure: the mean threshold $\langle p \rangle_L$ against $L^{-3/4}$ (dots), the weighted straight line through the four points and the reference value of $p_c$. The line meets the axis at the estimate of $p_c$.*

**Assumptions and where they break.** The sites are independent and joined to their four nearest neighbours; with diagonal neighbours the threshold is $1 - p_c$, and for the edges of the lattice instead of its sites it is exactly $1/2$. The exponent $\nu = 4/3$ and the limit $1/2$ of $R_L(p_c)$ are proved for the triangular lattice and rest on universality for the square one. The scaling holds for large $L$; corrections of higher order bend the line at small $L$, which is why the sizes start at 16.

**Proof outline.** Occupy the sites one after another in random order and let $k$ be the number of occupied sites when the top first meets the bottom. For a lattice with $N = L^2$ sites whose occupation $p$ grows from 0 to 1, the $k$-th site in order appears on average at $p = k / (N + 1)$, so $\langle p \rangle_L = \langle k \rangle / (N + 1)$ without any grid in $p$. If $R_L(p) = \Phi\big((p - p_c) L^{1/\nu}\big)$, substituting in the integral gives the shift $A L^{-1/\nu}$ and the width of the distribution scales in the same way. Reference value: Jacobsen, "Critical points of Potts and O(N) models from eigenvalue identities in periodic Temperley–Lieb algebras", *Journal of Physics A* 48 (2015) 454003, $p_c = 0.59274605079210(2)$. Algorithm: Newman and Ziff, *Physical Review Letters* 85 (2000) 4104–4107. Scaling: Stauffer and Aharony, *Introduction to Percolation Theory*, 2nd edition, chapter 4. The value $1/2$: Cardy, *Journal of Physics A* 25 (1992) L201–L206.

**Code.** `site_order` in `src/percolation.c` shuffles the sites; `spanning_count` occupies them in that order, merges neighbouring clusters with a union–find forest that has one extra node above the top row and one below the bottom row, and returns $k$; `line_at_zero` is the weighted least-squares line that extrapolates to $L = \infty$.

**Numerical check.** `test_spanning_count`: on 300 random orders with $L$ from 1 to 12, a flood fill in the test finds a crossing with $k$ occupied sites and none with $k - 1$; over all 24 orders of the $2 \times 2$ lattice the mean of $k / 5$ is $8/15$, the integral of $1 - 2p^2 + p^4$. `test_threshold`: with 4000 samples for each of $L = 16, 32, 64, 128$ the extrapolated threshold is within 0.5 % of $p_c$. `test_scaling`: on the same samples the slope of $\log \sigma_L$ against $\log L$ is within 10 % of $-3/4$, and the share of samples that span at $p_c$ is within 0.05 of $1/2$ for $L = 64$ and $L = 128$. `test_line_at_zero`: the fit returns the intercept of points on a line.
