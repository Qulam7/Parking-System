#include <stdio.h>
#include "storage.h"
#include "parking.h"
#include <stdlib.h>
#include <string.h>
#pragma warning(disable:4996) 
int main(int argc, char* argv[])
{
	int count = 0;
	int capacity = 100;
	ParkingRecord* records = malloc(capacity * sizeof(ParkingRecord));   // Allocate memory dynamically for parking records
	if (records == NULL) {
		printf("Memory allocation failed!\n");
		return 1;
	}
	
	loadRecordsFromFile(records, &count, capacity);   // Load existing records from the file


	if (argc == 2) {    // Handle command-line arguments
		if (strcmp(argv[1], "--count") == 0) {
			printf("Total records: %d\n", count);
		}
		else if (strcmp(argv[1], "--list") == 0) {
			displayVehicle(records, count);
		}
		else {
			printf("Invalid Argument!\n");
			free(records);
			return 1;
		}
		free(records);
		return 0;
	}
	if (argc > 2) {
		printf("Too many arguments!\n");
		free(records);
		return 1;
	}
	int choice;
	do {    // Display the main menu and process user choices
		printf("==== Welcome to the Parking System! ====\n");
		printf("1. Add Vehicle\n");
		printf("2. Search Vehicles\n");
		printf("3. Filter Vehicles\n");
		printf("4. Edit Vehicles\n");
		printf("5. Delete Vehicle\n");
		printf("6. Sort Vehicles\n");
		printf("7. Display All Vehicles\n");
		printf("8. Show Total Records\n");
		printf("9. Checkout and Payment System\n");
		printf("0. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		switch (choice) {
		case 1:
			addVehicle(records, &count, capacity);
			break;

		case 2:
			searchVehicle(records, count);
			break;

		case 3:
			filterVehicles(records, count);
			break;

		case 4:
			editVehicle(records, count);
			break;

		case 5:
			deleteVehicle(records, &count);
			break;

		case 6:
			sortVehicles(records, count);
			break;

		case 7:
			displayVehicle(records,count);
			break;

		case 8:
			printf("Total Records: %d\n", count);
			break;
		case 9:
			checkoutAndPayment(records, count);
			break;

		case 0:
			printf("Goodbye!\n");
			break;

		default:
			printf("Invalid choice!\n");
		}
	} while (choice != 0);
	saveRecordsToFile(records, count);   // Save records before exiting the program
	free(records);
	return 0;
}