#include <time.h>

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

