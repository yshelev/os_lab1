#include "file.h"

FILE* file_open(const char* path, const char* mode) {
    return fopen(path, mode);
}

FileReturnCode file_write(FILE* f, const void* data, int len) {
    if (!f) return FILE_ERR_WRITE;
    size_t n = fwrite(data, 1, (size_t)len, f);
    return n == (size_t)len ? FILE_OK : FILE_ERR_WRITE;
}

FileReturnCode file_write_str(FILE* f, const char* s) {
    if (!f) return FILE_ERR_WRITE;
    return fputs(s, f) >= 0 ? FILE_OK : FILE_ERR_WRITE;
}

char* file_read_line(FILE* f, char* buf, int size) {
    if (!f) return NULL;
    return fgets(buf, size, f);
}

FileReturnCode file_close(FILE* f) {
    if (!f) return FILE_ERR_CLOSE;
    return fclose(f) == 0 ? FILE_OK : FILE_ERR_CLOSE;
}

FileReturnCode file_remove(const char* path) {
    return remove(path) == 0 ? FILE_OK : FILE_ERR_WRITE;
}

FileReturnCode file_rename(const char* from, const char* to) {
    return rename(from, to) == 0 ? FILE_OK : FILE_ERR_WRITE;
}