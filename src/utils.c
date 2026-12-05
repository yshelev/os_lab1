#include "utils.h"
#include <string.h>
#include <stdio.h>

time_t now_time() {
    return time(NULL);
}

time_t year_start(time_t t) {
    struct tm tm = *localtime(&t);
    tm.tm_mon  = 0;
    tm.tm_mday = 1;
    tm.tm_hour = 0;
    tm.tm_min  = 0;
    tm.tm_sec  = 0;
    tm.tm_isdst = -1;
    return mktime(&tm);
}

time_t month_ago(time_t t) {
    struct tm tm = *localtime(&t);
    tm.tm_mon -= 1;
    tm.tm_isdst = -1;
    return mktime(&tm);
}

time_t day_ago(time_t t) {
    struct tm tm = *localtime(&t);
    tm.tm_mday -= 1;
    tm.tm_isdst = -1;
    return mktime(&tm);
}

void pad_record(char rec[RECORD_SIZE], const char* s) {
    memset(rec, ' ', RECORD_SIZE);                  
    size_t n = strlen(s);
    memcpy(rec, s, n);
    rec[RECORD_SIZE - 1] = '\n'; 
}

void generate_string(char rec[RECORD_SIZE], const struct tm* tm, float value) {
    char buf[RECORD_SIZE];
    size_t offset = strftime(buf, RECORD_SIZE, "%Y-%m-%d %H:%M:%S", tm);
    snprintf(buf + offset, RECORD_SIZE - offset, " %.1f", value);

    pad_record(rec, (const char*)buf); 
}