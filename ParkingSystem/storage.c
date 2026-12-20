#include <stdio.h>
#include "parking.h"
void saveRecordsToFile(const ParkingRecord* records, int count) {
	FILE* file = fopen("parking_data.txt", "w");
	if (file == NULL) {
		printf("Cannot open file!\n");
		return;
	}
	for (int i = 0; i < count; i++) {
		fprintf(file, "%d %d %d %29s %29s %d %d %lf %d %14s\n",
			records[i].id,
			records[i].parkingSpot,
			records[i].vehicleType,
				records[i].owner.firstName,
				records[i].owner.lastName,
				records[i].entryTime.hours,
				records[i].entryTime.minutes,
				records[i].hourlyRate,
				records[i].parkingStatus,
				records[i].plateNumber);
		}
	fclose(file);
	
	}
void loadRecordsFromFile(ParkingRecord* records, int* count, int capacity) {
	FILE* file = fopen("parking_data.txt", "r");
	if (file == NULL) {
		printf("Cannot open file!\n");
		return;
	}
	while (*count < capacity ) {
		ParkingRecord record;
		int type;
		int status;
		int result = fscanf(file, "%d %d %d %29s %29s %d %d %lf %d %14s",
			&record.id,
			&record.parkingSpot,
			&type,
			record.owner.firstName,
			record.owner.lastName,
			&record.entryTime.hours,
			&record.entryTime.minutes,
			&record.hourlyRate,
			&status,
			record.plateNumber);
		if (result < 10) {
			break;
		}
		if (type < 0 || type > 3 || status < 0 || status > 1) {
			printf("Invalid data in file!\n");
			break;
		}
		record.vehicleType = type;
		record.parkingStatus = status;
		records[*count] = record;
		(*count)++;	
	}
	fclose(file);
}