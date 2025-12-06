#include <stdio.h>
#include "lib.h"

int main(){
	printf("=== MEMORY MANAGEMENT ===\n\n");
	
	printf("-> Initialling Storage (Capacity = 2)...\n");
	DataStorage *my_system = initialize_storage(2);
	
	if (my_system == NULL){
		fprintf(stderr, "[ERROR] Can't initial!!!\n'");
		return 1;
	}
	
	add_sample(my_system, 101, 25.7f);
	add_sample(my_system, 102, 28.5f);
	print_storage(my_system);
	
	printf("-> Adding Storage Sample 3 (Realloc active)...\n");
	if (add_sample(my_system, 103, 37.8f) == 0){
		printf(" Added successful\n");
	} else{
		printf(" Added fail\n");
	}
	
	add_sample(my_system, 104, 20.5f);
	add_sample(my_system, 105, 47.5f);
	
	print_storage(my_system);
	
	destroy_storage(my_system);
	
	//destroy_storage(NULL);
	 
	return 0;
}
