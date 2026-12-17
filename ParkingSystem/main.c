#include <stdio.h>
#include "parking.h"
#pragma warning(disable:4996) 
int main()
{
	int choice;
	do {
		printf("==== Welcome to the Parking System! ====\n");
		printf("1. Add Vehicle\n");
		printf("2. Search Vehicles\n");
		printf("3. Filter Vehicles\n");
		printf("4. Edit Vehicles\n");
		printf("5. Delete Vehicle\n");
		printf("6. Sort Vehicles\n");
		printf("7. Display All Vehicles\n");
		printf("8. Show Total Records\n");
		printf("0. Exit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
		switch (choice) {
		case 1:
			printf("Add Vehicle\n");
			break;

		case 2:
			printf("Search Vehicles\n");
			break;

		case 3:
			printf("Filter Vehicles\n");
			break;

		case 4:
			printf("Edit Vehicles\n");
			break;

		case 5:
			printf("Delete Vehicle\n");
			break;

		case 6:
			printf("Sort Vehicles\n");
			break;

		case 7:
			printf("Display All Vehicles\n");
			break;

		case 8:
			printf("Show Total Records\n");
			break;

		case 0:
			printf("Goodbye!\n");
			break;

		default:
			printf("Invalid choice!\n");
		}
	} while (choice != 0);
	return 0;
}