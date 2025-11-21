#include "Bank.hpp"
#include <iostream>
using namespace std;

Bank::Bank(string name):name(name){};
string Bank::getName() {
    return this->name;
}