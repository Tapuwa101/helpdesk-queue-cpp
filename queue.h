#pragma once
#include "ticket.h"
#include <iostream>
class TicketQueue {
    static const int CAP = 100;
    Ticket items[CAP];
    int front = 0, count = 0;
    int index(int pos) const { return (front + pos) % CAP; }
public:
    int size() const { return count; }
    bool empty() const { return count == 0; }
    bool full() const { return count == CAP; }
    const Ticket& at(int pos) const { return items[index(pos)]; }
    bool enqueue(const Ticket& t) {
        if (full()) return false;
        items[index(count++)] = t;
        return true;
    }
    bool dequeue(Ticket& t) {
        if (empty()) return false;
        t = items[front];
        front = (front + 1) % CAP;
        --count;
        return true;
    }
    int findId(int id) const {
        for (int i = 0; i < count; i++) if (at(i).id == id) return i;
        return -1;
    }
    int wait(int pos) const {
        int total = 0;
        for (int i = 0; i < pos; i++) total += at(i).minutes;
        return total;
    }
    bool remove(int pos, Ticket& t) {
        if (pos < 0 || pos >= count) return false;
        if (pos == 0) return dequeue(t);
        t = at(pos);
        for (int i = pos; i < count - 1; i++) items[index(i)] = at(i+1);
        --count;
        return true;
    }
    bool insert(int pos, const Ticket& t) {
        if (full() || pos < 0 || pos > count) return false;
        for (int i = count; i > pos; i--) items[index(i)] = at(i-1);
        items[index(pos)] = t;
        ++count;
        return true;
    }
    void print(ostream& out = cout) const {
        if (empty()) out << "Queue is empty.\n";
        for (int i = 0; i < count; i++) {
            const Ticket& t = at(i);
            out << i+1 << ". #" << t.id << " | " << t.name << " | " << t.category << " | " << t.minutes << " min\n";
        }
        out << "Total waiting minutes: " << wait(count) << '\n';
    }
};

