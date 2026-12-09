#include "Benchmark.h"
#include "HashTable.h"
#include "Router.h"
#include <chrono>

using namespace std::chrono;

void runHashVsLinear() {
    const int N = 100000;          // number of records
    const int SEARCHES = 1000;     // number of searches to time

    cout << "  Preparing " << N << " records...\n";
    HashTable table(200003);       // many buckets = short chains
    string* list = new string[N];  // plain list for linear search
    for (int i = 0; i < N; i++) {
        string key = "place_" + to_string(i);
        table.insert(key, i);
        list[i] = key;
    }

    int foundHash = 0, foundLinear = 0;

    // --- hash table search ---
    steady_clock::time_point t1 = steady_clock::now();
    for (int s = 0; s < SEARCHES; s++) {
        string key = "place_" + to_string(s * (N / SEARCHES));
        int value;
        if (table.search(key, value)) foundHash++;
    }
    steady_clock::time_point t2 = steady_clock::now();

    // --- linear search ---
    for (int s = 0; s < SEARCHES; s++) {
        string key = "place_" + to_string(s * (N / SEARCHES));
        for (int i = 0; i < N; i++) {
            if (list[i] == key) { foundLinear++; break; }
        }
    }
    steady_clock::time_point t3 = steady_clock::now();

    long long hashUs = duration_cast<microseconds>(t2 - t1).count();
    long long linearUs = duration_cast<microseconds>(t3 - t2).count();

    cout << "\n  Searching " << SEARCHES << " places in " << N << " records:\n";
    cout << "    Hash table : " << hashUs << " microseconds (found " << foundHash << ")\n";
    cout << "    Linear list: " << linearUs << " microseconds (found " << foundLinear << ")\n";
    if (hashUs < 1) hashUs = 1;
    cout << "    The hash table was about " << (linearUs / hashUs) << " times faster.\n";
    cout << "  Reason: hash search is O(1) on average, linear search is O(n).\n";

    delete[] list;
}

void runBfsVsDijkstra(const Graph& graph, int src, int dst) {
    const int REPEAT = 100000;
    int path[MAX_LOCATIONS];
    int len = 0;

    int roads = graph.bfsFewestStops(src, dst, path, len);
    RouteResult r = findShortestRoute(graph, src, dst);
    if (roads < 0 || !r.found) {
        cout << "  No route exists between these places, so they cannot be compared.\n";
        return;
    }

    volatile int sink = 0;   // stops the compiler from removing the loops

    steady_clock::time_point t1 = steady_clock::now();
    for (int i = 0; i < REPEAT; i++) sink = sink + graph.bfsFewestStops(src, dst, path, len);
    steady_clock::time_point t2 = steady_clock::now();
    for (int i = 0; i < REPEAT; i++) sink = sink + findShortestRoute(graph, src, dst).totalDistance;
    steady_clock::time_point t3 = steady_clock::now();

    long long bfsNs = duration_cast<nanoseconds>(t2 - t1).count();
    long long dijNs = duration_cast<nanoseconds>(t3 - t2).count();

    cout << "\n  Each algorithm was run " << REPEAT << " times:\n";
    cout << "    BFS      : " << bfsNs / 1000 << " microseconds total, about "
         << bfsNs / REPEAT << " ns per run (fewest stops = " << roads << " roads)\n";
    cout << "    Dijkstra : " << dijNs / 1000 << " microseconds total, about "
         << dijNs / REPEAT << " ns per run (shortest distance = " << r.totalDistance << " m)\n";
    cout << "  BFS is simpler (O(V + E)) but ignores distances. Dijkstra is O((V + E) log V)\n";
    cout << "  but finds the shortest distance. Their routes can be different.\n";
}
