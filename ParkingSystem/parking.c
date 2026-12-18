#include <stdio.h>
#include "parking.h"
#pragma warning(disable:4996)
void addVehicle(ParkingRecord* records, int* count, int capacity) {
    if (*count >=capacity) {
        printf("Array is full!\n");
        return;
    }
	printf("Enter your ID: ");
	scanf("%d", &records[*count].id);
    printf("Enter your Parking spot: ");
    scanf("%d", &records[*count].parkingSpot);
    printf("Enter your Plate Number: ");
    scanf("%14s", records[*count].plateNumber);
	printf("Enter your First Name: ");
	scanf("%29s", records[*count].owner.firstName);
    printf("Enter your Last Name: ");
	scanf("%29s", records[*count].owner.lastName);
	printf("Enter your hour: ");
	scanf("%d", &records[*count].entryTime.hours);
	printf("Enter your entry minutes: ");
	scanf("%d", &records[*count].entryTime.minutes);
	printf("Enter your hourly rate: ");
	scanf("%lf", &records[*count].hourlyRate);
	printf("Enter your vehicle type (0 for SUV, 1 for CAR, 2 for MOTORCYCLE, 3 for VAN): ");
	int type;
	scanf("%d", &type);
	if (type < 0 || type > 3) {
		printf("Invalid vehicle type!\n");
		return;
	}
	records[*count].vehicleType = type;
	records[*count].parkingStatus = ACTIVE;
	(*count)++;
	printf("Vehicle added successfully!\n");
}
void displayVehicle(const ParkingRecord* records, int count) {
	if (count == 0) {
		printf("No records to display.\n");
		return;
	}
	for (int i = 0; i < count; i++) {
		printf("ID: %d\n", records[i].id);
		printf("Parking Spot: %d\n", records[i].parkingSpot);
		printf("Plate Number: %s\n", records[i].plateNumber);
		printf("Owner: %s %s\n", records[i].owner.firstName, records[i].owner.lastName);
		printf("Entry Time: %02d:%02d\n", records[i].entryTime.hours, records[i].entryTime.minutes);
		printf("Hourly Rate: %.2f\n", records[i].hourlyRate);
		printf("Vehicle Type: ");
		switch (records[i].vehicleType) {
		case SUV:
			printf("SUV\n");
			break;
		case CAR:
			printf("CAR\n");
			break;
		case MOTORCYCLE:
			printf("MOTORCYCLE\n");
			break;
		case VAN:
			printf("VAN\n");
			break;
		default:
			printf("Unknown\n");
			break;
		}
		printf("Parking Status: %s\n", records[i].parkingStatus == ACTIVE ? "ACTIVE" : "COMPLETED");
	}
}