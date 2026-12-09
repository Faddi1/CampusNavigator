#include "Stack.h"
#include <iostream>

HistoryItem makeItem(int type, int a, int b, int c, int d,
                     const string& name, const string& text) {
    HistoryItem item;
    item.type = type;
    item.a = a;
    item.b = b;
    item.c = c;
    item.d = d;
    item.name = name;
    item.text = text;
    return item;
}

Stack::Stack() {
    top = NULL;
    count = 0;
}

Stack::~Stack() {
    clear();
}

// Push: new node becomes the top. O(1)
void Stack::push(const HistoryItem& item) {
    StackNode* node = new StackNode;
    node->item = item;
    node->next = top;
    top = node;
    count++;
}

// Pop: remove the top node and give its data back. O(1)
bool Stack::pop(HistoryItem& out) {
    if (top == NULL) return false;
    StackNode* node = top;
    out = node->item;
    top = node->next;
    delete node;
    count--;
    return true;
}

// Peek: read the top without removing it. O(1)
bool Stack::peek(HistoryItem& out) const {
    if (top == NULL) return false;
    out = top->item;
    return true;
}

bool Stack::isEmpty() const { return top == NULL; }
int Stack::size() const { return count; }

void Stack::clear() {
    while (top != NULL) {
        StackNode* node = top;
        top = top->next;
        delete node;
    }
    count = 0;
}

void Stack::printRecent(int maxItems) const {
    if (top == NULL) {
        std::cout << "  (nothing here yet)\n";
        return;
    }
    StackNode* cur = top;
    int number = 1;
    while (cur != NULL && number <= maxItems) {
        std::cout << "  " << number << ". " << cur->item.text << "\n";
        cur = cur->next;
        number++;
    }
    if (count > maxItems)
        std::cout << "  ... and " << (count - maxItems) << " older item(s).\n";
}
