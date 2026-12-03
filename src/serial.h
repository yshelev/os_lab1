typedef struct SerialPort SerialPort;
typedef enum {
    OK = 0, 
    SERIAL_OPEN_ERROR = -1
} SerialReturnCode;

SerialReturnCode serial_open(const char* path, SerialPort** out);
int serial_read_float(SerialPort* serial_port, float* value);
void serial_close(SerialPort* serial_port);