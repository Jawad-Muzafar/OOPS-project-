#ifndef CLASSES_H
#define CLASSES_H
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class Car
{
private:
    int id;
    string brand;
    double rentalperDay;
    bool isAvailable;

public:
    Car(int id, string brand, double rentalperDay, bool isAvailable);
    int getId() const;
    string getBrand() const;
    double getRentalPerDay() const;
    bool getstatus() const;
    void setstatus(bool status);
    void setRentalPerDay(double rentalperDay);
    void displayDetails();
};
class Booking
{
private:
    int bookingId;
    int customerId;
    int carId;
    int rentalDays;
    double totalCost;
    bool isactive;

public:
    Booking(int bookingId, int customerId, int carId, int rentalDays, double totalCost);
    void calculateTotalCost(double rentalperDay);
    void generateInvoice();
    int getBookingId() const;
    int getCustomerId() const;
    int getCarId() const;
    int getRentalDays() const;
    double getTotalCost() const;
    void setIsActive(bool isactive);
    bool getIsActive() const;
};
class User
{
protected:
    int userId;
    string name;
    string password;

public:
    User(int userId, string name, string password);
    void login(string name, string password);
    int getUserId() const;
    string getName() const;
    string getPassword() const;
    virtual void displayMenu(vector<Car> &cars, vector<Booking> &bookings) = 0;
    virtual void saveRecord(ofstream &file) = 0;
    virtual ~User()=default;
};
class Admin : public User
{
public:
    Admin(int userId, string name, string password);
    void displayMenu(vector<Car> &cars, vector<Booking> &bookings) override;
    void saveRecord(ofstream &file) override;
    void addCar(vector<Car> &cars);
    void removeCar(int carId, vector<Car> &cars);
    void viewAllCars(const vector<Car> &cars);
    void updateprices(int carId, double newPrice, vector<Car> &cars);
};
class Customer : public User
{
public:
    Customer(int userId, string name, string password);
    void displayMenu(vector<Car> &cars, vector<Booking> &bookings) override;
    void saveRecord(ofstream &file) override;
    void viewAvailableCars(const vector<Car> &cars);
    void rentCar(int carId, vector<Car> &cars, vector<Booking> &bookings);
    void returnCar(int carId, vector<Car> &cars, vector<Booking> &bookings);
    void viewBookingHistory(const vector<Booking> &bookings);
    ~Customer() override = default;
};
class CarRentalSystem
{
private:
    vector<Car> cars;
    vector<Booking> bookings;
    vector<User *> users;

public:
    void loadData();
    void saveData();
    void registerCustomer(string name, string password);
    void loginUser(string name, string password);
    void getcars();
    void getbookings();
    ~CarRentalSystem()=default;
};

#endif // CLASSES_H