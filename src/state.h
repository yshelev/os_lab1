#ifndef _WIN32
    #include <termios.h>
    #define BAUD_RATE B9600
    #define SERIAL_NAME "\\dev\\ttyUSB0"
#else
    #define BAUD_RATE 9600
    #define SERIAL_NAME "\\\\.\\COM3"
#endif

#define RECORD_SIZE 32

#define READ_SIZE 512
#define BUFFER_SIZE READ_SIZE * 2

#define MEASUREMENTS_FILE "data/measurements.log"
#define HOUR_FILE "data/average_hour.log"
#define DAY_FILE "data/average_day.log"