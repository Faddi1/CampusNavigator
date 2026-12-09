// EventManager.h - Campus events.
// Uses MinHeap (Abeeha) to keep events ordered by start time, and
// HashTable (Fawad) to find an event quickly by ID or by name.
#ifndef EVENTMANAGER_H
#define EVENTMANAGER_H

#include "Utils.h"
#include "MinHeap.h"
#include "HashTable.h"
#include "Graph.h"

struct Event {
    int id;
    string name;
    int venue;        // location ID where the event happens
    int date;         // YYYYMMDD
    int startTime;    // HHMM
    bool active;
    Event() : id(0), venue(-1), date(0), startTime(0), active(false) {}
};

class EventManager {
private:
    Event events[MAX_EVENTS];   // storage slots
    MinHeap heap;               // orders events by date and time
    HashTable idTable;          // event ID   -> slot number
    HashTable nameTable;        // event name -> slot number
    int nextId;
    int eventCount;

public:
    EventManager();

    bool addEvent(const string& name, int venue, int date, int startTime, int& newId);
    bool addEventWithId(int id, const string& name, int venue, int date, int startTime);
    bool deleteEvent(int id, Event& removed);

    bool findById(int id, Event& out) const;
    bool findByName(const string& name, Event& out) const;

    // Earliest event that has not started yet (nowKey = makeKey(date, time)).
    // It works on a copy of the heap, so the real heap is not changed.
    bool getNextUpcoming(long long nowKey, Event& out) const;
    void printAllSorted(const Graph& graph) const;

    int countAtVenue(int venue) const;
    int getCount() const;
    int getNextId() const;
    bool getSlot(int slot, Event& out) const;   // used for saving to file
    void clear();
};

#endif
