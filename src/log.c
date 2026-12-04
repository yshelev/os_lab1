#include <stdio.h>
#include "log.h"

void log_prune(const char *path, time_t cutoff)
{
    char tmp[512], line[256];
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *in = fopen(path, "r");
    FILE *out = fopen(tmp, "w");
    if (!in || !out) {
        if (in) fclose(in); 
        if (out) fclose(out); 
        return; 
    }

    int keep = 0;       

    while (fgets(line, sizeof line, in)) {
        if (!keep) {
            struct tm t = {0};
            if (sscanf(line, "%d-%d-%d %d:%d:%d", &t.tm_mday, &t.tm_mon, &t.tm_year,
                       &t.tm_hour, &t.tm_min, &t.tm_sec) == 6) {
                t.tm_mon--;
                t.tm_year -= 1900;
                t.tm_isdst = -1;
                keep = mktime(&t) >= cutoff;
            }
        }
        if (keep) fputs(line, out);
    }

    fclose(in);
    fclose(out);
    remove(path);                     
    rename(tmp, path);
}