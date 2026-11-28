#pragma once
#include "ticket.h"
struct Action { string type; Ticket ticket; int position; int previousId; };
class ActionStack {
    struct Node { Action action; Node* next; };
    Node* top = nullptr;
public:
    ActionStack() = default;
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;
    ~ActionStack() { clear(); }
    bool empty() const { return top == nullptr; }
    void push(const Action& a) { top = new Node{a, top}; }
    bool pop(Action& a) {
        if (empty()) return false;
        Node* old = top; a = old->action; top = old->next; delete old; return true;
    }
    void clear() { Action a; while (pop(a)) {} }
};

