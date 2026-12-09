// main.cpp - RUN THIS FILE. Console menus for the
// Campus Smart Navigation & Event Planner.
//
// Team and modules:
//   Ibrahim (9250015) - Module 1: Campus Map Management      (Graph, adjacency list)
//   Abeeha  (9250012) - Module 2: Shortest Route & Events     (Min-Heap)
//   Fawad   (9250027) - Module 3: Fast Lookup & File Saving   (Hash Table)
//   Simra             - Module 4: Navigation History & Undo   (Stack)

#include "Utils.h"
#include "Campus.h"
#include "Benchmark.h"

// ---------- small input helpers for the menus ----------
int pickLocation(const Campus& campus, const string& prompt) {
    string input = readLine(prompt);
    int id = campus.resolveLocation(input);
    if (id < 0) cout << "  Location not found.\n";
    return id;
}

int askDate(const string& prompt) {
    while (true) {
        int date;
        if (parseDate(readLine(prompt), date)) return date;
        cout << "  Invalid date. Use YYYY-MM-DD, for example 2026-12-05.\n";
    }
}

int askTime(const string& prompt) {
    while (true) {
        int timeHHMM;
        if (parseTime(readLine(prompt), timeHHMM)) return timeHHMM;
        cout << "  Invalid time. Use HH:MM (24 hour), for example 14:30.\n";
    }
}

// ---------- Module 1 menu ----------
void mapMenu(Campus& campus) {
    while (true) {
        cout << "\n--- MAP MANAGEMENT (Graph) ---\n"
             << " 1. Add location\n"
             << " 2. Remove location\n"
             << " 3. Add road\n"
             << " 4. Remove road\n"
             << " 5. Block road (construction)\n"
             << " 6. Open a blocked road\n"
             << " 7. Show map\n"
             << " 8. Check connectivity (find disconnected areas)\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 8);
        if (choice == 0) return;

        if (choice == 1) {
            campus.addLocation(readLine("  Location name: "));
        }
        else if (choice == 2) {
            campus.showLocationList();
            int id = pickLocation(campus, "  Location to remove (name or ID): ");
            if (id >= 0 && askYesNo("  Remove " + campus.nameOf(id) + " and all its roads?"))
                campus.removeLocation(id);
        }
        else if (choice == 3) {
            campus.showLocationList();
            int a = pickLocation(campus, "  First place (name or ID): ");
            if (a < 0) continue;
            int b = pickLocation(campus, "  Second place (name or ID): ");
            if (b < 0) continue;
            int dist = readInt("  Distance in metres (1-100000): ", 1, 100000);
            campus.addRoad(a, b, dist);
        }
        else if (choice == 4 || choice == 5 || choice == 6) {
            campus.showLocationList();
            int a = pickLocation(campus, "  First end of the road (name or ID): ");
            if (a < 0) continue;
            int b = pickLocation(campus, "  Other end of the road (name or ID): ");
            if (b < 0) continue;
            if (choice == 4) campus.removeRoad(a, b);
            else if (choice == 6) campus.unblockRoad(a, b);
            else {
                if (campus.blockRoad(a, b) && askYesNo("  Find a new route now?")) {
                    int from = pickLocation(campus, "  Start place (name or ID): ");
                    if (from < 0) continue;
                    int to = pickLocation(campus, "  Destination (name or ID): ");
                    if (to < 0) continue;
                    campus.showShortestRoute(from, to, true);
                }
            }
        }
        else if (choice == 7) campus.showMap();
        else if (choice == 8) campus.checkConnectivity();
    }
}

// ---------- Module 2 menu: routes ----------
void routeMenu(Campus& campus) {
    while (true) {
        cout << "\n--- ROUTES (Min-Heap / Dijkstra, BFS) ---\n"
             << " 1. Shortest route (by distance)\n"
             << " 2. Fewest-stops route\n"
             << " 3. Route to an event (will I be on time?)\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 3);
        if (choice == 0) return;

        if (choice == 1 || choice == 2) {
            campus.showLocationList();
            int from = pickLocation(campus, "  Start place (name or ID): ");
            if (from < 0) continue;
            int to = pickLocation(campus, "  Destination (name or ID): ");
            if (to < 0) continue;
            if (choice == 1) campus.showShortestRoute(from, to, true);
            else campus.showFewestStopsRoute(from, to, true);
        }
        else if (choice == 3) {
            campus.showAllEvents();
            int eventId = readInt("  Enter event ID: ", 1, 999999999);
            campus.showLocationList();
            int from = pickLocation(campus, "  Your current place (name or ID): ");
            if (from < 0) continue;
            campus.routeToEvent(eventId, from);
        }
    }
}

// ---------- Module 2 menu: events ----------
void eventMenu(Campus& campus) {
    while (true) {
        cout << "\n--- EVENTS (Min-Heap) ---\n"
             << " 1. Add event\n"
             << " 2. Delete event\n"
             << " 3. View all events (sorted by time)\n"
             << " 4. See next upcoming event\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) {
            string name = readLine("  Event name: ");
            campus.showLocationList();
            int venue = pickLocation(campus, "  Venue (name or ID): ");
            if (venue < 0) continue;
            int date = askDate("  Date (YYYY-MM-DD): ");
            int timeHHMM = askTime("  Start time (HH:MM): ");
            campus.addEvent(name, venue, date, timeHHMM);
        }
        else if (choice == 2) {
            campus.showAllEvents();
            campus.deleteEvent(readInt("  Event ID to delete: ", 1, 999999999));
        }
        else if (choice == 3) campus.showAllEvents();
        else if (choice == 4) campus.showNextEvent();
    }
}

// ---------- Module 3 menu: lookup ----------
void lookupMenu(Campus& campus) {
    while (true) {
        cout << "\n--- FAST SEARCH (Hash Table) ---\n"
             << " 1. Search location by name\n"
             << " 2. Search location by ID\n"
             << " 3. Search event by name\n"
             << " 4. Search event by ID\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) {
            string name = readLine("  Location name: ");
            int id = campus.resolveLocation(name);
            if (id < 0 || isNumber(name)) cout << "  Location not found.\n";
            else campus.searchLocation(id);
        }
        else if (choice == 2) {
            int id = campus.resolveLocation(to_string(readInt("  Location ID: ", 0, 999999999)));
            if (id < 0) cout << "  Location not found.\n";
            else campus.searchLocation(id);
        }
        else if (choice == 3) campus.searchEventByName(readLine("  Event name: "));
        else if (choice == 4) campus.searchEventById(readInt("  Event ID: ", 1, 999999999));
    }
}

// ---------- Module 4 menu: history ----------
void historyMenu(Campus& campus) {
    while (true) {
        cout << "\n--- HISTORY AND UNDO (Stack) ---\n"
             << " 1. Undo last action\n"
             << " 2. Go back to previous route\n"
             << " 3. Show recent routes\n"
             << " 4. Show recent actions\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) campus.undoLast();
        else if (choice == 2) campus.goBackRoute();
        else if (choice == 3) campus.showRouteHistory();
        else if (choice == 4) campus.showActionHistory();
    }
}

// ---------- Module 3 menu: files ----------
void fileMenu(Campus& campus) {
    while (true) {
        cout << "\n--- FILE AND DATA ---\n"
             << " 1. Save data to file\n"
             << " 2. Load data from file\n"
             << " 3. Load sample campus (demo data)\n"
             << " 4. Clear all data\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) campus.saveToFile(true);
        else if (choice == 2) {
            if (askYesNo("  Loading will replace the current data. Continue?")) campus.loadFromFile(true);
        }
        else if (choice == 3) {
            if (askYesNo("  This will replace the current data. Continue?")) campus.loadSampleData();
        }
        else if (choice == 4) {
            if (askYesNo("  Delete ALL locations, roads and events?")) {
                campus.clearAll();
                cout << "  All data cleared.\n";
            }
        }
    }
}

// ---------- speed comparison ----------
void speedMenu(Campus& campus) {
    while (true) {
        cout << "\n--- SPEED COMPARISON ---\n"
             << " 1. Hash table vs linear search (100,000 records)\n"
             << " 2. BFS vs Dijkstra (on the current map)\n"
             << " 0. Back\n";
        int choice = readInt("Enter choice: ", 0, 2);
        if (choice == 0) return;

        if (choice == 1) runHashVsLinear();
        else if (choice == 2) {
            campus.showLocationList();
            int from = pickLocation(campus, "  Start place (name or ID): ");
            if (from < 0) continue;
            int to = pickLocation(campus, "  Destination (name or ID): ");
            if (to < 0) continue;
            runBfsVsDijkstra(campus.getGraph(), from, to);
        }
    }
}

// ---------- change the current date/time ----------
void timeMenu(Campus& campus) {
    cout << "\n  Current date and time: " << campus.currentTimeText() << "\n";
    cout << "  This is used for 'next event' and 'route to event'.\n";
    string text = toLower(readLine("  Type 'now' to use the computer clock, or press Enter to type a date: "));
    if (text == "now") {
        int date, timeHHMM;
        getSystemDateTime(date, timeHHMM);
        campus.setCurrentTime(date, timeHHMM);
    } else {
        int date = askDate("  New date (YYYY-MM-DD): ");
        int timeHHMM = askTime("  New time (HH:MM): ");
        campus.setCurrentTime(date, timeHHMM);
    }
    cout << "  Current date and time is now: " << campus.currentTimeText() << "\n";
}

int main() {
    Campus campus;

    cout << "==============================================\n";
    cout << "   CAMPUS SMART NAVIGATION & EVENT PLANNER\n";
    cout << "==============================================\n";

    if (campus.loadFromFile(false)) cout << "  Saved data was loaded from the last run.\n";
    else cout << "  No saved data found. Tip: use File and Data -> option 3 to load sample data.\n";

    while (true) {
        cout << "\n========== MAIN MENU ==========\n"
             << "  Current date/time: " << campus.currentTimeText() << "\n"
             << " 1. Map management        (Graph)\n"
             << " 2. Routes                (Min-Heap, BFS)\n"
             << " 3. Events                (Min-Heap)\n"
             << " 4. Fast search           (Hash Table)\n"
             << " 5. History and undo      (Stack)\n"
             << " 6. File and data\n"
             << " 7. Speed comparison\n"
             << " 8. Set current date/time\n"
             << " 0. Save and exit\n";
        int choice = readInt("Enter choice: ", 0, 8);

        switch (choice) {
            case 1: mapMenu(campus); break;
            case 2: routeMenu(campus); break;
            case 3: eventMenu(campus); break;
            case 4: lookupMenu(campus); break;
            case 5: historyMenu(campus); break;
            case 6: fileMenu(campus); break;
            case 7: speedMenu(campus); break;
            case 8: timeMenu(campus); break;
            case 0:
                campus.saveToFile(true);
                cout << "  Goodbye!\n";
                return 0;
        }
    }
}
