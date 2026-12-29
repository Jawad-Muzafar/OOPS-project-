#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include "classes.h"
#include <vector>
using namespace std;
// Car class implementation
Car::Car(int id, string brand, double rentalperDay, bool isAvailable)
    : id(id), brand(brand), rentalperDay(rentalperDay), isAvailable(isAvailable) {}
int Car::getId() const {
    return id;
}
string Car::getBrand() const {
    return brand;
}
double Car::getRentalPerDay() const {
    return rentalperDay;
}
bool Car::getstatus() const {
    return isAvailable;
}
void Car::setstatus(bool status) {
    isAvailable = status;
}
void Car::setRentalPerDay(double rentalperDay) {
    this->rentalperDay = rentalperDay;
}
void Car::displayDetails() {
    cout << "Car ID: " << id << ", Brand: " << brand << ", Rental per day: " << rentalperDay << ", Available: " << (isAvailable ? "Yes" : "No") << endl;
}
// Booking class implementation
Booking::Booking(int bookingId, int customerId, int carId, int rentalDays, double totalCost)
    : bookingId(bookingId), customerId(customerId), carId(carId), rentalDays(rentalDays), totalCost(totalCost), isactive(true) {}
void Booking::calculateTotalCost(double rentalperDay) {
    totalCost = rentalDays * rentalperDay;
}
void Booking::generateInvoice() {
    cout << "Invoice for Booking ID: " << bookingId << endl;
    cout << "Customer ID: " << customerId << endl;
    cout << "Car ID: " << carId << endl;
    cout << "Rental Days: " << rentalDays << endl;
    cout << "Total Cost: $" << totalCost << endl;
}
int Booking::getBookingId() const {
    return bookingId;
}
int Booking::getCustomerId() const {
    return customerId;
}
int Booking::getCarId() const {
    return carId;
}
int Booking::getRentalDays() const {
    return rentalDays;
}
double Booking::getTotalCost() const {
    return totalCost;
}
void Booking::setIsActive(bool isactive) {
    this->isactive = isactive;
}
bool Booking::getIsActive() const {
    return isactive;
}
// User class implementation
User::User(int userId, string name, string password)
    : userId(userId), name(name), password(password) {}
void User::login(string name, string password) {
    if (this->name == name && this->password == password) {
        cout << "Login successful!" << endl;
    } else {
        cout << "Invalid credentials!" << endl;
    }
}
int User::getUserId() const {
    return userId;
}
string User::getName() const {
    return name;
}
string User::getPassword() const {
    return password;
}
// Admin class implementation
Admin::Admin(int userId, string name, string password)
    : User(1, "Jawad", "admin123") {}
void Admin::displayMenu(vector<Car> &cars, vector<Booking> &bookings) {
    cout << "Admin Menu" << endl;
    int choice=0;
    string id;
    while (choice != 5) {
        cout << "1. Add Car" << endl;
        cout << "2. Remove Car" << endl;
        cout << "3. View All Cars" << endl;
        cout << "4. Update Prices" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
    try {
    if (choice < 1 || choice > 5) {
        throw choice;
    }
    } catch (int choice) {
        cout << "Invalid choice" << endl;
    }
        switch (choice) {
            case 1:
                addCar(cars);
                break;
            case 2:
                cout<<"Enter the car id you want to remove"<<endl;
                cin>>id;
                removeCar(stoi(id), cars);
                break;
            case 3:
                viewAllCars(cars);
                break;
            case 4:
                cout<<"Enter the car id you want to update"<<endl;
                cin>>id;
                double newPrice;
                cout<<"Enter the new price"<<endl;
                cin>>newPrice;
                updateprices(stoi(id), newPrice, cars);
                break;
            case 5:
                cout << "Exiting Admin Menu." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}
void Admin::saveRecord(ofstream &file) {
    file << userId << "," << name << "," << password << endl;
}
void Admin::addCar(vector<Car> &cars) {
    int id;
    string brand;
    double rentalperDay;
    cout << "Enter Car ID: ";
    cin >> id;
    cout << "Enter Car Brand: ";
    cin >> brand;
    cout << "Enter Rental per Day: ";
    cin >> rentalperDay;
    cars.emplace_back(id, brand, rentalperDay, true);
    cout << "Car added successfully!" << endl;
}
void Admin::removeCar(int carId, vector<Car>& cars) {
    for (auto it = cars.begin(); it != cars.end(); ++it) {
        if (it->getId() == carId) {
            if (!it->getstatus())
                throw runtime_error("Car is currently rented and cannot be removed.");

            cars.erase(it);
            cout << "Car removed successfully!" << endl;
            return;
        }
    }
    throw runtime_error("Car nahi mili");
}
void Admin::viewAllCars(const vector<Car> &cars) {
    cout << "All Cars:" << endl;
    for (const auto &car : cars) {
        const_cast<Car&>(car).displayDetails();
    }
}
void Admin::updateprices(int carId, double newPrice, vector<Car> &cars) {
    for (auto &car : cars) {
        if (car.getId() == carId) {
            car.setRentalPerDay(newPrice);
            cout << "Price updated successfully!" << endl;
            return;
        }
    }
    throw runtime_error("Car cannot be found.");
}
// Customer class implementation
Customer::Customer(int userId, string name, string password)
    : User(userId, name, password) {}
void Customer::displayMenu(vector<Car> &cars, vector<Booking> &bookings) {
    cout << "Customer Menu" << endl;
    int choice=0;
    string id;
    while (choice != 5) {
        cout << "1. View Available Cars" << endl;
        cout << "2. Rent Car" << endl;
        cout << "3. Return Car" << endl;
        cout << "4. View Booking History" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
    try {
    if (choice < 1 || choice > 5) {
        throw choice;
    }
    } catch (int choice) {
        cout << "Invalid choice" << endl;
    }
        switch (choice) {
            case 1:
                viewAvailableCars(cars);
                break;
            case 2:
                cout<<"Enter the car id you want to rent"<<endl;
                cin>>id;
                rentCar(stoi(id), cars, bookings);
                break;
            case 3:
                cout<<"Enter the car id you want to return"<<endl;
                cin>>id;
                returnCar(stoi(id), cars, bookings);
                break;
            case 4:
                viewBookingHistory(bookings);
                break;
            case 5:
                cout << "Exiting Customer Menu." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}
void Customer::saveRecord(ofstream &file) {
    file << userId << "," << name << "," << password << endl;
}
void Customer::viewAvailableCars(const vector<Car> &cars) {
    cout << "Available Cars:" << endl;
    for (const auto &car : cars) {
        if (car.getstatus()) {
            const_cast<Car&>(car).displayDetails();
        }
    }
}
void Customer::rentCar(int carId, vector<Car> &cars, vector<Booking> &bookings) {
    for (auto &car : cars) {
        if (car.getId() == carId && car.getstatus()) {
            int rentalDays;
            cout << "Enter number of rental days: ";
            cin >> rentalDays;
            Booking booking(bookings.size() + 1, userId, carId, rentalDays, 0);
            booking.calculateTotalCost(car.getRentalPerDay());
            bookings.push_back(booking);
            car.setstatus(false);
            cout << "Car rented successfully!" << endl;
            return;
        }
    }
    throw runtime_error("Car is not available for rent.");
}
void Customer::returnCar(int carId, vector<Car> &cars, vector<Booking> &bookings) {
    for (auto &booking : bookings) {
        if (booking.getCarId() == carId && booking.getCustomerId() == userId && booking.getIsActive()) {
            booking.setIsActive(false);
            for (auto &car : cars) {
                if (car.getId() == carId) {
                    car.setstatus(true);
                    cout << "Car returned successfully!" << endl;
                    cout << "Total bill: PKR " << booking.getTotalCost() << endl;
                    return;
                }
            }
        }
    }
    throw runtime_error("No active booking found for this car.");
}
void Customer::viewBookingHistory(const vector<Booking> &bookings) {
    cout << "Booking History:" << endl;
    for (const auto &booking : bookings) {
        if (booking.getCustomerId() == userId) {
            cout << "Booking ID: " << booking.getBookingId() << ", Car ID: " << booking.getCarId()
                 << ", Rental Days: " << booking.getRentalDays() << ", Total Cost: $" << booking.getTotalCost()
                 << ", Active: " << (booking.getIsActive() ? "Yes" : "No") << endl;
        }
    }
}
// CarRentalSystem class implementation
void CarRentalSystem::loadData() {
    ifstream carFile("car.txt");
    bool hasCarFile = carFile.is_open();
    ifstream file("data.txt");
    string line;
    string section;
    bool hasCarSection = false;
    bool hasCustomerSection = false;
    if (file.is_open()) {
        while (getline(file, line)) {
            if (line == "CARS" || line == "BOOKINGS" || line == "CUSTOMERS") {
                section = line;
                hasCarSection = hasCarSection || section == "CARS";
                hasCustomerSection = hasCustomerSection || section == "CUSTOMERS";
                continue;
            }

            istringstream record(line);
            vector<string> fields;
            string field;
            while (record >> field) {
                fields.push_back(field);
            }
            if (fields.empty()) {
                continue;
            }

            if (section == "CARS" || (section.empty() && fields.size() == 4)) {
                if (fields.size() != 4) {
                    throw runtime_error("Invalid car record in data.txt: " + line);
                }
                cars.emplace_back(stoi(fields[0]), fields[1], stod(fields[2]), fields[3] == "1");
            } else if (section == "BOOKINGS" || (section.empty() && fields.size() == 6)) {
                if (fields.size() != 6) {
                    throw runtime_error("Invalid booking record in data.txt: " + line);
                }
                Booking booking(stoi(fields[0]), stoi(fields[1]), stoi(fields[2]),
                                stoi(fields[3]), stod(fields[4]));
                booking.setIsActive(fields[5] == "1");
                bookings.push_back(booking);
            } else if (section == "CUSTOMERS" || (section.empty() && fields.size() == 3)) {
                if (fields.size() != 3) {
                    throw runtime_error("Invalid customer record in data.txt: " + line);
                }
                users.push_back(new Customer(stoi(fields[0]), fields[1], fields[2]));
            } else {
                throw runtime_error("Invalid record in data.txt: " + line);
            }
        }
    }

    if (!hasCarSection && cars.empty() && hasCarFile) {
        string carId, brand;
        double rentalPerDay;
        bool isAvailable;
        while (carFile >> carId >> brand >> rentalPerDay >> isAvailable) {
            cars.emplace_back(stoi(carId), brand, rentalPerDay, isAvailable);
        }
    }

    if (!hasCustomerSection && users.empty()) {
        ifstream customerFile("customer.txt");
        int userId;
        string name, password;
        while (customerFile >> userId >> name >> password) {
            users.push_back(new Customer(userId, name, password));
        }
    }
}
void CarRentalSystem::saveData() {
    ofstream carFile("car.txt");
    if (!carFile.is_open()) {
        throw runtime_error("Could not open car.txt.");
    }
    ofstream customerFile("customer.txt");
    if (!customerFile.is_open()) {
        throw runtime_error("Could not open customer.txt.");
    }
    ofstream file("data.txt");
    if (!file.is_open()) {
        throw runtime_error("Could not open data.txt.");
    }

    file << "CARS" << endl;
    for (const auto &car : cars) {
        carFile << car.getId() << " " << car.getBrand() << " "
                << car.getRentalPerDay() << " " << car.getstatus() << endl;
        file << car.getId() << " " << car.getBrand() << " "
             << car.getRentalPerDay() << " " << car.getstatus() << endl;
    }

    file << "BOOKINGS" << endl;
    for (const auto &booking : bookings) {
        file << booking.getBookingId() << " " << booking.getCustomerId() << " "
             << booking.getCarId() << " " << booking.getRentalDays() << " "
             << booking.getTotalCost() << " " << booking.getIsActive() << endl;
    }

    file << "CUSTOMERS" << endl;
    for (const auto &user : users) {
        customerFile << user->getUserId() << " " << user->getName() << " "
                     << user->getPassword() << endl;
        file << user->getUserId() << " " << user->getName() << " "
             << user->getPassword() << endl;
    }
}
void CarRentalSystem::registerCustomer(string name, string password) {
    int userId = users.size() + 1;
    users.push_back(new Customer(userId, name, password));
    cout << "Customer registered successfully!" << endl;
}
void CarRentalSystem::loginUser(string name, string password) {
    if (name == "Jawad" && password == "admin123") {
        Admin admin(1, name, password);
        cout << "Login successful!" << endl;
        admin.displayMenu(cars, bookings);
        return;
    }

    for (const auto &user : users) {
        if (user->getName() == name && user->getPassword() == password) {
            cout << "Login successful!" << endl;
            user->displayMenu(cars, bookings);
            return;
        }
    }
    throw runtime_error("Invalid credentials.");
}
void CarRentalSystem::getcars() {
    cout << "Cars in the system:" << endl;
    for (const auto &car : cars) {
        const_cast<Car&>(car).displayDetails();

    }
}
void CarRentalSystem::getbookings() {
    cout << "Bookings in the system:" << endl;
    for (const auto &booking : bookings) {
        cout << "Booking ID: " << booking.getBookingId() << ", Customer ID: " << booking.getCustomerId()
             << ", Car ID: " << booking.getCarId() << ", Rental Days: " << booking.getRentalDays()
             << ", Total Cost: " << booking.getTotalCost() << ", Active: " << (booking.getIsActive() ? "Yes" : "No") << endl;
    }
}