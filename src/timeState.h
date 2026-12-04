#include <time.h>

struct lastTimeActivities {
    time_t MeasurementsLogFileWriteTimestamp; 
    time_t HourLogFileWriteTimestamp; 
    time_t DayLogFileWriteTimestamp; 
}; 

enum logPruneCutoff {
    MEASUREMENTS_LOG_CUTOFF = 24 * 3600, 
    HOUR_LOG_CUTOFF = 30 * 24 * 3600, 
    DAY_LOG_CUTOFF = 365 * 24 * 3600 
};

#define MEASUREMENTS_FILE_WRITE_DELAY 30 