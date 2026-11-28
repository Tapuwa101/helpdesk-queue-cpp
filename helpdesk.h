#pragma once
#include "queue.h"
#include "stack.h"
#include <fstream>
#include <sstream>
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
    // M3(a): Reverse the most recent action
// M3(a): Reverse the most recent action
bool undo() {
    Action a;

    if (!history.pop(a)) {
        return false;
    }

    if (a.type == "add") {
        Ticket t;
        queue.remove(queue.findId(a.ticket.id), t);
    }
    else if (a.type == "serve") {
        queue.insert(0, a.ticket);

        if (!served.empty()) {
            served.pop_back();
        }
    }
    else if (a.type == "cancel") {
        queue.insert(a.position, a.ticket);
    }

    nextId = a.previousId;

    return true;
}
// M3(b): Load tickets from a CSV file
bool load(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string idText;
        string name;
        string category;
        string minutesText;

        getline(ss, idText, ',');
        getline(ss, name, ',');
        getline(ss, category, ',');
        getline(ss, minutesText, ',');

        int id;
        int minutes;

        if (!number(idText, id) ||
            !number(minutesText, minutes)) {
            continue;
        }

        if (!validText(name) ||
            !validText(category) ||
            minutes <= 0 ||
            minutes > 1440 ||
            id <= 0 ||
            id == 2147483647 ||
            queue.findId(id) >= 0) {
            continue;
        }

        if (queue.full()) {
            return false;
        }

        Ticket t{id, name, category, minutes, 0};

        if (!queue.enqueue(t)) {
            return false;
        }

        history.push({"add", t, queue.size()-1, nextId});

        if (id >= nextId) {
            nextId = id + 1;
        }
    }

    file.close();
    return true;
}
// M3(c): Save remaining tickets to a CSV file
bool save(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < queue.size(); i++) {
        Ticket t = queue.at(i);

        file << t.id << ","
             << t.name << ","
             << t.category << ","
             << t.minutes << "\n";
    }

    file.close();
    return !file.fail();
}
// M4: Simulate waiting times for one or two agents
void simulate(int agents) const {

    if (agents != 1 && agents != 2) {
        cout << "Invalid number of agents.\n";
        return;
    }

    if (queue.size() == 0) {
        cout << "No tickets to simulate.\n";
        return;
    }

    int agentTime[2] = {0, 0};
    double totalWait = 0;
    int longestWait = 0;

    for (int i = 0; i < queue.size(); i++) {

        Ticket t = queue.at(i);

        int selectedAgent = 0;

        // Select the first available agent
        if (agents == 2 &&
            agentTime[1] < agentTime[0]) {
            selectedAgent = 1;
        }

        int waitTime = agentTime[selectedAgent];

        totalWait += waitTime;

        if (waitTime > longestWait) {
            longestWait = waitTime;
        }

        agentTime[selectedAgent] += t.minutes;
    }

    double averageWait = totalWait / queue.size();

    cout << "\nSimulation with " << agents
         << " agent(s)\n";

    cout << "Total tickets: "
         << queue.size() << endl;

    cout << "Average waiting time: "
         << averageWait << " minutes\n";

    cout << "Longest waiting time: "
         << longestWait << " minutes\n";
}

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