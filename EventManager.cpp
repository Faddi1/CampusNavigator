#include "EventManager.h"

EventManager::EventManager() : idTable(101), nameTable(101), nextId(1), eventCount(0) {}

bool EventManager::addEventWithId(int id, const string& name, int venue, int date, int startTime) {
    if (id <= 0 || eventCount >= MAX_EVENTS) return false;
    int slot;
    if (idTable.search(to_string(id), slot)) return false;        // ID already used
    if (nameTable.search(toLower(name), slot)) return false;      // name already used

    // find a free slot
    slot = -1;
    for (int i = 0; i < MAX_EVENTS; i++) {
        if (!events[i].active) { slot = i; break; }
    }
    if (slot == -1) return false;

    events[slot].id = id;
    events[slot].name = name;
    events[slot].venue = venue;
    events[slot].date = date;
    events[slot].startTime = startTime;
    events[slot].active = true;

    idTable.insert(to_string(id), slot);
    nameTable.insert(toLower(name), slot);
    heap.insert(makeKey(date, startTime), id);     // O(log n)
    eventCount++;
    if (id >= nextId) nextId = id + 1;
    return true;
}

bool EventManager::addEvent(const string& name, int venue, int date, int startTime, int& newId) {
    int id = nextId;
    if (!addEventWithId(id, name, venue, date, startTime)) return false;
    newId = id;
    return true;
}

bool EventManager::deleteEvent(int id, Event& removed) {
    int slot;
    if (!idTable.search(to_string(id), slot)) return false;
    removed = events[slot];
    heap.removeById(id);
    idTable.remove(to_string(id));
    nameTable.remove(toLower(events[slot].name));
    events[slot].active = false;
    eventCount--;
    return true;
}

bool EventManager::findById(int id, Event& out) const {
    int slot;
    if (!idTable.search(to_string(id), slot)) return false;
    out = events[slot];
    return true;
}

bool EventManager::findByName(const string& name, Event& out) const {
    int slot;
    if (!nameTable.search(toLower(name), slot)) return false;
    out = events[slot];
    return true;
}

bool EventManager::getNextUpcoming(long long nowKey, Event& out) const {
    MinHeap copy(heap);                 // work on a copy
    HeapItem item;
    while (copy.extractMin(item)) {
        if (item.key >= nowKey)         // first event that is not in the past
            return findById(item.id, out);
    }
    return false;
}

// Taking items out of the heap copy one by one gives them in time order.
void EventManager::printAllSorted(const Graph& graph) const {
    if (heap.isEmpty()) {
        cout << "  No events are planned.\n";
        return;
    }
    cout << "  (earliest event first)\n";
    MinHeap copy(heap);
    HeapItem item;
    int number = 0;
    while (copy.extractMin(item)) {
        Event ev;
        if (findById(item.id, ev)) {
            number++;
            cout << "  " << number << ". [ID " << ev.id << "] " << ev.name
                 << " | Venue: " << graph.getName(ev.venue)
                 << " | " << formatDate(ev.date) << " " << formatTime(ev.startTime) << "\n";
        }
    }
}

int EventManager::countAtVenue(int venue) const {
    int count = 0;
    for (int i = 0; i < MAX_EVENTS; i++)
        if (events[i].active && events[i].venue == venue) count++;
    return count;
}

int EventManager::getCount() const { return eventCount; }
int EventManager::getNextId() const { return nextId; }

bool EventManager::getSlot(int slot, Event& out) const {
    if (slot < 0 || slot >= MAX_EVENTS || !events[slot].active) return false;
    out = events[slot];
    return true;
}

void EventManager::clear() {
    for (int i = 0; i < MAX_EVENTS; i++) events[i].active = false;
    heap.clear();
    idTable.clear();
    nameTable.clear();
    nextId = 1;
    eventCount = 0;
}
