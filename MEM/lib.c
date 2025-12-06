#include <stdio.h>
#include <stdlib.h>
#include "lib.h"

DataStorage* initialize_storage(int initial_capacity) {
	if (initial_capacity <= 0){
		return NULL;
	}
	
	DataStorage *storage = (DataStorage*)malloc(sizeof(DataStorage));
	if (storage == NULL){
		return NULL;
	}
	
	storage->samples = (DataSample*)malloc(initial_capacity * sizeof(DataSample));
	
	if (storage->samples == NULL){
		free(storage);
		return NULL;
	}
	
	storage->count = 0;
	storage->capacity = initial_capacity;
	
	return storage;
}

int add_sample(DataStorage* storage, int id, float val){
	if (storage == NULL){
		return -1;
	}
	
	if (storage->count >= storage->capacity){
		int new_capacity = storage->capacity * 2;
		
		DataSample *temp_ptr = (DataSample*)realloc(storage->samples, new_capacity * sizeof(DataSample));
		
		if (temp_ptr == NULL){
			printf("[ERROR] Realloc failed!!!\n");
			return -1;
		}
		
		storage->samples = temp_ptr;
		storage->capacity = new_capacity;
		printf("[INFOR] Extended memory: %d slots\n", new_capacity);
	}
	
	storage->samples[storage->count].sensor_id = id;
	storage->samples[storage->count].timestamp = time(NULL);
	storage->samples[storage->count].value = val;
	
	storage->count++;
	return 0;
}

void print_storage(const DataStorage* storage) {
	int i;
	if (storage == NULL){
		return;
	}
	
	printf("\n--- Sensor Data (%d/%d) ---\n", storage->count, storage->capacity);
	for (i = 0; i < storage->count; i++){
		printf(" [%d] Sensor: %d | Time: %ld | Value: %.2f\n", 
		i, 
		storage->samples[i].sensor_id, 
		storage->samples[i].timestamp,
		storage->samples[i].value);
	}
	
	printf("------------------------------\n");
}

void destroy_storage(DataStorage* storage){
	if (storage == NULL){
		return;
	}
	
	if (storage->samples != NULL){
		free(storage->samples);
	}
	
	free(storage);
	printf("[INFOR] System safety cleared!!!\n");
}



