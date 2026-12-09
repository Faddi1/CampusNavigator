#include "Campus.h"

Campus::Campus() : locNameTable(101), locIdTable(101), dataFile("campus_data.txt") {
    getSystemDateTime(nowDate, nowTime);
}

string Campus::nameOf(int id) const {
    return graph.getName(id);
}

// =====================================================================
//  Private helpers: change graph + hash tables together (no undo record)
// =====================================================================
int Campus::insertLocation(const string& name) {
    int id = graph.addLocation(name);
    if (id < 0) return -1;
    locNameTable.insert(toLower(name), id);
    locIdTable.insert(to_string(id), id);
    return id;
}

bool Campus::eraseLocation(int id) {
    if (!graph.isActive(id)) return false;
    if (events.countAtVenue(id) > 0) return false;      // events still use it
    locNameTable.remove(toLower(graph.getName(id)));
    locIdTable.remove(to_string(id));
    return graph.removeLocation(id);
}

// After loading a file, the hash tables are filled again from the graph
void Campus::rebuildLocationTables() {
    locNameTable.clear();
    locIdTable.clear();
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (graph.isActive(i)) {
            locNameTable.insert(toLower(graph.getName(i)), i);
            locIdTable.insert(to_string(i), i);
        }
    }
}

// =====================================================================
//  MODULE 1 - Map management
// =====================================================================
bool Campus::addLocation(const string& name) {
    if (!isValidName(name)) {
        cout << "  Invalid name. Use 1-30 characters, no '|', and not only digits.\n";
        return false;
    }
    int existing;
    if (locNameTable.search(toLower(name), existing)) {
        cout << "  A location with this name already exists.\n";
        return false;
    }
    int id = insertLocation(name);
    if (id < 0) {
        cout << "  The map is full (maximum " << MAX_LOCATIONS << " locations).\n";
        return false;
    }
    undoStack.push(makeItem(ACT_ADD_LOCATION, id, 0, 0, 0, "", "Added location: " + name));
    cout << "  Location added: " << name << " (ID " << id << ")\n";
    return true;
}

bool Campus::removeLocation(int id) {
    if (!graph.isActive(id)) {
        cout << "  No such location.\n";
        return false;
    }
    if (events.countAtVenue(id) > 0) {
        cout << "  Cannot remove: events are planned at this location. Delete those events first.\n";
        return false;
    }
    string name = graph.getName(id);
    eraseLocation(id);
    // Old history may point to this location, so we clear it for safety.
    undoStack.clear();
    routeStack.clear();
    cout << "  Location removed: " << name << " (its roads were removed too).\n";
    cout << "  Note: undo history and route history were cleared.\n";
    return true;
}

bool Campus::addRoad(int a, int b, int distance) {
    if (!graph.isActive(a) || !graph.isActive(b)) { cout << "  Location not found.\n"; return false; }
    if (a == b) { cout << "  A road must connect two different places.\n"; return false; }
    if (graph.hasRoad(a, b)) { cout << "  A road between these places already exists.\n"; return false; }
    if (!graph.addRoad(a, b, distance)) { cout << "  Could not add the road.\n"; return false; }

    undoStack.push(makeItem(ACT_ADD_ROAD, a, b, distance, 0, "",
        "Added road: " + nameOf(a) + " <-> " + nameOf(b) + " (" + to_string(distance) + " m)"));
    cout << "  Road added: " << nameOf(a) << " <-> " << nameOf(b) << " (" << distance << " m)\n";
    return true;
}

bool Campus::removeRoad(int a, int b) {
    if (!graph.hasRoad(a, b)) { cout << "  There is no road between these places.\n"; return false; }
    int distance = graph.getDistance(a, b);
    int wasBlocked = graph.isBlocked(a, b) ? 1 : 0;
    graph.removeRoad(a, b);
    undoStack.push(makeItem(ACT_REMOVE_ROAD, a, b, distance, wasBlocked, "",
        "Removed road: " + nameOf(a) + " <-> " + nameOf(b)));
    cout << "  Road removed: " << nameOf(a) << " <-> " << nameOf(b) << "\n";
    return true;
}

bool Campus::blockRoad(int a, int b) {
    if (!graph.hasRoad(a, b)) { cout << "  There is no road between these places.\n"; return false; }
    if (graph.isBlocked(a, b)) { cout << "  This road is already blocked.\n"; return false; }
    graph.setBlocked(a, b, true);
    undoStack.push(makeItem(ACT_BLOCK_ROAD, a, b, 0, 0, "",
        "Blocked road: " + nameOf(a) + " <-> " + nameOf(b)));
    cout << "  Road blocked: " << nameOf(a) << " <-> " << nameOf(b) << "\n";
    return true;
}

bool Campus::unblockRoad(int a, int b) {
    if (!graph.hasRoad(a, b)) { cout << "  There is no road between these places.\n"; return false; }
    if (!graph.isBlocked(a, b)) { cout << "  This road is not blocked.\n"; return false; }
    graph.setBlocked(a, b, false);
    undoStack.push(makeItem(ACT_UNBLOCK_ROAD, a, b, 0, 0, "",
        "Unblocked road: " + nameOf(a) + " <-> " + nameOf(b)));
    cout << "  Road opened again: " << nameOf(a) << " <-> " << nameOf(b) << "\n";
    return true;
}

void Campus::showMap() const {
    cout << "\n  ===== CAMPUS MAP =====\n";
    graph.display();
}

void Campus::showLocationList() const {
    if (graph.getLocationCount() == 0) {
        cout << "  (There are no locations yet.)\n";
        return;
    }
    cout << "  Locations: ";
    bool first = true;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (!graph.isActive(i)) continue;
        if (!first) cout << ", ";
        cout << "[" << i << "] " << graph.getName(i);
        first = false;
    }
    cout << "\n";
}

// Uses DFS to find the separate areas of the campus
void Campus::checkConnectivity() const {
    if (graph.getLocationCount() == 0) {
        cout << "  The map is empty.\n";
        return;
    }
    int areas = graph.countAreas(false);
    if (areas == 1) {
        cout << "  The campus is fully connected. Every place can be reached from every other place.\n";
    } else {
        cout << "  The campus is split into " << areas << " disconnected areas (blocked roads are not counted):\n";
        graph.countAreas(true);
    }
}

// =====================================================================
//  MODULE 2 - Routes and events
// =====================================================================
void Campus::printRoute(const int path[], int len, int total) const {
    if (len == 1) {
        cout << "  You are already at " << graph.getName(path[0]) << ".\n";
        return;
    }
    cout << "  Start: " << graph.getName(path[0]) << "\n";
    for (int i = 1; i < len; i++) {
        cout << "   Step " << i << ": " << graph.getName(path[i - 1]) << " -> "
             << graph.getName(path[i]) << "  (" << graph.getDistance(path[i - 1], path[i]) << " m)\n";
    }
    cout << "  Arrive: " << graph.getName(path[len - 1]) << "\n";
    cout << "  Total distance: " << total << " m | Walking time: about "
         << walkingMinutes(total) << " minute(s)\n";
}

// Shortest route by distance (Dijkstra + MinHeap)
void Campus::showShortestRoute(int from, int to, bool saveHistory) {
    if (!graph.isActive(from) || !graph.isActive(to)) { cout << "  Location not found.\n"; return; }
    RouteResult r = findShortestRoute(graph, from, to);
    if (!r.found) {
        cout << "  No route found. The places may be disconnected or roads may be blocked.\n";
        return;
    }
    cout << "\n  Shortest route (Dijkstra):\n";
    printRoute(r.path, r.length, r.totalDistance);
    if (saveHistory)
        routeStack.push(makeItem(ACT_ROUTE, from, to, r.totalDistance, 1, "",
            "Shortest: " + nameOf(from) + " -> " + nameOf(to) + " (" + to_string(r.totalDistance) + " m)"));
}

// Route with the fewest roads (BFS)
void Campus::showFewestStopsRoute(int from, int to, bool saveHistory) {
    if (!graph.isActive(from) || !graph.isActive(to)) { cout << "  Location not found.\n"; return; }
    int path[MAX_LOCATIONS];
    int len = 0;
    int roads = graph.bfsFewestStops(from, to, path, len);
    if (roads < 0) {
        cout << "  No route found. The places may be disconnected or roads may be blocked.\n";
        return;
    }
    int total = 0;
    for (int i = 1; i < len; i++) total += graph.getDistance(path[i - 1], path[i]);

    cout << "\n  Fewest-stops route (BFS): " << roads << " road(s)\n";
    printRoute(path, len, total);
    if (saveHistory)
        routeStack.push(makeItem(ACT_ROUTE, from, to, total, 2, "",
            "Fewest stops: " + nameOf(from) + " -> " + nameOf(to) + " (" + to_string(roads) + " road(s))"));
}

void Campus::printEvent(const Event& ev) const {
    cout << "  Event ID " << ev.id << ": " << ev.name << "\n";
    cout << "    Venue: " << graph.getName(ev.venue) << "\n";
    cout << "    Date : " << formatDate(ev.date) << "   Time: " << formatTime(ev.startTime) << "\n";
}

// ORIGINAL FEATURE: route to an event and check if the user will be on time
void Campus::routeToEvent(int eventId, int from) {
    Event ev;
    if (!events.findById(eventId, ev)) { cout << "  Event not found.\n"; return; }
    if (!graph.isActive(from)) { cout << "  Location not found.\n"; return; }

    cout << "\n";
    printEvent(ev);
    cout << "  Current date and time: " << currentTimeText() << "\n";

    RouteResult r = findShortestRoute(graph, from, ev.venue);
    if (!r.found) {
        cout << "  No route found to the venue. Roads may be blocked.\n";
        return;
    }
    cout << "\n  Route from " << graph.getName(from) << " to " << graph.getName(ev.venue) << ":\n";
    printRoute(r.path, r.length, r.totalDistance);
    routeStack.push(makeItem(ACT_ROUTE, from, ev.venue, r.totalDistance, 1, "",
        "Route to event '" + ev.name + "': " + nameOf(from) + " -> " + nameOf(ev.venue) +
        " (" + to_string(r.totalDistance) + " m)"));

    long long minutesLeft = toMinutes(ev.date, ev.startTime) - toMinutes(nowDate, nowTime);
    int walk = walkingMinutes(r.totalDistance);

    cout << "\n  --- Will you be on time? ---\n";
    if (minutesLeft < 0) {
        cout << "  The event started " << formatDuration(minutesLeft) << " ago (or is already over).\n";
    } else if (walk <= minutesLeft) {
        cout << "  Time left before the event: " << formatDuration(minutesLeft) << "\n";
        cout << "  Walking time: " << walk << " minute(s)\n";
        cout << "  YES. You will reach the venue " << formatDuration(minutesLeft - walk) << " before it starts.\n";
    } else {
        cout << "  Time left before the event: " << formatDuration(minutesLeft) << "\n";
        cout << "  Walking time: " << walk << " minute(s)\n";
        cout << "  NO. You will be about " << formatDuration(walk - minutesLeft) << " late. Hurry up!\n";
    }
}

bool Campus::addEvent(const string& name, int venue, int date, int startTime) {
    if (!isValidName(name)) {
        cout << "  Invalid event name. Use 1-30 characters, no '|', and not only digits.\n";
        return false;
    }
    if (!graph.isActive(venue)) { cout << "  Venue location not found.\n"; return false; }
    int newId;
    if (!events.addEvent(name, venue, date, startTime, newId)) {
        cout << "  Could not add the event (name already used or event list is full).\n";
        return false;
    }
    undoStack.push(makeItem(ACT_ADD_EVENT, newId, 0, 0, 0, name, "Added event: " + name));
    cout << "  Event added with ID " << newId << ".\n";
    return true;
}

bool Campus::deleteEvent(int id) {
    Event ev;
    if (!events.deleteEvent(id, ev)) { cout << "  Event not found.\n"; return false; }
    undoStack.push(makeItem(ACT_DELETE_EVENT, ev.id, ev.venue, ev.date, ev.startTime, ev.name,
                            "Deleted event: " + ev.name));
    cout << "  Event deleted: " << ev.name << "\n";
    return true;
}

void Campus::showAllEvents() const {
    cout << "\n  ===== EVENTS =====\n";
    events.printAllSorted(graph);
}

void Campus::showNextEvent() const {
    Event ev;
    if (!events.getNextUpcoming(makeKey(nowDate, nowTime), ev)) {
        cout << "  There are no upcoming events.\n";
        return;
    }
    cout << "\n  Next upcoming event (current time: " << currentTimeText() << "):\n";
    printEvent(ev);
    long long left = toMinutes(ev.date, ev.startTime) - toMinutes(nowDate, nowTime);
    cout << "    Starts in: " << formatDuration(left) << "\n";
}

// =====================================================================
//  MODULE 3 - Lookup and files
// =====================================================================
int Campus::resolveLocation(const string& input) const {
    int id;
    if (isNumber(input)) {
        if (locIdTable.search(to_string(atoi(input.c_str())), id)) return id;
        return -1;
    }
    if (locNameTable.search(toLower(input), id)) return id;
    return -1;
}

void Campus::searchLocation(int id) const {
    if (!graph.isActive(id)) { cout << "  Location not found.\n"; return; }
    cout << "  Found: [" << id << "] " << graph.getName(id) << "\n";
    cout << "    Roads from here:";
    Edge* e = graph.getEdges(id);
    if (e == NULL) cout << " none";
    for (; e != NULL; e = e->next)
        cout << "\n      -> " << graph.getName(e->to) << " (" << e->distance << " m)"
             << (e->blocked ? " [BLOCKED]" : "");
    cout << "\n";
}

void Campus::searchEventById(int id) const {
    Event ev;
    if (!events.findById(id, ev)) { cout << "  Event not found.\n"; return; }
    printEvent(ev);
}

void Campus::searchEventByName(const string& name) const {
    Event ev;
    if (!events.findByName(name, ev)) { cout << "  Event not found.\n"; return; }
    printEvent(ev);
}

bool Campus::saveToFile(bool verbose) {
    bool ok = saveData(dataFile, graph, events);
    if (verbose) {
        if (ok) cout << "  Data saved to " << dataFile << ".\n";
        else cout << "  ERROR: could not save the file.\n";
    }
    return ok;
}

bool Campus::loadFromFile(bool verbose) {
    int skipped = 0;
    if (!loadData(dataFile, graph, events, skipped)) {
        if (verbose) cout << "  No valid data file (" << dataFile << ") was found.\n";
        return false;
    }
    rebuildLocationTables();
    undoStack.clear();
    routeStack.clear();
    if (verbose) {
        cout << "  Data loaded: " << graph.getLocationCount() << " locations, "
             << graph.getRoadCount() << " roads, " << events.getCount() << " events.\n";
        if (skipped > 0) cout << "  Warning: " << skipped << " damaged line(s) were ignored.\n";
    }
    return true;
}

void Campus::clearAll() {
    graph.clear();
    events.clear();
    locNameTable.clear();
    locIdTable.clear();
    undoStack.clear();
    routeStack.clear();
}

// Demo data so the program can be tested quickly
void Campus::loadSampleData() {
    clearAll();
    const char* names[10] = {"Main Gate", "Admin Block", "Library", "Cafeteria", "Auditorium",
                             "CS Department", "Computer Lab", "Sports Ground", "Hostel", "Mosque"};
    int id[10];
    for (int i = 0; i < 10; i++) id[i] = insertLocation(names[i]);

    graph.addRoad(id[0], id[1], 150);   // Main Gate - Admin Block
    graph.addRoad(id[0], id[3], 200);   // Main Gate - Cafeteria
    graph.addRoad(id[1], id[2], 100);   // Admin Block - Library
    graph.addRoad(id[1], id[4], 250);   // Admin Block - Auditorium
    graph.addRoad(id[2], id[5], 120);   // Library - CS Department
    graph.addRoad(id[2], id[3], 180);   // Library - Cafeteria
    graph.addRoad(id[5], id[6], 60);    // CS Department - Computer Lab
    graph.addRoad(id[6], id[4], 140);   // Computer Lab - Auditorium
    graph.addRoad(id[3], id[7], 300);   // Cafeteria - Sports Ground
    graph.addRoad(id[3], id[8], 250);   // Cafeteria - Hostel
    graph.addRoad(id[7], id[8], 150);   // Sports Ground - Hostel
    graph.addRoad(id[4], id[9], 90);    // Auditorium - Mosque

    int eid;
    events.addEvent("Welcome Seminar",     id[4], 20261201, 1000, eid);
    events.addEvent("Programming Contest", id[6], 20261201, 1400, eid);
    events.addEvent("Book Fair",           id[2], 20261202, 1130, eid);
    events.addEvent("Sports Gala",         id[7], 20261203, 900,  eid);
    events.addEvent("Career Talk",         id[1], 20261201, 1200, eid);

    nowDate = 20261201;
    nowTime = 800;
    cout << "  Sample campus loaded: 10 locations, 12 roads, 5 events.\n";
    cout << "  Current date/time was set to " << currentTimeText() << " so you can test the events.\n";
}

// =====================================================================
//  MODULE 4 - Undo and history (Stack)
// =====================================================================
void Campus::undoLast() {
    HistoryItem it;
    if (!undoStack.pop(it)) {              // pop = take the most recent action
        cout << "  Nothing to undo.\n";
        return;
    }
    bool ok = false;
    switch (it.type) {
        case ACT_ADD_LOCATION:  ok = eraseLocation(it.a); break;
        case ACT_ADD_ROAD:      ok = graph.removeRoad(it.a, it.b); break;
        case ACT_REMOVE_ROAD:
            ok = graph.addRoad(it.a, it.b, it.c);
            if (ok && it.d == 1) graph.setBlocked(it.a, it.b, true);
            break;
        case ACT_BLOCK_ROAD:    ok = graph.setBlocked(it.a, it.b, false); break;
        case ACT_UNBLOCK_ROAD:  ok = graph.setBlocked(it.a, it.b, true); break;
        case ACT_ADD_EVENT: {
            Event removed;
            ok = events.deleteEvent(it.a, removed);
            break;
        }
        case ACT_DELETE_EVENT:
            if (graph.isActive(it.b)) ok = events.addEventWithId(it.a, it.name, it.b, it.c, it.d);
            break;
        default: break;
    }
    if (ok) cout << "  Undone -> " << it.text << "\n";
    else cout << "  Could not undo: " << it.text << " (the situation has changed).\n";
}

// Go back: remove the current route from the stack and show the one before it
void Campus::goBackRoute() {
    HistoryItem current;
    if (!routeStack.pop(current)) {
        cout << "  No route history yet.\n";
        return;
    }
    HistoryItem previous;
    if (!routeStack.peek(previous)) {
        cout << "  That was your first searched route. There is nothing before it.\n";
        return;
    }
    cout << "  Going back to: " << previous.text << "\n";
    if (!graph.isActive(previous.a) || !graph.isActive(previous.b)) {
        cout << "  One of these locations no longer exists.\n";
        return;
    }
    if (previous.d == 1) showShortestRoute(previous.a, previous.b, false);
    else showFewestStopsRoute(previous.a, previous.b, false);
}

void Campus::showRouteHistory() const {
    cout << "\n  Recent searched routes (newest first):\n";
    routeStack.printRecent(10);
}

void Campus::showActionHistory() const {
    cout << "\n  Recent actions that can be undone (newest first):\n";
    undoStack.printRecent(10);
}

// =====================================================================
//  Current time
// =====================================================================
void Campus::setCurrentTime(int date, int timeHHMM) {
    nowDate = date;
    nowTime = timeHHMM;
}

string Campus::currentTimeText() const {
    return formatDate(nowDate) + " " + formatTime(nowTime);
}
