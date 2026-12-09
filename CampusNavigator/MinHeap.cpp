#include "MinHeap.h"

MinHeap::MinHeap(int startCapacity) {
    capacity = (startCapacity > 1) ? startCapacity : 16;
    size = 0;
    data = new HeapItem[capacity];
}

MinHeap::MinHeap(const MinHeap& other) {
    capacity = other.capacity;
    size = other.size;
    data = new HeapItem[capacity];
    for (int i = 0; i < size; i++) data[i] = other.data[i];
}

MinHeap& MinHeap::operator=(const MinHeap& other) {
    if (this == &other) return *this;
    delete[] data;
    capacity = other.capacity;
    size = other.size;
    data = new HeapItem[capacity];
    for (int i = 0; i < size; i++) data[i] = other.data[i];
    return *this;
}

MinHeap::~MinHeap() {
    delete[] data;
}

// Move an item up while it is smaller than its parent
void MinHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (data[index].key < data[parent].key) {
            HeapItem temp = data[index];
            data[index] = data[parent];
            data[parent] = temp;
            index = parent;
        } else {
            break;
        }
    }
}

// Move an item down while a child is smaller than it
void MinHeap::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < size && data[left].key < data[smallest].key) smallest = left;
        if (right < size && data[right].key < data[smallest].key) smallest = right;
        if (smallest == index) break;
        HeapItem temp = data[index];
        data[index] = data[smallest];
        data[smallest] = temp;
        index = smallest;
    }
}

void MinHeap::grow() {
    int newCapacity = capacity * 2;
    HeapItem* bigger = new HeapItem[newCapacity];
    for (int i = 0; i < size; i++) bigger[i] = data[i];
    delete[] data;
    data = bigger;
    capacity = newCapacity;
}

// Insert: put at the end, then move up. O(log n)
void MinHeap::insert(long long key, int id) {
    if (size == capacity) grow();
    data[size].key = key;
    data[size].id = id;
    heapifyUp(size);
    size++;
}

// Extract minimum: take the root, move last item to root, move it down. O(log n)
bool MinHeap::extractMin(HeapItem& out) {
    if (size == 0) return false;
    out = data[0];
    size--;
    if (size > 0) {
        data[0] = data[size];
        heapifyDown(0);
    }
    return true;
}

// Peek: look at the root without removing. O(1)
bool MinHeap::peekMin(HeapItem& out) const {
    if (size == 0) return false;
    out = data[0];
    return true;
}

// Remove any item by its id (used when an event is deleted)
bool MinHeap::removeById(int id) {
    for (int i = 0; i < size; i++) {
        if (data[i].id == id) {
            size--;
            if (i < size) {
                data[i] = data[size];
                heapifyDown(i);
                heapifyUp(i);
            }
            return true;
        }
    }
    return false;
}

bool MinHeap::isEmpty() const { return size == 0; }
int MinHeap::getSize() const { return size; }
void MinHeap::clear() { size = 0; }
