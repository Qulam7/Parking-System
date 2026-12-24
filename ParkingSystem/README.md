# Shopping Mall Parking System

# Project Description

The Shopping Mall Parking System is a command-line application developed in C as an individual term project for the CSCI 1101 – Programming Principles I course at ADA University.

The purpose of this project is to manage vehicle registration, parking records, parking duration and payments through a simple and user-friendly interface.

# Implemented Features

- Vehicle registration
- Display all parking records
- Display total number of records
- Dynamic memory allocation
- Interactive command-line menu
- Save and load parking records using files
- Search vehicles by different attributes
- Filter vehicles using multiple criteria
- Edit vehicle information
- Delete parking records
- Sort records by different attributes using Bubble Sort
- Command-line arguments
- Duplicate vehicle ID prevention
- Parking spot availability validation
- Basic input validation and error handling
- Vehicle checkout and payment calculation
- Parking duration calculation across multiple days
- Payment confirmation
- Storage of completed payment records
- Prevention of repeated payments

# Checkout and Payment System

The payment system calculates the total parking fee based on the vehicle's entry time, exit time, day difference and hourly rate.

The user enters the exit time and the number of calendar days between entry and exit. The program calculates the parking duration and total payment amount in AZN.

After payment confirmation, the parking status changes from ACTIVE to COMPLETED, and the payment information is stored in the vehicle record.

The system simulates payment confirmation and does not process real financial transactions.

# Technologies and Concepts

- C Programming Language
- Microsoft Visual Studio
- Git and GitHub
- Arrays and Pointers
- Structures and Nested Structures
- Enumerations
- Dynamic Memory Allocation
- Modular Programming
- Header Guards
- File Handling
- Linear Search
- Bubble Sort
- Multi-Criteria Filtering
- Command-Line Arguments
- Input Validation
- Top-Down Design

# Project Structure

| File | Description |
|---|---|
| main.c | Main menu, command-line arguments and program execution |
| parking.h | Data structures, enumerations and function declarations |
| parking.c | Parking management and payment functions |
| storage.h | File operation declarations |
| storage.c | Data storage and retrieval |
| parking_data.txt | Parking records and payment information generated during execution |
| README.md | Project documentation |

# How to Run

1. Clone or download the repository.
2. Open the solution in Microsoft Visual Studio.
3. Build the project.
4. Press Ctrl + F5 to run the application.
5. Select an operation from the main menu.
6. Select 0 to exit the application and save the records.

# Main Menu

- 1. Add Vehicle
- 2. Search Vehicles
- 3. Filter Vehicles
- 4. Edit Vehicles
- 5. Delete Vehicle
- 6. Sort Vehicles
- 7. Display All Vehicles
- 8. Show Total Records
- 9. Checkout and Payment System
- 0. Exit

# Command-Line Arguments

The application supports two operations without opening the interactive main menu.

- `ParkingSystem.exe --count` – Displays the total number of parking records.
- `ParkingSystem.exe --list` – Displays all stored parking records.

Running the application without additional arguments opens the interactive main menu.

# Data Storage

Parking records are stored in a text file named `parking_data.txt`.

The application loads existing records when it starts and saves updated records when the user exits normally.

Payment information, including exit time, day difference, parking duration and total fee, is also stored in the file.

# Known Limitations

- The application supports a maximum of 100 parking records.
- Parking time and calendar day difference are entered manually.
- Payments are simulated rather than processed through a real payment service.

# Author

- **Name: Qulam Pashayev
- **University: ADA University
- **Course: CSCI 1101 – Programming Principles I
- **Semester: Fall 2026