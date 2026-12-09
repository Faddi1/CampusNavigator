#include "HashTable.h"

HashTable::HashTable(int size) {
    bucketCount = (size > 1) ? size : 101;
    itemCount = 0;
    buckets = new HashNode*[bucketCount];
    for (int i = 0; i < bucketCount; i++) buckets[i] = NULL;
}

HashTable::~HashTable() {
    clear();
    delete[] buckets;
}

// Turns a text key into a bucket number: h = h*31 + character
int HashTable::hashFunction(const string& key) const {
    unsigned long h = 0;
    for (size_t i = 0; i < key.size(); i++)
        h = h * 31 + (unsigned char)key[i];
    return (int)(h % bucketCount);
}

// Insert: O(1) average. New node is added at the front of the chain.
bool HashTable::insert(const string& key, int value) {
    int index = hashFunction(key);
    for (HashNode* cur = buckets[index]; cur != NULL; cur = cur->next)
        if (cur->key == key) return false;          // duplicate key

    HashNode* node = new HashNode;
    node->key = key;
    node->value = value;
    node->next = buckets[index];
    buckets[index] = node;
    itemCount++;
    return true;
}

// Search: O(1) average, O(n) worst case (all keys in one chain)
bool HashTable::search(const string& key, int& value) const {
    int index = hashFunction(key);
    for (HashNode* cur = buckets[index]; cur != NULL; cur = cur->next) {
        if (cur->key == key) {
            value = cur->value;
            return true;
        }
    }
    return false;
}

// Remove: O(1) average
bool HashTable::remove(const string& key) {
    int index = hashFunction(key);
    HashNode* prev = NULL;
    HashNode* cur = buckets[index];
    while (cur != NULL) {
        if (cur->key == key) {
            if (prev == NULL) buckets[index] = cur->next;
            else prev->next = cur->next;
            delete cur;
            itemCount--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void HashTable::clear() {
    for (int i = 0; i < bucketCount; i++) {
        HashNode* cur = buckets[i];
        while (cur != NULL) {
            HashNode* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        buckets[i] = NULL;
    }
    itemCount = 0;
}

int HashTable::getCount() const {
    return itemCount;
}
