#ifndef FILE_H
#define FILE_H

#include <stdio.h>

typedef enum {
    FILE_OK        =  0,
    FILE_ERR_OPEN  = -1,
    FILE_ERR_READ  = -2,
    FILE_ERR_WRITE = -3,
    FILE_ERR_CLOSE = -4
} FileReturnCode;

FILE* file_open(const char* path, const char* mode);
FileReturnCode file_write(FILE* f, const char* s);
FileReturnCode file_close(FILE* f);

FileReturnCode file_remove(const char* path);
FileReturnCode file_rename(const char* from, const char* to);

#endif