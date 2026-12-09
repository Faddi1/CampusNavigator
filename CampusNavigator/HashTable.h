// HashTable.h - MODULE 3 (Fawad): Hash Table with chaining.
// Stores pairs (key text -> number). We use it to find locations and events
// quickly by name or ID.
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
using namespace std;

// One node in a chain (linked list inside a bucket)
struct HashNode {
    string key;
    int value;
    HashNode* next;
};

class HashTable {
private:
    HashNode** buckets;   // array of chain heads
    int bucketCount;
    int itemCount;

    int hashFunction(const string& key) const;

    // copying is not allowed (it would copy only pointers)
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

public:
    HashTable(int size = 101);
    ~HashTable();

    bool insert(const string& key, int value);        // false if key already exists
    bool search(const string& key, int& value) const; // true if found
    bool remove(const string& key);                   // true if removed
    void clear();                                     // remove everything
    int getCount() const;
};

#endif
