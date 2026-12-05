import serial
import time
import random

PORT = '/dev/pts/3'       
BAUD = 9600  
INTERVAL = 1.0      


try:
    ser = serial.Serial(PORT, BAUD, timeout=1)
    print(f"открыт {PORT}")

    while True:
        temp = round(random.uniform(20.0, 25.0), 1)
        
        line = f"{temp}\n"
        
        ser.write(line.encode('utf-8'))
        print(f"Temp: {line.strip()}")
        
        time.sleep(INTERVAL)

except serial.SerialException as e:
    print(f"Ошибка порта: {e}")
except Exception as e:
    print("ошибка {e}")
finally:
    if 'ser' in locals() and ser.is_open:
        ser.close()
        print("Порт закрыт.")
