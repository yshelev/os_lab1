#include <time.h>

struct lastTimeActivities {
    time_t MeasurementsLogFileWriteTimestamp; 
    time_t HourLogFileWriteTimestamp; 
    time_t DayLogFileWriteTimestamp; 
}; 

enum logPruneCutoff {
    MEASUREMENTS_LOG_CUTOFF = 24 * 60 * 60, 
    HOUR_LOG_CUTOFF = 30 * 24 * 60 * 60, 
    DAY_LOG_CUTOFF = 365 * 24 * 60 * 60 
};