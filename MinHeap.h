// MinHeap.h - MODULE 2 (Abeeha): Min-Heap (priority queue) stored in an array.
// The item with the smallest key is always at the top.
// Used for: (1) Dijkstra's shortest path  (key = distance, id = location)
//           (2) Event scheduling          (key = date+time, id = event ID)
#ifndef MINHEAP_H
#define MINHEAP_H

struct HeapItem {
    long long key;   // smaller key = higher priority
    int id;          // what this item represents (location or event)
};

class MinHeap {
private:
    HeapItem* data;
    int capacity;
    int size;

    void heapifyUp(int index);
    void heapifyDown(int index);
    void grow();                    // doubles the array size when full

public:
    MinHeap(int startCapacity = 16);
    MinHeap(const MinHeap& other);              // deep copy
    MinHeap& operator=(const MinHeap& other);
    ~MinHeap();

    void insert(long long key, int id);         // O(log n)
    bool extractMin(HeapItem& out);             // O(log n)
    bool peekMin(HeapItem& out) const;          // O(1)
    bool removeById(int id);                    // O(n) search + O(log n) fix
    bool isEmpty() const;
    int getSize() const;
    void clear();
};

#endif
