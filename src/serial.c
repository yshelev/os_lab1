#include "serial.h"
#include "state.h"
#include <stdlib.h> 
#include <string.h> 
#include <stdio.h>

#ifdef _WIN32 
    #include <windows.h>
#else
    #include <termios.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <errno.h>
#endif

#ifdef _WIN32
SerialReturnCode __serial_setup_win(HANDLE h);
#else 
SerialReturnCode __serial_setup_posix(int fd);
#endif


struct SerialPort {
    #ifdef _WIN32
        HANDLE h;
    #else 
        int fd; 
    #endif
    char buffer[BUFFER_SIZE]; 
    int buflen; 
};

int serial_read(SerialPort* serial, void* buffer) {
    #ifdef _WIN32
        DWORD got = 0;
        if (!ReadFile(serial->h, buffer, (DWORD)READ_SIZE, &got, NULL)) return SERIAL_ERR_READ;
    #else
        ssize_t got = read(serial->fd, buffer, READ_SIZE);
        if (got < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
                return 0;         
            return SERIAL_ERR_READ;     
    }
    #endif

    return (int)got;
}

SerialReturnCode serial_read_float(SerialPort* serial, float* value) {
    if (!serial) {
        return SERIAL_ERR_READ; 
    }

    int size = 256; 
    char line[size]; 

    while (1) {
        for (int i = 0; i < serial->buflen; ++i) {
            if (serial->buffer[i] == '\n') {
                int n = i; 
                if (n >= size) {
                    return SERIAL_READ_BUFFER_OVERFLOW; 
                } 
                memcpy(line, serial->buffer, n); 
                line[n] = '\0'; 
                
                int rest = serial->buflen - (i + 1);
                memmove(serial->buffer, serial->buffer + i + 1, rest);
                serial->buflen = rest;

                char* end = NULL;
                float v = strtof(line, &end);
                if (end == line) return SERIAL_ERR_READ;
                *value = v;
                return SERIAL_OK;
            }
        }
        if (serial->buflen >= (int)sizeof serial->buffer) {
            serial->buflen = 0;
            return SERIAL_READ_BUFFER_OVERFLOW;
        }
        int n = serial_read(serial, serial->buffer + serial->buflen);
        if (n < 0) return n;
        if (n == 0) return SERIAL_ERR_NO_DATA;
        serial->buflen += n;
    }
}

SerialReturnCode serial_open(const char* path, SerialPort** out) {
    #ifdef _WIN32
        HANDLE h = __serial_init_win(path); 
        if (h == INVALID_HANDLE_VALUE) return SERIAL_ERR_OPEN; 
    #else
        int fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
        if (fd < 0) {
            return SERIAL_ERR_OPEN;
        }

        int fl = fcntl(fd, F_GETFL, 0);
        fcntl(fd, F_SETFL, fl & ~O_NONBLOCK);
        
    #endif

    #ifdef _WIN32
        SerialReturnCode rc = __serial_setup_win(h);
        if (rc != SERIAL_OK) return rc; 
    #else
        SerialReturnCode rc = __serial_setup_posix(fd);
        if (rc != SERIAL_OK) return rc; 
    #endif

    struct SerialPort* s = malloc(sizeof *s);
    
    #ifdef _WIN32
        s->h = h;
    #else
        s->fd = fd; 
    #endif
    s->buflen = 0;
    *out = s; 

    return SERIAL_OK; 
}

void serial_close(SerialPort* out) {
    if (!out) return; 
    #ifdef _WIN32 
        CloseHandle(out->h); 
    #else 
        close(out->fd); 
    #endif
    free(out); 
}

#ifdef _WIN32
HANDLE __serial_init_win(const char* path) {
    HANDLE h = CreateFileA(
        path, 
        GENERIC_READ | GENERIC_WRITE, 
        0, 
        NULL, 
        OPEN_EXISTING, 
        FILE_ATTRIBUTE_NORMAL, 
        NULL
    );

    return h;
}
#endif

#ifdef _WIN32
SerialReturnCode __serial_setup_win(HANDLE h) {
    DCB dcb = {0};
    dcb.DCBlength = sizeof dcb;

    if (!GetCommState(h, &dcb)) {
        return SERIAL_ERR_SETUP; 
    }

    dcb.BaudRate = BAUD_RATE;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity = NOPARITY;
    dcb.fBinary = TRUE;
    dcb.fParity = FALSE;
    dcb.fOutxCtsFlow = FALSE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE;
    dcb.fOutX = FALSE;
    dcb.fInX = FALSE;

    if (!SetCommState(h, &dcb)) { 
        return SERIAL_ERR_SETUP; 
    }
    
    COMMTIMEOUTS to = {0};
    to.ReadIntervalTimeout = 50;
    to.ReadTotalTimeoutConstant = 1000;
    to.WriteTotalTimeoutConstant = 1000;
    SetCommTimeouts(h, &to);
    
    return SERIAL_OK;
}
#else
SerialReturnCode __serial_setup_posix(int fd) {
    struct termios tio;
    if (tcgetattr(fd, &tio) != 0) { 
        printf("tcgetattr");
        close(fd);
        return SERIAL_ERR_OPEN;
    }
    cfmakeraw(&tio);
    cfsetispeed(&tio, BAUD_RATE);
    cfsetospeed(&tio, BAUD_RATE);
    tio.c_cflag |= (CLOCAL | CREAD);
    tio.c_cflag &= ~CSIZE;
    tio.c_cflag |= CS8;
    tio.c_cflag &= ~PARENB;
    tio.c_cflag &= ~CSTOPB;
    tio.c_cflag &= ~CRTSCTS;
    tio.c_cc[VMIN] = 0;
    tio.c_cc[VTIME] = 10;
    if (tcsetattr(fd, TCSANOW, &tio) != 0) { 
        printf("tcsetattr");
        close(fd); 
        return SERIAL_ERR_OPEN; 
    }
    tcflush(fd, TCIOFLUSH);

    return SERIAL_OK; 
}
#endif