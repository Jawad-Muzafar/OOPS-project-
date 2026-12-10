#include <iostream>
#include "classes.h"
#include <string>
using namespace std;
void User::displayDetails() {
    cout << "ID: " << id << ", Name: " << name << ", Age: " << age << endl;
}
void Admin::displayMenu() {
    cout << "Admin Menu" << endl;
    cout << "1. Add Car" << endl;
    cout << "2. Remove Car" << endl;
    cout << "3. View All Cars" << endl;
};