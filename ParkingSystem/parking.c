#include <stdio.h>
#include "parking.h"
#include <string.h>
#pragma warning(disable:4996)
void addVehicle(ParkingRecord* records, int* count, int capacity) {
	if (*count >= capacity) {   // Check if the array has reached its capacity
		printf("Array is full!\n");
		return;
	}
	printf("Enter your ID: ");
	scanf("%d", &records[*count].id);
	if (records[*count].id < 0)
	{
		printf("ID cannot be negative!\n");
		return;
	}
	for (int i = 0;i < *count;i++)   // Check for duplicate vehicle ID
	{
		if (records[i].id == records[*count].id)
		{
			printf("ID already exists!\n");
			return;
		}
	}
	
	printf("Enter your Parking spot: ");
	scanf("%d", &records[*count].parkingSpot);
	if (records[*count].parkingSpot < 0)
	{
		printf("Parking spot cannot be negative!\n");
		return;
	}
	for (int i = 0;i < *count;i++)   // Check if the parking spot is already occupied
	{
		if (records[i].parkingSpot == records[*count].parkingSpot)
		{
			if (records[i].parkingStatus == ACTIVE)
			{
				printf("Parking spot already exists!\n");
				return;
			}
		}
	}
	printf("Enter your Plate Number: ");
	scanf("%14s", records[*count].plateNumber);
	printf("Enter your First Name: ");
	scanf("%29s", records[*count].owner.firstName);
	printf("Enter your Last Name: ");
	scanf("%29s", records[*count].owner.lastName);
	printf("Enter your hour: ");
	scanf("%d", &records[*count].entryTime.hours);
	if(records[*count].entryTime.hours < 0 || records[*count].entryTime.hours > 23)
	{
		printf("Invalid entry hour!\n");
		return;
	}
	printf("Enter your entry minutes: ");
	scanf("%d", &records[*count].entryTime.minutes);
	if(records[*count].entryTime.minutes < 0 || records[*count].entryTime.minutes > 59)
	{
		printf("Invalid entry minutes!\n");
		return;
	}
	printf("Enter your hourly rate: AZN ");
	scanf("%lf", &records[*count].hourlyRate);
	if (records[*count].hourlyRate < 0)
	{
		printf("Hourly rate cannot be negative!\n");
		return;
	}
	printf("Enter your vehicle type (0 for SUV, 1 for CAR, 2 for MOTORCYCLE, 3 for VAN): ");
	int type;
	scanf("%d", &type);
	if (type < 0 || type > 3) {
		printf("Invalid vehicle type!\n");
		return;
	}
	records[*count].vehicleType = type;
	records[*count].parkingStatus = ACTIVE;
	records[*count].exitTime.hours = 0;  // Initialize payment information for the new vehicle
	records[*count].exitTime.minutes = 0;
	records[*count].dayDifference = 0;
	records[*count].duration = 0.0;
	records[*count].totalfee = 0.0;
	(*count)++;
	printf("Vehicle added successfully!\n");
}
void displayVehicle(const ParkingRecord* records, int count) {
	if (count == 0) {
		printf("No records to display.\n");
		return;
	}
	for (int i = 0; i < count; i++) {
		printf("ID: %d\n", records[i].id);  // Display all stored parking records
		printf("Parking Spot: %d\n", records[i].parkingSpot);
		printf("Plate Number: %s\n", records[i].plateNumber);
		printf("Owner: %s %s\n", records[i].owner.firstName, records[i].owner.lastName);
		printf("Entry Time: %02d:%02d\n", records[i].entryTime.hours, records[i].entryTime.minutes);
		printf("Hourly Rate: AZN %.2lf\n", records[i].hourlyRate);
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


		if (records[i].parkingStatus == COMPLETED) {   // Display payment details only for completed records
			printf("Exit Time: %02d:%02d\n", records[i].exitTime.hours, records[i].exitTime.minutes);
			printf("Day Difference: %d\n", records[i].dayDifference);
			printf("Duration: %.2lf hours\n", records[i].duration);
			printf("Total Fee: AZN %.2lf\n", records[i].totalfee);
		}
	}
}
	
void searchVehicle(const ParkingRecord* records, int count) {   // search based on the selected attribute
	if (count == 0) {
		printf("No records to search.\n");
		return;
	}
	int choice;   
	printf("1. Search by ID\n");
	printf("2. Search by Plate Number\n");
	printf("3. Search by Parking Spot\n");
	printf("4. Search by Owner First Name\n");
	printf("5. Search by Owner Last Name\n");
	printf("6. Search by Vehicle Type\n");
	printf("7. Search by Entry Hour\n");
	printf("8. Search by Entry Minutes\n");
	printf("9. Search by Hourly Rate\n");
	printf("10. Search by Parking Status\n");
	printf("11.Search by Exit Time (Only for completed parking)\n");
	printf("12.Search by Exit Day Difference (Only for completed parking)\n");
	printf("13.Search by Duration (Only for completed parking)\n");
	printf("14.Search by Total Fee (Only for completed parking)\n");
	printf("0. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);
	switch (choice) {
	case 1: {
		int id;
		printf("Enter ID to search: ");
		scanf("%d", &id);
		for (int i = 0; i < count; i++) {
			if (records[i].id == id) {
				displayVehicle(&records[i], 1);
				return;
			}
		}
		printf("No record found with ID %d.\n", id);
		break;
	}
	case 2: {
		char plateNumber[15];
		printf("Enter Plate Number to search: ");
		scanf("%14s", plateNumber);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (strcmp(records[i].plateNumber, plateNumber) == 0) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Plate Number %s.\n", plateNumber);
		}
		break;
	}
	case 3: {
		int parkingSpot;
		printf("Enter Parking Spot to search: ");
		scanf("%d", &parkingSpot);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingSpot == parkingSpot) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Parking Spot %d.\n", parkingSpot);
		}
		break;
	}
	case 4: {
		char firstName[30];
		printf("Enter Owner First Name to search: ");
		scanf("%29s", firstName);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (strcmp(records[i].owner.firstName, firstName) == 0) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Owner First Name %s.\n", firstName);
		}
		break;
	}
	case 5: {
		char lastName[30];
		printf("Enter Owner Last Name to search: ");
		scanf("%29s", lastName);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (strcmp(records[i].owner.lastName, lastName) == 0) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Owner Last Name %s.\n", lastName);
		}
		break;
	}
	case 6: {
		int vehicleType;
		printf("Enter Vehicle Type to search (0 for SUV, 1 for CAR, 2 for MOTORCYCLE, 3 for VAN): ");
		scanf("%d", &vehicleType);
		if (vehicleType < 0 || vehicleType > 3) {
			printf("Invalid vehicle type!\n");
			return;
		}
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].vehicleType == vehicleType) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Vehicle Type %d.\n", vehicleType);
		}
		break;
	}
	case 7: {
		int entryHour;
		printf("Enter Entry Hour to search: ");
		scanf("%d", &entryHour);
		if (entryHour < 0 || entryHour > 23) {
			printf("Invalid entry hour!\n");
			return;
		}
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].entryTime.hours == entryHour) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Entry Hour %d.\n", entryHour);
		}
		break;
	}
	case 8: {
		int entryMinutes;
		printf("Enter Entry Minutes to search: ");
		scanf("%d", &entryMinutes);
		if (entryMinutes < 0 || entryMinutes > 59) {
			printf("Invalid entry minutes!\n");
			return;
		}
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].entryTime.minutes == entryMinutes) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Entry Minutes %d.\n", entryMinutes);
		}
		break;
	}
	case 9: {
		double hourlyRate;
		printf("Enter Hourly Rate to search: AZN ");
		scanf("%lf", &hourlyRate);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].hourlyRate == hourlyRate) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Hourly Rate %.2f.\n", hourlyRate);
		}
		break;
	}
	case 10: {
		int parkingStatus;
		printf("Enter Parking Status to search (0 for ACTIVE, 1 for COMPLETED): ");
		scanf("%d", &parkingStatus);
		if (parkingStatus < 0 || parkingStatus > 1) {
			printf("Invalid parking status!\n");
			return;
		}
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingStatus == parkingStatus) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Parking Status %d.\n", parkingStatus);
		}
		break;
	}
	case 11: {
		int Hour, Minutes;
		printf("Enter Exit Hour to search(HH:MM): ");
		scanf("%d:%d", &Hour, &Minutes);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingStatus == COMPLETED && records[i].exitTime.hours == Hour && records[i].exitTime.minutes == Minutes) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Exit Time %d:%d.\n", Hour, Minutes);
		}
		break;
	}
	case 12: {
		int dayDifference;
		printf("Enter Exit Day Difference to search: ");
		scanf("%d", &dayDifference);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingStatus == COMPLETED && records[i].dayDifference == dayDifference) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Exit Day Difference %d.\n", dayDifference);
		}
		break;
	}
	case 13: {	
		double duration;
		printf("Enter Duration to search: ");
		scanf("%lf", &duration);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingStatus == COMPLETED && records[i].duration == duration) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Duration %.2f.\n", duration);
		}
		break;
	}
	case 14: {
		double totalFee;
		printf("Enter Total Fee to search: AZN ");
		scanf("%lf", &totalFee);
		int found = 0;
		for (int i = 0; i < count; i++) {
			if (records[i].parkingStatus == COMPLETED && records[i].totalfee == totalFee) {
				displayVehicle(&records[i], 1);
				found = 1;
			}
		}
		if (!found) {
			printf("No record found with Total Fee %.2f.\n", totalFee);
		}
		break;
	}
	case 0: {
		return;
	}
	default:
		printf("Invalid choice!\n");
		break;
	}
}
void filterVehicles(const ParkingRecord* records, int count) {
	if (count == 0) {
		printf("No records available!\n");
		return;
	}
	int useType = 0;
	int useStatus = 0;
	int useRate = 0;
	int useID = 0;
	int useSpot = 0;
	int useplate = 0;
	int useFirstName = 0;
	int useLastName = 0;
	int useEntryHour = 0;
	int useExitTime = 0;
	int useDayDifference = 0;
	int useDuration = 0;
	int useTotalFee = 0;
	int useEntryMinutes = 0;
	int entryHour = 0;
	int entryMinutes = 0;
	char firstName[30];
	char lastName[30];
	char plateNumber[15];
	int parkingSpot = 0;
	int ID = 0;
	int type = 0;
	int status = 0;
	double rate = 0;
	int exithour = 0;
	int exitMinutes = 0;
	int dayDifference = 0;
	double duration = 0;
	double totalFee = 0;
	printf("Filter by Vehicle Type? (1 for Yes, 0 for No): ");  // Check each record against the selected criteria
	scanf("%d", &useType);
	if (useType == 1) {
		printf("Enter Vehicle Type to search (0 for SUV, 1 for CAR, 2 for MOTORCYCLE, 3 for VAN): ");
		scanf("%d", &type);
	}
	printf("Filter by Parking Status? (1 for Yes, 0 for No): ");
	scanf("%d", &useStatus);
	if (useStatus == 1) {
		printf("Enter Parking Status to search (0 for ACTIVE, 1 for COMPLETED): ");
		scanf("%d", &status);
	}
	printf("Filter by Hourly Rate? (1 for Yes, 0 for No): ");
	scanf("%d", &useRate);
	if (useRate == 1) {
		printf("Enter Hourly Rate to search: AZN ");
		scanf("%lf", &rate);
	}
	printf("Filter by ID? (1 for Yes, 0 for No): ");
	scanf("%d", &useID);
	if (useID == 1) {
		printf("Enter ID to search: ");
		scanf("%d", &ID);
	}
	printf("Filter by Parking Spot? (1 for Yes, 0 for No): ");
	scanf("%d", &useSpot);
	if (useSpot == 1) {
		printf("Enter Parking Spot to search: ");
		scanf("%d", &parkingSpot);
	}
	printf("Filter by Plate Number? (1 for Yes, 0 for No): ");
	scanf("%d", &useplate);
	if (useplate == 1) {
		printf("Enter Plate Number to search: ");
		scanf("%14s", plateNumber);
	}
	printf("Filter by First Name? (1 for Yes, 0 for No): ");
	scanf("%d", &useFirstName);
	if (useFirstName == 1) {
		printf("Enter First Name to search: ");
		scanf("%29s", firstName);
	}
	printf("Filter by Last Name? (1 for Yes, 0 for No): ");
	scanf("%d", &useLastName);
	if (useLastName == 1) {
		printf("Enter Last Name to search: ");
		scanf("%29s", lastName);
	}
	printf("Filter by Entry Hour? (1 for Yes, 0 for No): ");
	scanf("%d", &useEntryHour);
	if (useEntryHour == 1) {
		printf("Enter Entry Hour to search: ");
		scanf("%d", &entryHour);	}
	printf("Filter by Entry Minutes? (1 for Yes, 0 for No): ");
	scanf("%d", &useEntryMinutes);
	if (useEntryMinutes == 1) {
		printf("Enter Entry Minutes to search: ");
		scanf("%d", &entryMinutes);
	}
	printf("Filter by Exit Time? (1 for Yes, 0 for No): ");
	scanf("%d", &useExitTime);
	if (useExitTime == 1) {
		printf("Enter Exit Hour to search: ");
		scanf("%d", &exithour);
		printf("Enter Exit Minutes to search: ");
		scanf("%d", &exitMinutes);
	}
	printf("Filter by Day Difference? (1 for Yes, 0 for No): ");
	scanf("%d", &useDayDifference);
	if (useDayDifference == 1) {
		printf("Enter Day Difference to search: ");
		scanf("%d", &dayDifference);
	}
	printf("Filter by Duration? (1 for Yes, 0 for No): ");
	scanf("%d", &useDuration);
	if (useDuration == 1) {
		printf("Enter Duration to search: ");
		scanf("%lf", &duration);
	}
	printf("Filter by Total Fee? (1 for Yes, 0 for No): ");
	scanf("%d", &useTotalFee);
	if (useTotalFee == 1) {
		printf("Enter Total Fee to search: AZN ");
		scanf("%lf", &totalFee);
	}
	int found = 0;
	for (int i = 0; i < count; i++) {   // Display records that match all selected filters
		int match = 1;
		if ((useExitTime || useDayDifference || useDuration || useTotalFee)
			&& records[i].parkingStatus != COMPLETED) {
			match = 0;
		}
		if (useType && records[i].vehicleType != type) {
			match = 0;
		}
		if (useStatus && records[i].parkingStatus != status) {
			match = 0;
		}
		if (useRate && records[i].hourlyRate != rate) {
			match = 0;
		}
		if (useID && records[i].id != ID){
			match = 0;
		}
		if (useSpot && records[i].parkingSpot != parkingSpot) {
			match = 0;
		}
		if (useplate && strcmp(records[i].plateNumber, plateNumber) != 0) {
			match = 0;
		}
		if (useFirstName && strcmp(records[i].owner.firstName, firstName) != 0) {
			match = 0;
		}
		if (useLastName && strcmp(records[i].owner.lastName, lastName) != 0) {
			match = 0;
		}
		if (useEntryHour && records[i].entryTime.hours != entryHour) {
			match = 0;
		}
		if (useEntryMinutes && records[i].entryTime.minutes != entryMinutes) {
			match = 0;
		}
		if (useExitTime && records[i].exitTime.hours != exithour) {
			match = 0;
		}
		if (useExitTime && records[i].exitTime.minutes != exitMinutes) {
			match = 0;
		}
		if (useDayDifference && records[i].dayDifference != dayDifference) {
			match = 0;
		}
		if (useDuration && records[i].duration != duration) {
			match = 0;
		}
		if (useTotalFee && records[i].totalfee != totalFee) {
			match = 0;
		}

		if (match) {
			displayVehicle(&records[i], 1);
			found = 1;
		}
		
	}
	if (found == 0) {
		printf("No records found matching the filter\n");
	}
}
void editVehicle(ParkingRecord* records, int count) {
	if (count == 0) {
		printf("No records available to edit!\n");
		return;
	}
	int id;
	printf("Enter the ID of the vehicle to edit: ");
	scanf("%d", &id);
	int index = -1;
	for (int i = 0; i < count; i++) {
		if (records[i].id == id) {
			index = i;
			displayVehicle(&records[i], 1);
			break;
		}
	}
	if (index == -1) {
		printf("No record found with ID %d.\n", id);
		return;
	}
	if (records[index].parkingStatus == COMPLETED) {  // Prevent editing of completed parking records

		printf("Completed records cannot be edited!\n");
		return;
	}
	printf("Editing vehicle with ID %d:\n", id);
	printf("1.Change Plate Number\n");
	printf("2.Change Parking Spot\n");
	printf("3.Change Owner First Name\n");
	printf("4.Change Owner Last Name\n");
	printf("5.Change Vehicle Type\n");
	printf("6.Change Entry Hour\n");
	printf("7.Change Entry Minutes\n");
	printf("8.Change Hourly Rate\n");
	printf("9.Back to Main Menu\n");
	int type;
	scanf("%d", &type);
	if (type < 1 || type > 9) {
		printf("Invalid option!\n");
		return;
	}
	switch (type) {
		case 1:
			printf("Enter new Plate Number: ");
			scanf("%14s", records[index].plateNumber);
			break;
		case 2: {
			int newParkingSpot;
			printf("Enter new Parking Spot: ");
			scanf("%d", &newParkingSpot);
			if (newParkingSpot < 0)
			{
				printf("Parking spot cannot be negative!\n");
				return;
			}
			for (int i = 0; i < count; i++)   // Validate the new parking spot before updating
			{
				if (i != index && records[i].parkingSpot == newParkingSpot && records[i].parkingStatus == ACTIVE)
				{
					printf("Parking spot already exists!\n");
					return;
				}
			}
			records[index].parkingSpot = newParkingSpot;
			break;
		}
		case 3:
			printf("Enter new First Name: ");
			scanf("%29s", records[index].owner.firstName);
			break;
		case 4:
			printf("Enter new Last Name: ");
			scanf("%29s", records[index].owner.lastName);
			break;
		case 5:
			printf("Enter new Vehicle Type (0 for SUV, 1 for CAR, 2 for MOTORCYCLE, 3 for VAN): ");
			int a=-1;
			scanf("%d", &a);
			if (a < 0 || a > 3) {
				printf("Invalid vehicle type!\n");
				return;
			}
			records[index].vehicleType = a;
			break;
		case 6:
			printf("Enter new Entry Hour: ");
			scanf("%d", &records[index].entryTime.hours);
			break;
		case 7:
			printf("Enter new Entry Minutes: ");
			scanf("%d", &records[index].entryTime.minutes);
			break;
		case 8:
			printf("Enter new Hourly Rate: ");
			scanf("%lf", &records[index].hourlyRate);
			break;
		case 9:
			return;
		default:
			printf("Invalid option!\n");
	}
	printf("Vehicle with ID %d updated successfully!\n", id);
}
void deleteVehicle(ParkingRecord* records, int* count) {
	if (*count == 0) {
		printf("No records available to delete!\n");
		return;
	}
	int id;
	printf("Enter the ID of the vehicle to delete: ");
	scanf("%d", &id);
	int index = -1;
	for (int i = 0; i < *count; i++) {   // Shift remaining records to fill the deleted record's position
		if (records[i].id == id) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		printf("No record found with ID %d.\n", id);
		return;
	}
	for (int i = index; i < *count - 1; i++) {
		records[i] = records[i + 1];
	}
	(*count)--;
	printf("Vehicle with ID %d deleted successfully!\n", id);
}
void sortVehicles(ParkingRecord* records, int count) { // Sort records using the Bubble Sort algorithm
	if (count == 0) {
		printf("No records available to sort!\n");
		return;
	}
	if (count < 2)
	{
		printf("No need for sorting\n");
		return;
	}
	int choice;
	printf("Sort by:\n");
	printf("1. ID\n");
	printf("2. Parking Spot\n");
	printf("3. Plate Number\n");
	printf("4. Owner First Name\n");
	printf("5. Owner Last Name\n");
	printf("6. Vehicle Type\n");
	printf("7. Entry Hour\n");
	printf("8. Entry Minutes\n");
	printf("9. Hourly Rate\n");
	printf("10. Parking Status\n");
	printf("11. Exit Time (Only for completed parking)\n");
	printf("12. Day Difference (Only for completed parking)\n");
	printf("13. Duration (Only for completed parking)\n");
	printf("14. Total Fee (Only for completed parking)\n");
	printf("0. Back to Main Menu\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);
	if (choice < 0 || choice > 14) {
		printf("Invalid choice!\n");
		return;
	}
	if (choice == 0)
	{
		return;
	}
	for (int i = 0; i < count - 1; i++) {    // Compare adjacent records based on the selected attribute
		for (int j = 0; j < count - i - 1; j++) {
			int swapneeded = 0;
			switch (choice) {// Move active records after completed records when sorting payment details
				if (choice >= 11 && choice <= 14 &&
					records[j].parkingStatus == ACTIVE &&
					records[j + 1].parkingStatus == COMPLETED) {
					swapneeded = 1;
				}
			case 1:  // Swap the entire parking records
				if (records[j].id > records[j + 1].id) {
					swapneeded = 1;
				}
				break;

			case 2:
				if (records[j].parkingSpot > records[j + 1].parkingSpot) {
					swapneeded = 1;
				}
				break;
			case 3:
				if (strcmp(records[j].plateNumber, records[j + 1].plateNumber) > 0) {
					swapneeded = 1;
				}
				break;
			case 4:
				if (strcmp(records[j].owner.firstName, records[j + 1].owner.firstName) > 0) {
					swapneeded = 1;
				}
				break;
			case 5:
				if (strcmp(records[j].owner.lastName, records[j + 1].owner.lastName) > 0) {
					swapneeded = 1;
				}
				break;
			case 6:
				if (records[j].vehicleType > records[j + 1].vehicleType) {
					swapneeded = 1;
				}
				break;
			case 7:
				if (records[j].entryTime.hours > records[j + 1].entryTime.hours) {
					swapneeded = 1;
				}
				break;
			case 8:
				if (records[j].entryTime.minutes > records[j + 1].entryTime.minutes) {
					swapneeded = 1;
				}
				break;
			case 9:
				if (records[j].hourlyRate > records[j + 1].hourlyRate) {
					swapneeded = 1;
				}
				break;
			case 10:
				if (records[j].parkingStatus > records[j + 1].parkingStatus) {
					swapneeded = 1;
				}
				break;

			case 11:
				if (records[j].parkingStatus == COMPLETED && records[j + 1].parkingStatus == COMPLETED) {
					if (records[j].exitTime.hours > records[j + 1].exitTime.hours ||
						(records[j].exitTime.hours == records[j + 1].exitTime.hours && records[j].exitTime.minutes > records[j + 1].exitTime.minutes)) {
						swapneeded = 1;
					}

				}
				break;

			case 12:
				if (records[j].parkingStatus == COMPLETED && records[j + 1].parkingStatus == COMPLETED) {
					if (records[j].dayDifference > records[j + 1].dayDifference) {
						swapneeded = 1;
					}
				}
				break;
			case 13:
				if (records[j].parkingStatus == COMPLETED && records[j + 1].parkingStatus == COMPLETED) {
					if (records[j].duration > records[j + 1].duration) {
						swapneeded = 1;
					}
				}
				break;
			case 14:
				if (records[j].parkingStatus == COMPLETED && records[j + 1].parkingStatus == COMPLETED) {
					if (records[j].totalfee > records[j + 1].totalfee) {
						swapneeded = 1;
					}
				}
				break;
			}
			if (swapneeded) {
				ParkingRecord temp = records[j];
				records[j] = records[j + 1];
				records[j + 1] = temp;
			}
		}


		printf("Records sorted successfully!\n");
		displayVehicle(records, count);
	}
}
void checkoutAndPayment(ParkingRecord* records, int count) {
	if (count == 0) {
		printf("No records available for checkout!\n");
		return;
	}
	int id;
	printf("Enter the ID of the vehicle to checkout: ");
	if (scanf("%d", &id) != 1) {
		printf("Invalid input!\n");
		return;
	}
	int index = -1;
	for (int i = 0; i < count; i++) {
		if (records[i].id == id) {
			index = i;
			displayVehicle(&records[i], 1);
			break;
		}
	}
	if (index == -1) {
		printf("No record found with ID %d.\n", id);
		return;
	}
	if (records[index].parkingStatus == COMPLETED) { // Prevent repeated payment for completed records
		printf("Vehicle with ID %d has already been checked out!\n", id);
		return;
	}
	int exithour, exitMinutes,dayDifference;
	printf("How many times the vehicle stayed in the parking lot after 00:00 ?\n");  // Calculate parking duration including the day difference
	if (scanf("%d", &dayDifference) != 1) {
		printf("Invalid input!\n");
		return;
	}
	printf("When vehicle leave the parking lot?\n");
	if (scanf("%d:%d", &exithour, &exitMinutes) != 2) {
		printf("Invalid input!\n");
		return;
	}
	if (exithour<0 ||exithour>23)
	{
		printf("Invalid hour\n");
		return;
	}
	if (exitMinutes < 0 || exitMinutes > 59) {
		printf("Invalid minutes\n");
		return;
	}
	if (dayDifference < 0)
	{
		printf("Invalid day difference\n");
		return;
	}
	double duration = (exithour - records[index].entryTime.hours + (exitMinutes - records[index].entryTime.minutes) / 60.0) + dayDifference * 24; 
	if (duration < 0) {
		printf("Invalid exit time! It cannot be earlier than entry time.\n");
		return;
	}
	double totalAmount = records[index].hourlyRate * duration;  // Calculate total payment based on duration and hourly rate
	printf("Vehicle with ID %d stayed for %.2lf hours.\n", id, duration);
	printf("Total amount to pay: AZN %.2lf\n", totalAmount);
	int confirm;
	printf("Confirm payment? (1 for Yes, 0 for No): ");
	if (scanf("%d", &confirm) != 1) {
		printf("Invalid input!\n");
		return;
	}
	if (confirm!=1 && confirm!=0)
	{
		printf("Invalid confirm number");
		return;
	}
	if (confirm == 1) {
		records[index].exitTime.hours = exithour;
		records[index].exitTime.minutes = exitMinutes;
		records[index].dayDifference = dayDifference;
		records[index].duration = duration;
		records[index].totalfee = totalAmount;
		printf("Payment successful!\n");
		records[index].parkingStatus = COMPLETED;
		printf("Vehicle with ID %d checked out successfully!\n", id);
		return;
	}
	else {
		printf("Payment cancelled.\n");
		return;
	}
}