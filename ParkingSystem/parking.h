#ifndef PARKING_H
#define PARKING_H
typedef struct {  // Stores vehicle owner's personal information

    char firstName[30];
    char lastName[30];
} Owner;
typedef struct {  
    int hours;
    int minutes;
} EntryTime;
typedef enum {  
    SUV,
	CAR,
	MOTORCYCLE,
	VAN
} VehicleType;
typedef enum {
	ACTIVE,
	COMPLETED
} ParkingStatus;
typedef struct {  // Stores all information about a parking record
    int id;
    int parkingSpot;
    VehicleType vehicleType;
    Owner owner;
	EntryTime entryTime;
    double hourlyRate;
    ParkingStatus parkingStatus;
    char plateNumber[15];
	EntryTime exitTime;
	int dayDifference;
	double duration; // in hours
	double totalfee;
} ParkingRecord;
void addVehicle(ParkingRecord* records, int* count, int capacity);   // Function prototypes
void displayVehicle(const ParkingRecord* records, int count);
void searchVehicle(const ParkingRecord* records, int count);
void filterVehicles(const ParkingRecord* records, int count);
void editVehicle(ParkingRecord* records, int count);
void deleteVehicle(ParkingRecord* records, int* count);
void sortVehicles(ParkingRecord* records, int count);
void checkoutAndPayment(ParkingRecord* records, int count);
#endif