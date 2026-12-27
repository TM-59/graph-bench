# Measured values

Written by `make theory-figs` (tests/theory_figs.c); do not edit by hand.

Random graphs from fixed seeds, no self-loops and no parallel edges.

| Figure | Point | Value |
|---|---|---|
| agreement | n = 200, m = 800, source 0 | 194 reachable, largest distance 33.526014, largest difference 0.0e+00, Bellman-Ford rounds 7 |
| rounds | random graph, n = 20, m = 60 | 3 rounds (bound 19) |
| rounds | random graph, n = 40, m = 120 | 4 rounds (bound 39) |
| rounds | random graph, n = 60, m = 180 | 6 rounds (bound 59) |
| rounds | random graph, n = 80, m = 240 | 6 rounds (bound 79) |
| rounds | random graph, n = 100, m = 300 | 8 rounds (bound 99) |
| rounds | reversed path, n = 100 | 99 rounds (bound 99) |
| rounds | random graphs, n = 2..100 | at most 8 rounds |
| negative cycle | weight -1 | flagged 1; cycle of 3 vertices starting at 30; d(30) after 33, 66, 99 rounds = -32.0, -65.0, -98.0 |
| negative cycle | weight +1 | flagged 0; d(30) after 33, 66, 99 rounds = 1.0, 1.0, 1.0 |
| max flow | n = 10, m = 36, integer capacities | flow 28; 256 cuts from 28 to 96 |
| brooks | 400 random graphs, 14 complete graphs and odd cycles | chi <= Delta: 396; chi = Delta + 1: 18, of which random 4 |
