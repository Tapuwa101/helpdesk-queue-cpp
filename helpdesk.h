#pragma once
#include "queue.h"
#include "stack.h"
#include <vector>
inline bool validText(const string& s) { return !s.empty() && s.find_first_of(",\r\n\"") == string::npos; }
inline bool number(const string& s, int& n) {
    try { size_t end; n = stoi(s, &end); return end == s.size(); } catch (...) { return false; }
}
class HelpDesk {
    TicketQueue queue;
    ActionStack history;
    vector<Ticket> served;
    int nextId = 1;
public:
    const TicketQueue& waiting() const { return queue; }
    // M3: implement undo/load/save here using queue, history and served.
    int servedCount() const { return served.size(); }
    bool add(const string& name, const string& category, int minutes) {
        if (!validText(name) || !validText(category) || minutes<=0 || minutes>1440 || queue.full() || nextId==2147483647) return false;
        Ticket t{nextId,name,category,minutes,0};
        queue.enqueue(t); history.push({"add",t,queue.size()-1,nextId}); ++nextId; return true;
    }
    bool serve(Ticket& t) {
        if (!queue.dequeue(t)) return false;
        served.push_back(t); history.push({"serve",t,0,nextId}); return true;
    }
    bool cancel(int id) {
        int pos=queue.findId(id); Ticket t;
        if (!queue.remove(pos,t)) return false;
        history.push({"cancel",t,pos,nextId}); return true;
    }
    void searchId(int id, ostream& out=cout) const {
        int i=queue.findId(id); if(i<0) out<<"Ticket not found.\n"; else out<<"Position: "<<i+1<<", estimated wait: "<<queue.wait(i)<<" min\n";
    }
    void searchName(const string& name, ostream& out=cout) const {
        bool found=false;
        for(int i=0;i<queue.size();i++) if(queue.at(i).name==name) { found=true; out<<"#"<<queue.at(i).id<<" | Position: "<<i+1<<", estimated wait: "<<queue.wait(i)<<" min\n"; }
        if(!found) out<<"Ticket not found.\n";
    }
};
