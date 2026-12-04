#include "utils.h"
#include "state.h"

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
    memset(rec, 0, RECORD_SIZE);                  
    size_t n = strlen(s);
    if (n > RECORD_SIZE) n = RECORD_SIZE;           
    memcpy(rec, s, n);
}