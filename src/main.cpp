#include "helpdesk.h"
int main() {
    HelpDesk desk; string cmd;
    cout << "Help Desk Ticket System\n";
    while (true) {
        cout << "\nadd | serve | print | search id | search name | cancel | exit\n> ";
        if (!getline(cin,cmd) || cmd=="exit") break;
        if (cmd=="add") {
            string name,category,s; int minutes;
            cout<<"Student name: "; getline(cin,name);
            cout<<"Category: "; getline(cin,category);
            cout<<"Minutes needed: "; getline(cin,s);
            cout<<(number(s,minutes)&&desk.add(name,category,minutes)?"Ticket added.\n":"Could not add ticket.\n");
        } else if(cmd=="serve") {
            Ticket t; if(desk.serve(t)) cout<<"Served #"<<t.id<<" ("<<t.name<<")\n"; else cout<<"Queue is empty.\n";
        } else if(cmd=="print") desk.waiting().print();
        else if(cmd=="search id" || cmd=="cancel") {
            string s; int id; cout<<"Ticket ID: "; getline(cin,s);
            if(!number(s,id)) cout<<"Invalid ID.\n";
            else if(cmd=="search id") desk.searchId(id);
            else cout<<(desk.cancel(id)?"Ticket cancelled.\n":"Ticket not found.\n");
        } else if(cmd=="search name") { string name; cout<<"Student name: "; getline(cin,name); desk.searchName(name); }
        else cout<<"Unknown command.\n";
    }
}
