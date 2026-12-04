#include "state.h"
#include <stdio.h>

typedef struct {
    int last_write_index;
    int total_writes; 
    FILE* fd; 
    AVERAGE* avg; 
} logFileRingData; 

int write_row_to_log(logFileRingData* rdata, float value); 
void init_rdata(logFileRingData* rdata, const char* filename, int total_writes);