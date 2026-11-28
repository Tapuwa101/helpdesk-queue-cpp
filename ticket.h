#pragma once
#include <string>
using namespace std;
class Ticket {
public:
    int id;
    string name, category;
    int minutes;
    int arrival = 0;
};

