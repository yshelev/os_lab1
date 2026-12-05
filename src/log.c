#include <stdio.h>
#include <time.h>
#include "log.h"
#include "utils.h" 

int log_write(FILE* f, int index, const char data[RECORD_SIZE]) {
    if (!f) return -1;

    if (fseek(f, index * RECORD_SIZE, SEEK_SET) != 0) return -1;

    size_t n = fwrite(data, 1, (size_t)RECORD_SIZE, f);
    if (n != (size_t)RECORD_SIZE) return -1;
    fflush(f);
    return (int)n;
}


int write_row_to_log(logFileRingData* rdata, float value) {
    time_t t = now_time(); 
    const struct tm* tm = localtime(&t); 
    char mbuf[RECORD_SIZE]; 

    generate_string(mbuf, tm, value);
    int written = log_write(rdata->fd, rdata->last_write_index, mbuf);

    if (written > 0) {
        rdata->last_write_index = (rdata->last_write_index + 1) % rdata->total_writes; 
    }

    return written; 
} 

void init_rdata(logFileRingData* rdata, const char* filename, int total_writes) {
    FILE* fd = fopen(filename, "w+"); 
    rdata->fd = fd;
    rdata->total_writes = total_writes; 
    rdata->last_write_index = 0; 

    AVERAGE avg = {0};
    rdata->avg = avg; 
}

