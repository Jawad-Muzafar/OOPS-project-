#ifndef CLASSES_H
#define CLASSES_H
#include <iostream> 
#include <string>
#include <vector>
using namespace std;
// Class definitions and declarations go here
class User{
    protected:
        int id;
        string name;
        int age;
    public:
        User(int id, string name, int age);
        virtual void displayMenu() = 0; // Pure virtual function
        void displayDetails();
};
class Admin : public User {
    public:
        Admin(int id, string name, int age);
        void displayMenu() override;
        void addCar(Car car);
        void removeCar(int carId);
        void viewAllCars();
};
class Customer : public User {
    public:
        Customer(int id, string name, int age);
        void displayMenu() override;
        void viewAvailableCars();
        void rentCar(int carId);
        void returnCar(int carId);
};
class Car {
    private:
        int id;
        string model;
        string brand;
        double rentalperDay;
        bool isAvailable;
    public:
        Car(int id, string model, string brand);
        void displayDetails();
        void setAvailability(bool availability);
        void getAvailability();
};
class Booking{
    private:
        int bookingId;
        int customerId;
        int carId;
        int rentalDays;
        double totalCost;
    public:
        Booking(int bookingId, int customerId, int carId, int rentalDays, double totalCost);
        void calculateTotalCost(double rentalperDay);
        void generateInvoice();
};
class CarRentalSystem{
    vector<Car> cars;
    vector<Booking> bookings;
    public:
    void loadData();
    void saveData();
    void processBooking(int customerId, int carId, int rentalDays);
};
#endif // CLASSES_H