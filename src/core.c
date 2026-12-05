#include <signal.h>

#include "core.h"
#include "state.h" 
#include "log.h"
#include "serial.h"
#include "utils.h"

void run(volatile sig_atomic_t* g_running) {
    logFileRingData m_file_data;
    logFileRingData h_file_data;
    logFileRingData d_file_data;

    init_rdata(&m_file_data, MEASUREMENTS_FILE, 10); 
    init_rdata(&h_file_data, HOUR_FILE, 10); 
    init_rdata(&d_file_data, DAY_FILE, 10);
    
    SerialPort* serial_port = NULL; 
    SerialReturnCode rc_open = serial_open(SERIAL_NAME, &serial_port); 
    
    if (rc_open != SERIAL_OK) {
        printf("Код возврата: %d\n", rc_open);
    }

    while (*g_running) {
        float value = 0.0f; 
        SerialReturnCode rc = serial_read_float(serial_port, &value); 
        if (rc != SERIAL_OK) {
            // printf("Код возврата: %d\n", rc);
            continue;
        }

        printf("%f\n", value); 

        write_row_to_log(&m_file_data, value);

        h_file_data.avg.count += 1; 
        h_file_data.avg.sum += value;

        if (h_file_data.avg.count >= COUNT_TO_TRIGGER_HOUR_FILE_WRITE_FILE) {
            write_row_to_log(&h_file_data, h_file_data.avg.sum / h_file_data.avg.count);
            h_file_data.avg.sum = 0; 
            h_file_data.avg.count = 0; 
        }
        
        d_file_data.avg.count += 1; 
        d_file_data.avg.sum += value; 

        if (d_file_data.avg.count >= COUNT_TO_TRIGGER_DAY_FILE_WRITE_FILE) {
            write_row_to_log(&d_file_data, d_file_data.avg.sum / d_file_data.avg.count);
            d_file_data.avg.sum = 0; 
            d_file_data.avg.count = 0; 
        }
    }

    fclose(m_file_data.fd);
    fclose(h_file_data.fd);
    fclose(d_file_data.fd);

    serial_close(serial_port); 
}