#include "../src/helpdesk.h"
#include <cassert>
#include <sstream>
int main() {
    TicketQueue q; Ticket t;
    assert(q.empty() && !q.dequeue(t) && !q.remove(0,t));
    assert(q.enqueue({1,"A","WiFi",10}));
    assert(q.size()==1 && q.wait(0)==0 && q.wait(1)==10);
    assert(q.dequeue(t) && t.id==1 && q.empty());
    for(int i=1;i<=100;i++) assert(q.enqueue({i,"A","WiFi",1}));
    assert(q.full() && !q.enqueue(t));
    for(int i=1;i<=50;i++) assert(q.dequeue(t) && t.id==i);
    for(int i=101;i<=150;i++) assert(q.enqueue({i,"B","Printer",1}));
    for(int i=0;i<100;i++) assert(q.at(i).id==i+51);
    assert(q.remove(0,t) && t.id==51);
    assert(q.remove(48,t) && t.id==100);
    assert(q.remove(q.size()-1,t) && t.id==150);
    for(int i=1;i<q.size();i++) assert(q.at(i-1).id<q.at(i).id);
    assert(q.insert(48,{100,"A","WiFi",1}));
    assert(q.at(48).id==100);
    ActionStack s; Action a;
    assert(s.empty() && !s.pop(a));
    s.push({"add",{1,"A","WiFi",10},0,1});
    assert(s.pop(a) && a.ticket.id==1 && s.empty());
    for(int i=0;i<100;i++) s.push({"add",{i,"A","WiFi",1},i,i});
    for(int i=99;i>=0;i--) assert(s.pop(a) && a.ticket.id==i);
    assert(s.empty()); // linked stack has no fixed capacity
    HelpDesk d;
    assert(!d.serve(t) && !d.cancel(1));
    assert(!d.add("A","WiFi",0));
    assert(d.add("A","WiFi",10) && d.add("B","Printer",15) && d.add("A","Password",5));
    std::ostringstream out;
    d.searchId(2,out); assert(out.str().find("Position: 2, estimated wait: 10")!=string::npos);
    out.str(""); d.searchName("A",out); assert(out.str().find("estimated wait: 25")!=string::npos);
    out.str(""); d.waiting().print(out); assert(out.str().find("Total waiting minutes: 30")!=string::npos);
    assert(d.cancel(2) && d.waiting().at(1).id==3);
    assert(d.serve(t) && t.id==1 && d.servedCount()==1);
    assert(d.cancel(3) && d.waiting().empty());
    assert(d.add("C","WiFi",5) && d.waiting().at(0).id==4);
    cout<<"All M1 and M2 tests passed.\n";
}
