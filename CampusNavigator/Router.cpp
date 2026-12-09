#include "Router.h"

int walkingMinutes(int distanceMetres) {
    return (distanceMetres + WALK_SPEED - 1) / WALK_SPEED;
}

RouteResult findShortestRoute(const Graph& graph, int src, int dst) {
    RouteResult result;
    result.found = false;
    result.length = 0;
    result.totalDistance = 0;

    if (!graph.isActive(src) || !graph.isActive(dst)) return result;

    int dist[MAX_LOCATIONS];
    int parent[MAX_LOCATIONS];
    bool done[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        dist[i] = INF;
        parent[i] = -1;
        done[i] = false;
    }

    MinHeap heap;
    dist[src] = 0;
    heap.insert(0, src);

    HeapItem item;
    while (heap.extractMin(item)) {            // nearest unvisited place
        int u = item.id;
        if (done[u]) continue;                 // old (outdated) heap entry
        done[u] = true;
        if (u == dst) break;                   // shortest route to dst is final

        for (Edge* e = graph.getEdges(u); e != NULL; e = e->next) {
            if (e->blocked) continue;          // skip closed roads
            int newDist = dist[u] + e->distance;
            if (newDist < dist[e->to]) {
                dist[e->to] = newDist;
                parent[e->to] = u;
                heap.insert(newDist, e->to);
            }
        }
    }

    if (dist[dst] == INF) return result;       // destination not reachable

    // Build the path backwards, then reverse it
    int temp[MAX_LOCATIONS];
    int n = 0;
    for (int v = dst; v != -1; v = parent[v]) temp[n++] = v;
    result.length = n;
    for (int i = 0; i < n; i++) result.path[i] = temp[n - 1 - i];
    result.totalDistance = dist[dst];
    result.found = true;
    return result;
}
