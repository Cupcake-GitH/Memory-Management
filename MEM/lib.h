#ifndef LIB_H
#define LIB_H

#include <time.h>

typedef struct {
	int sensor_id;
	long timestamp;
	float value;
} DataSample;

typedef struct {
	DataSample *samples;
	int count;
	int capacity;
} DataStorage;

DataStorage* initialize_storage(int initial_capacity);
int add_sample(DataStorage* storage, int id, float val);
void print_storage(const DataStorage* storage);
void destroy_storage(DataStorage* storage);

#endif // LIB_H
