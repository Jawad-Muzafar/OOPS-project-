# Car Rental Management System

A console-based car rental management system written in C++. It demonstrates object-oriented programming with cars, bookings, users, an administrator, and customers. The program stores its records in local text files.

## Features

### Administrator

- Add a car with its ID, brand, and daily rental price.
- View every car and its availability.
- Update a car's daily price.
- Remove a car, provided it is not currently rented.

### Customer

- Register an account and log in.
- View available cars.
- Rent an available car for a number of days.
- Return a rented car.
- View booking history.

The rental cost is calculated as:

```text
daily rental price × number of rental days
```

## Requirements

- A C++ compiler, such as MinGW-w64 (`g++`) on Windows.
- No third-party libraries are required.

## Build and run

Open a terminal in the project directory and compile `main.cpp`:

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o CarRentalSystem.exe
```

Run the program from the same directory:

```powershell
.\CarRentalSystem.exe
```

`main.cpp` includes `functions.cpp` directly, so compile **only `main.cpp`** with this command. Do not also pass `functions.cpp` to the compiler, or the function definitions may be linked twice.

The application reads and writes its text files relative to the program's current working directory. Run it from the project directory to use the data files stored there.

## Using the application

The first menu offers:

1. **Register as Customer** — enter a name and password.
2. **Login** — enter administrator or registered customer credentials.
3. **Exit** — save the current records and close the program.

Customer and car-brand input currently uses `cin >>`, so enter each as a single word without spaces.

### Administrator login

The administrator account is currently hard-coded in `functions.cpp`:

- Name: `Jawad`
- Password: `admin123`

Change these values in the source before distributing the program. This project stores passwords as plain text and is intended for learning, not production use.

## Data files

The application saves a snapshot after each main-menu action. It rewrites the files with the latest records rather than appending, which prevents duplicate records and ensures removals or updates are reflected.

- **`car.txt`** — one car per line:
  ```text
  carId brand rentalPerDay isAvailable
  ```
- **`customer.txt`** — one registered customer per line:
  ```text
  userId name password
  ```
- **`data.txt`** — combined system data, divided into `CARS`, `BOOKINGS`, and `CUSTOMERS` sections. Booking rows contain:
  ```text
  bookingId customerId carId rentalDays totalCost isActive
  ```

`data.txt` is the combined snapshot. The separate car and customer files provide category-specific copies. The program can also read older unsectioned records from `data.txt`.

The repository may contain a `booking.txt` file, but the current program does not read or write it; booking records are stored in the `BOOKINGS` section of `data.txt`.

## Source files

- **`main.cpp`** — program entry point, main menu, and save calls.
- **`classes.h`** — declarations for `Car`, `Booking`, `User`, `Admin`, `Customer`, and `CarRentalSystem`.
- **`functions.cpp`** — class implementations, menus, booking operations, login, and file persistence.

## Notes and limitations

- A car that has an active rental cannot be removed.
- The program uses local text files, not a database.
- Names, brands, and passwords cannot contain spaces with the current input method.
- Passwords are stored in plain text; do not use real or reused passwords.
