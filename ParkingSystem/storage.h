#ifndef STORAGE_H
#define STORAGE_H
#include "parking.h"
void saveRecordsToFile(const ParkingRecord* records, int count);
void loadRecordsFromFile(ParkingRecord* records, int* count, int capacity);
#endif 


