#ifndef _WIN32
    #include <termios.h>
    #define BAUD_RATE B9600
    #define SERIAL_NAME "\\dev\\ttyUSB0"
#else
    #define BAUD_RATE 9600
    #define SERIAL_NAME "\\\\.\\COM3"
#endif

#define READ_SIZE 512
#define BUFFER_SIZE READ_SIZE * 2

#define 