#include <stdio.h>
#include "log.h"

long log_write(FILE* f, int index, const char* data[RECORD_SIZE]) {
    if (!f) return -1;

    if (fseek(f, index * RECORD_SIZE, SEEK_SET) != 0) return -1;

    size_t n = fwrite(data, 1, (size_t)RECORD_SIZE, f);
    if (n != (size_t)RECORD_SIZE) return -1;

    return (long)n;
}