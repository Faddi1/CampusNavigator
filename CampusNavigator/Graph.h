// Graph.h - MODULE 1 (Ibrahim): Graph using an adjacency list.
// Each location (building) is a vertex. Each road is an edge with a distance.
// Roads are two-way, so every road is stored as two edges (A->B and B->A).
#ifndef GRAPH_H
#define GRAPH_H

#include "Utils.h"

// One road going out of a location (node of a linked list)
struct Edge {
    int to;           // the location at the other end
    int distance;     // length in metres
    bool blocked;     // true if the road is closed (construction etc.)
    Edge* next;
    Edge(int t, int d, Edge* n) : to(t), distance(d), blocked(false), next(n) {}
};

// One location on the map
struct Vertex {
    string name;
    bool active;      // false = this slot is empty
    Edge* head;       // list of roads starting here
    Vertex() : active(false), head(NULL) {}
};

class Graph {
private:
    Vertex vertices[MAX_LOCATIONS];

    Edge* findEdge(int a, int b) const;
    void removeEdge(int a, int b);
    void dfs(int v, bool visited[], int component[], int& count) const;

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

public:
    Graph();
    ~Graph();

    // --- map management ---
    int  addLocation(const string& name);                 // returns new ID or -1
    bool addLocationWithId(int id, const string& name);   // used when loading a file
    bool removeLocation(int id);
    bool addRoad(int a, int b, int distance);             // O(1) insert + duplicate check
    bool removeRoad(int a, int b);
    bool setBlocked(int a, int b, bool blocked);

    // --- information ---
    bool isActive(int id) const;
    string getName(int id) const;
    Edge* getEdges(int id) const;           // first road of a location
    bool hasRoad(int a, int b) const;
    bool isBlocked(int a, int b) const;
    int  getDistance(int a, int b) const;   // -1 if there is no road
    int  getLocationCount() const;
    int  getRoadCount() const;
    void display() const;
    void clear();

    // --- algorithms ---
    // BFS: route with the fewest stops. Returns number of roads used, or -1.
    int  bfsFewestStops(int src, int dst, int path[], int& pathLen) const;
    // DFS: counts separate areas (connected parts) of the campus.
    int  countAreas(bool print) const;
    bool isConnected() const;
};

#endif
