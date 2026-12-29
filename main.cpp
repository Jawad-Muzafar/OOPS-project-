#include <iostream>
#include "classes.h"
#include <fstream>
#include "functions.cpp"
#include <string>
#include <vector>
using namespace std;

int main() {
    CarRentalSystem system;
    system.loadData();
    int choice = 0;
    while (choice != 3) {
        cout << "Welcome to the Car Rental System!" << endl;
        cout << "1. Register as Customer" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name, password;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your password: ";
                cin >> password;
                system.registerCustomer(name, password);
                break;
            }
            case 2: {
                string name, password;
                cout << "Enter your name: ";
                cin >> name;
                cout << "Enter your password: ";
                cin >> password;
                try {
                    system.loginUser(name, password);
                } catch (const runtime_error& error) {
                    cout << error.what() << endl;
                }
                break;
            }
            case 3:
                cout << "Exiting the system." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
        system.saveData();
    }
    return 0;
}