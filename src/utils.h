#ifndef UTILS_H
#define UTILS_H
#include <time.h>
#include "state.h"

time_t now_time();
time_t day_ago(time_t t); 
time_t month_ago(time_t t); 
time_t year_start(time_t t); 
void pad_record(char rec[RECORD_SIZE], const char* s); 
void generate_string(char rec[RECORD_SIZE], const struct tm* tm, float value); 

#endif
