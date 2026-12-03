#ifndef CLASSES_H
#define CLASSES_H
#include <iostream> 
#include <string>
#include <vector>
using namespace std;
// Class definitions and declarations go here
class User{
protected:
    int userId;
    string name;
    string password;
public:
    User(int id ,string name,string password);
    bool login(int id,string name,string password) const;
     virtual void displayMeinu()=0;
     virtual ~User();
     int getid() const;
     int getname()const;
};
class Admin:public User{
    public:
    void addCar(Car c);
    void removeCar(string id);
    void viewAllCars();
    void displayMeinu();
};
class Customer:public User{
public:
    void viewAvailableCars();
    void rentCar(string id);
    void returnCar(string id);
    void displayMenu();
};
class Car{
private:
    string carId;
    string brand;
    double rentPerDay;
    bool isAvailable;
public:
    bool getStatus();
    void setStatus();
    void displayDetails();
};
class Booking{
private:
    int bookingId;
    int customerId;
    string carId;
    int totalDays;
    double totalBill;
public:
    void calculateBill();
    void generateInvoice();
};
class CarRentalSystem{
private:
    vector<Car> cars;
    vector<Booking> bookings;
public:
 void loadData() ;
 void saveData() ;
 void processRental() ;
};
#endif // CLASSES_H