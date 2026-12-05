#ifndef STATE_H
#define STATE_H

#ifndef _WIN32
    #include <termios.h>
    #define BAUD_RATE B9600
    #define SERIAL_NAME "/dev/pts/4"
#else
    #define BAUD_RATE 9600
    #define SERIAL_NAME "\\\\.\\COM3"
#endif

#define RECORD_SIZE 32

#define READ_SIZE 512
#define BUFFER_SIZE READ_SIZE * 2

#define COUNT_TO_TRIGGER_HOUR_FILE_WRITE_FILE 10
#define COUNT_TO_TRIGGER_DAY_FILE_WRITE_FILE 10 * COUNT_TO_TRIGGER_HOUR_FILE_WRITE_FILE
 

#define MEASUREMENTS_FILE "data/measurements.log"
#define HOUR_FILE "data/average_hour.log"
#define DAY_FILE "data/average_day.log"

typedef struct {
    float sum; 
    int count; 
} AVERAGE; 

#endif