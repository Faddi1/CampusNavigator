// Router.h - MODULE 2 (Abeeha): Dijkstra's shortest path using the MinHeap.
#ifndef ROUTER_H
#define ROUTER_H

#include "Graph.h"
#include "MinHeap.h"

struct RouteResult {
    bool found;
    int path[MAX_LOCATIONS];   // locations from start to end
    int length;                // number of locations in the path
    int totalDistance;         // in metres
};

// Finds the shortest (by distance) route. Blocked roads are skipped.
// Time: O((V + E) log V) because the heap gives the nearest place in O(log V).
RouteResult findShortestRoute(const Graph& graph, int src, int dst);

// Converts a distance in metres to walking minutes (rounded up).
int walkingMinutes(int distanceMetres);

#endif
