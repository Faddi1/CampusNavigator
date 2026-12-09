#include "FileManager.h"
#include <fstream>

const string FILE_HEADER = "CAMPUS_DATA_V1";

// File format (one record per line, parts separated by '|'):
//   L|id|name                      a location
//   R|a|b|distance|blocked         a road (blocked is 0 or 1)
//   E|id|name|venue|date|time      an event
bool saveData(const string& filename, const Graph& graph, const EventManager& events) {
    ofstream out(filename.c_str());
    if (!out.is_open()) return false;

    out << FILE_HEADER << "\n";

    for (int i = 0; i < MAX_LOCATIONS; i++)
        if (graph.isActive(i))
            out << "L|" << i << "|" << graph.getName(i) << "\n";

    for (int i = 0; i < MAX_LOCATIONS; i++) {
        if (!graph.isActive(i)) continue;
        for (Edge* e = graph.getEdges(i); e != NULL; e = e->next)
            if (i < e->to)                       // write each road only once
                out << "R|" << i << "|" << e->to << "|" << e->distance
                    << "|" << (e->blocked ? 1 : 0) << "\n";
    }

    for (int s = 0; s < MAX_EVENTS; s++) {
        Event ev;
        if (events.getSlot(s, ev))
            out << "E|" << ev.id << "|" << ev.name << "|" << ev.venue << "|"
                << ev.date << "|" << ev.startTime << "\n";
    }

    out.close();
    return !out.fail();
}

bool loadData(const string& filename, Graph& graph, EventManager& events, int& skipped) {
    skipped = 0;
    ifstream in(filename.c_str());
    if (!in.is_open()) return false;

    string line;
    if (!getline(in, line) || trim(line) != FILE_HEADER) return false;

    graph.clear();
    events.clear();

    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        string p[6];
        int n = splitLine(line, '|', p, 6);
        bool ok = false;

        if (p[0] == "L" && n == 3 && isNumber(p[1]) && isValidName(p[2])) {
            ok = graph.addLocationWithId(atoi(p[1].c_str()), p[2]);
        }
        else if (p[0] == "R" && n == 5 && isNumber(p[1]) && isNumber(p[2]) && isNumber(p[3])) {
            int a = atoi(p[1].c_str()), b = atoi(p[2].c_str());
            ok = graph.addRoad(a, b, atoi(p[3].c_str()));
            if (ok && p[4] == "1") graph.setBlocked(a, b, true);
        }
        else if (p[0] == "E" && n == 6 && isNumber(p[1]) && isNumber(p[3]) &&
                 isNumber(p[4]) && isNumber(p[5]) && isValidName(p[2])) {
            int date = atoi(p[4].c_str()), startTime = atoi(p[5].c_str());
            int checkDate, checkTime;
            int venue = atoi(p[3].c_str());
            if (graph.isActive(venue) &&
                parseDate(formatDate(date), checkDate) &&
                parseTime(formatTime(startTime), checkTime))
                ok = events.addEventWithId(atoi(p[1].c_str()), p[2], venue, date, startTime);
        }

        if (!ok) skipped++;
    }

    in.close();
    return true;
}
