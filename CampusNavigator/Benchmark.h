// Benchmark.h - Speed comparison tests shown in the report.
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "Graph.h"

// Hash table search vs linear search on 100,000 records.
void runHashVsLinear();

// BFS vs Dijkstra on the current campus map (many repeated runs).
void runBfsVsDijkstra(const Graph& graph, int src, int dst);

#endif
