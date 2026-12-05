typedef struct SerialPort SerialPort;
typedef enum SerialReturnCode {
    SERIAL_OK = 0, 
    SERIAL_ERR_OPEN = -1, 
    SERIAL_ERR_SETUP = -2, 
    SERIAL_ERR_READ = -3, 
    SERIAL_ERR_NO_DATA = -4, 
    SERIAL_READ_BUFFER_OVERFLOW = -5
} SerialReturnCode;

SerialReturnCode serial_open(const char* path, SerialPort** out);
SerialReturnCode serial_read_float(SerialPort* serial_port, float* value);
void serial_close(SerialPort* serial_port);