// Campus.h - Joins all four modules into ONE application.
//   Module 1 (Ibrahim): Graph        -> map, BFS, DFS
//   Module 2 (Abeeha) : MinHeap      -> Dijkstra, event ordering
//   Module 3 (Fawad)  : HashTable    -> fast search, file saving
//   Module 4 (Simra)  : Stack        -> undo, route history
#ifndef CAMPUS_H
#define CAMPUS_H

#include "Utils.h"
#include "Graph.h"
#include "HashTable.h"
#include "MinHeap.h"
#include "EventManager.h"
#include "Stack.h"
#include "Router.h"
#include "FileManager.h"

class Campus {
private:
    Graph graph;
    HashTable locNameTable;     // location name -> ID
    HashTable locIdTable;       // location ID   -> ID
    EventManager events;
    Stack undoStack;            // remembers actions for Undo
    Stack routeStack;           // remembers searched routes for Go Back
    int nowDate;                // current date (can be changed by the user)
    int nowTime;                // current time
    string dataFile;

    int  insertLocation(const string& name);   // graph + hash tables (no undo)
    bool eraseLocation(int id);                // graph + hash tables (no undo)
    void rebuildLocationTables();
    void printRoute(const int path[], int len, int total) const;
    void printEvent(const Event& ev) const;

public:
    Campus();

    // ---- Module 1: map ----
    bool addLocation(const string& name);
    bool removeLocation(int id);
    bool addRoad(int a, int b, int distance);
    bool removeRoad(int a, int b);
    bool blockRoad(int a, int b);
    bool unblockRoad(int a, int b);
    void showMap() const;
    void showLocationList() const;
    void checkConnectivity() const;
    string nameOf(int id) const;

    // ---- Module 2: routes and events ----
    void showShortestRoute(int from, int to, bool saveHistory);
    void showFewestStopsRoute(int from, int to, bool saveHistory);
    void routeToEvent(int eventId, int from);
    bool addEvent(const string& name, int venue, int date, int startTime);
    bool deleteEvent(int id);
    void showAllEvents() const;
    void showNextEvent() const;

    // ---- Module 3: lookup and files ----
    int  resolveLocation(const string& input) const;   // name or ID -> ID (or -1)
    void searchLocation(int id) const;
    void searchEventById(int id) const;
    void searchEventByName(const string& name) const;
    bool saveToFile(bool verbose);
    bool loadFromFile(bool verbose);
    void loadSampleData();
    void clearAll();

    // ---- Module 4: history ----
    void undoLast();
    void goBackRoute();
    void showRouteHistory() const;
    void showActionHistory() const;

    // ---- time ----
    void setCurrentTime(int date, int timeHHMM);
    string currentTimeText() const;

    // used by the speed comparison
    const Graph& getGraph() const { return graph; }
};

#endif
