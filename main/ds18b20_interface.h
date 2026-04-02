#ifndef DS18B20_INTERFACE_H
#define DS18B20_INTERFACE_H

#include <stdbool.h>

void ds18b20_interface_init(void);
bool ds18b20_interface_read_celsius(int sensor_index, float *out_temp_c);

#endif // DS18B20_INTERFACE_H
