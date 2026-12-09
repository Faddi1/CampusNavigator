#include "Graph.h"

Graph::Graph() {}

Graph::~Graph() {
    clear();
}

// Frees all roads and empties all locations
void Graph::clear() {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        Edge* cur = vertices[i].head;
        while (cur != NULL) {
            Edge* nextEdge = cur->next;
            delete cur;
            cur = nextEdge;
        }
        vertices[i].head = NULL;
        vertices[i].active = false;
        vertices[i].name = "";
    }
}

bool Graph::isActive(int id) const {
    return id >= 0 && id < MAX_LOCATIONS && vertices[id].active;
}

string Graph::getName(int id) const {
    if (!isActive(id)) return "";
    return vertices[id].name;
}

Edge* Graph::getEdges(int id) const {
    if (!isActive(id)) return NULL;
    return vertices[id].head;
}

// Uses the first empty slot as the new location ID
int Graph::addLocation(const string& name) {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (!vertices[i].active) {
            vertices[i].active = true;
            vertices[i].name = name;
            vertices[i].head = NULL;
            return i;
        }
    }
    return -1;   // map is full
}

bool Graph::addLocationWithId(int id, const string& name) {
    if (id < 0 || id >= MAX_LOCATIONS || vertices[id].active) return false;
    vertices[id].active = true;
    vertices[id].name = name;
    vertices[id].head = NULL;
    return true;
}

// Remove an edge a->b from the list of a
void Graph::removeEdge(int a, int b) {
    Edge* prev = NULL;
    Edge* cur = vertices[a].head;
    while (cur != NULL) {
        if (cur->to == b) {
            if (prev == NULL) vertices[a].head = cur->next;
            else prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// Removing a location also removes every road connected to it
bool Graph::removeLocation(int id) {
    if (!isActive(id)) return false;
    Edge* cur = vertices[id].head;
    while (cur != NULL) {
        removeEdge(cur->to, id);        // remove the opposite edge
        Edge* nextEdge = cur->next;
        delete cur;
        cur = nextEdge;
    }
    vertices[id].head = NULL;
    vertices[id].active = false;
    vertices[id].name = "";
    return true;
}

Edge* Graph::findEdge(int a, int b) const {
    if (!isActive(a)) return NULL;
    for (Edge* cur = vertices[a].head; cur != NULL; cur = cur->next)
        if (cur->to == b) return cur;
    return NULL;
}

// Insert at the front of both lists: O(1) (plus a check for duplicates)
bool Graph::addRoad(int a, int b, int distance) {
    if (!isActive(a) || !isActive(b) || a == b || distance <= 0) return false;
    if (findEdge(a, b) != NULL) return false;      // road already exists
    vertices[a].head = new Edge(b, distance, vertices[a].head);
    vertices[b].head = new Edge(a, distance, vertices[b].head);
    return true;
}

bool Graph::removeRoad(int a, int b) {
    if (findEdge(a, b) == NULL) return false;
    removeEdge(a, b);
    removeEdge(b, a);
    return true;
}

bool Graph::setBlocked(int a, int b, bool blocked) {
    Edge* e1 = findEdge(a, b);
    Edge* e2 = findEdge(b, a);
    if (e1 == NULL || e2 == NULL) return false;
    e1->blocked = blocked;
    e2->blocked = blocked;
    return true;
}

bool Graph::hasRoad(int a, int b) const { return findEdge(a, b) != NULL; }

bool Graph::isBlocked(int a, int b) const {
    Edge* e = findEdge(a, b);
    return e != NULL && e->blocked;
}

int Graph::getDistance(int a, int b) const {
    Edge* e = findEdge(a, b);
    if (e == NULL) return -1;
    return e->distance;
}

int Graph::getLocationCount() const {
    int count = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++)
        if (vertices[i].active) count++;
    return count;
}

int Graph::getRoadCount() const {
    int edges = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++)
        if (vertices[i].active)
            for (Edge* e = vertices[i].head; e != NULL; e = e->next) edges++;
    return edges / 2;      // every road is stored twice
}

// Prints the adjacency list
void Graph::display() const {
    if (getLocationCount() == 0) {
        cout << "  The map is empty.\n";
        return;
    }
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (!vertices[i].active) continue;
        cout << "  [" << i << "] " << vertices[i].name << "\n";
        if (vertices[i].head == NULL) cout << "        (no roads)\n";
        for (Edge* e = vertices[i].head; e != NULL; e = e->next) {
            cout << "        -> " << vertices[e->to].name << " (" << e->distance << " m)";
            if (e->blocked) cout << "  [BLOCKED]";
            cout << "\n";
        }
    }
    cout << "  Total: " << getLocationCount() << " locations, " << getRoadCount() << " roads.\n";
}

// ---------------- BFS ----------------
// Visits places level by level, so the first time we reach the destination
// we have used the smallest number of roads. Time: O(V + E)
int Graph::bfsFewestStops(int src, int dst, int path[], int& pathLen) const {
    pathLen = 0;
    if (!isActive(src) || !isActive(dst)) return -1;

    int parent[MAX_LOCATIONS];
    bool visited[MAX_LOCATIONS];
    int queue[MAX_LOCATIONS];           // simple array queue (each place enters once)
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        parent[i] = -1;
        visited[i] = false;
    }

    int head = 0, tail = 0;
    visited[src] = true;
    queue[tail++] = src;

    while (head < tail) {
        int u = queue[head++];
        if (u == dst) break;
        for (Edge* e = vertices[u].head; e != NULL; e = e->next) {
            if (e->blocked) continue;               // blocked roads cannot be used
            if (!visited[e->to]) {
                visited[e->to] = true;
                parent[e->to] = u;
                queue[tail++] = e->to;
            }
        }
    }

    if (!visited[dst]) return -1;                   // no route

    // Build the path from destination back to source, then reverse it
    int temp[MAX_LOCATIONS];
    int n = 0;
    for (int v = dst; v != -1; v = parent[v]) temp[n++] = v;
    pathLen = n;
    for (int i = 0; i < n; i++) path[i] = temp[n - 1 - i];
    return n - 1;
}

// ---------------- DFS ----------------
// Goes as deep as possible along unblocked roads and collects reachable places.
void Graph::dfs(int v, bool visited[], int component[], int& count) const {
    visited[v] = true;
    component[count++] = v;
    for (Edge* e = vertices[v].head; e != NULL; e = e->next)
        if (!e->blocked && !visited[e->to])
            dfs(e->to, visited, component, count);
}

// Counts how many separate areas the campus has (blocked roads are ignored).
// If print is true, the places of each area are listed.
int Graph::countAreas(bool print) const {
    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++) visited[i] = false;

    int areas = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (vertices[i].active && !visited[i]) {
            int component[MAX_LOCATIONS];
            int count = 0;
            dfs(i, visited, component, count);
            areas++;
            if (print) {
                cout << "  Area " << areas << ": ";
                for (int j = 0; j < count; j++) {
                    cout << vertices[component[j]].name;
                    if (j < count - 1) cout << ", ";
                }
                cout << "\n";
            }
        }
    }
    return areas;
}

bool Graph::isConnected() const {
    return countAreas(false) <= 1;
}
