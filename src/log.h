#include "state.h"

typedef struct logFileRingData{
    int last_write_index;
    int total_writes; 
}; 

long log_write(FILE* f, int index, const char* data[RECORD_SIZE]);