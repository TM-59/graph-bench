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
| euler | n = 4, 0 odd vertices | 3 of 3 connected graphs |
| euler | n = 4, 2 odd vertices | 30 of 30 connected graphs |
| euler | n = 4, 4 odd vertices | 0 of 5 connected graphs |
| euler | n = 5, 0 odd vertices | 38 of 38 connected graphs |
| euler | n = 5, 2 odd vertices | 440 of 440 connected graphs |
| euler | n = 5, 4 odd vertices | 0 of 250 connected graphs |
| hamilton | n = 5, smallest degree 0 | 0 of 256 graphs |
| hamilton | n = 5, smallest degree 1 | 0 of 515 graphs |
| hamilton | n = 5, smallest degree 2 | 192 of 227 graphs |
| hamilton | n = 5, smallest degree 3 | 25 of 25 graphs |
| hamilton | n = 5, smallest degree 4 | 1 of 1 graphs |
| euler | n = 6, 0 odd vertices | 720 of 720 connected graphs |
| euler | n = 6, 2 odd vertices | 12030 of 12030 connected graphs |
| euler | n = 6, 4 odd vertices | 0 of 13020 connected graphs |
| euler | n = 6, 6 odd vertices | 0 of 934 connected graphs |
| hamilton | n = 6, smallest degree 0 | 0 of 5319 graphs |
| hamilton | n = 6, smallest degree 1 | 0 of 15381 graphs |
| hamilton | n = 6, smallest degree 2 | 8220 of 10210 graphs |
| hamilton | n = 6, smallest degree 3 | 1782 of 1782 graphs |
| hamilton | n = 6, smallest degree 4 | 75 of 75 graphs |
| hamilton | n = 6, smallest degree 5 | 1 of 1 graphs |
| ramsey | colourings of K5 | 12 without a triangle of one colour; share with 0, 1, 2 such triangles: 0.011719, 0.253906, 0.263672 |
| ramsey | colourings of K6 | 0 without a triangle of one colour; share with 0, 1, 2 such triangles: 0.000000, 0.000000, 0.053711 |
| ramsey | colourings without a red K3 and a blue K4 | K8: 17640, K9: 0 |
| percolation | L = 16, 4000 samples | mean threshold 0.589805 +- 0.000876, deviation 0.055425 |
| percolation | L = 32, 4000 samples | mean threshold 0.591249 +- 0.000549, deviation 0.034704 |
| percolation | L = 64, 4000 samples | mean threshold 0.592578 +- 0.000344, deviation 0.021767 |
| percolation | L = 128, 4000 samples | mean threshold 0.592683 +- 0.000212, deviation 0.013398 |
| percolation | L to infinity | p_c = 0.593512 (reference 0.592746, relative difference 1.29e-03) |
