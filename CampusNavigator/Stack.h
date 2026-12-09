// Stack.h - MODULE 4 (Simra): Stack (Last In, First Out) using a linked list.
// We use two stacks in the program:
//   1. Undo stack  - remembers actions (add location, block road, ...)
//   2. Route stack - remembers searched routes (for "Go back")
#ifndef STACK_H
#define STACK_H

#include <string>
using namespace std;

// Types of things we remember
enum ActionType {
    ACT_ADD_LOCATION,
    ACT_ADD_ROAD,
    ACT_REMOVE_ROAD,
    ACT_BLOCK_ROAD,
    ACT_UNBLOCK_ROAD,
    ACT_ADD_EVENT,
    ACT_DELETE_EVENT,
    ACT_ROUTE
};

// One remembered item. The meaning of a, b, c, d depends on the type.
struct HistoryItem {
    int type;
    int a, b, c, d;
    string name;     // used for event name
    string text;     // short description shown to the user
};

HistoryItem makeItem(int type, int a, int b, int c, int d,
                     const string& name, const string& text);

struct StackNode {
    HistoryItem item;
    StackNode* next;
};

class Stack {
private:
    StackNode* top;
    int count;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

public:
    Stack();
    ~Stack();

    void push(const HistoryItem& item);     // O(1)
    bool pop(HistoryItem& out);             // O(1)
    bool peek(HistoryItem& out) const;      // O(1)
    bool isEmpty() const;
    int  size() const;
    void clear();
    void printRecent(int maxItems) const;   // newest first, without removing
};

#endif
