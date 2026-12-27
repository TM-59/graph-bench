/* Simple undirected graphs with at most 32 vertices, one bit per possible neighbour. */
#ifndef SIMPLE_H
#define SIMPLE_H

#include <stdint.h>

enum { SIMPLE_MAX = 32 };

/* Bit u of adj[v] is set when u and v are joined; adj is symmetric without loops. */
typedef struct {
    int n;
    uint32_t adj[SIMPLE_MAX];
} SimpleGraph;

/* Joins u and v; a loop is ignored. */
void simple_add_edge(SimpleGraph *g, int u, int v);

/* 1 when u and v are joined, 0 otherwise. */
int simple_has_edge(const SimpleGraph *g, int u, int v);

/* The number of neighbours of v. */
int simple_degree(const SimpleGraph *g, int v);

/* 1 when every vertex can be reached from vertex 0. */
int simple_connected(const SimpleGraph *g);

/* The labelled graph on n <= 8 vertices whose edges 01, 02, 12, 03, ... are the bits of code. */
SimpleGraph simple_from_code(int n, uint32_t code);

/* Each of the possible edges on n vertices is present with probability p, from a fixed seed. */
SimpleGraph simple_random(int n, double p, uint64_t seed);

#endif
