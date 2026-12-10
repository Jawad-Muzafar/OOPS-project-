#include "classes.h"
#include <iostream>
#include <string>
using namespace std;
int main() {
    int choice;
    try {
        cout << "Enter the mode"
             << "1. Admin mode"
             << "2. Customer mode" << endl;
        cin >> choice;

        if (choice == 1) {
            Admin admin;
            admin.displayMenu();
        } else if (choice == 2) {
            Customer customer;
            customer.displayMenu();
        } else {
            throw choice;
        }
    } catch (int choice) {
        cout << "Invalid choice" << endl;
    }

    return 0;
}