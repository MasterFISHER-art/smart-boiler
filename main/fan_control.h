#ifndef FAN_CONTROL_H
#define FAN_CONTROL_H

#include <stdint.h>
#include <stdbool.h>

void fan_control_init(void);
void fan_control_set_target(uint8_t percent);
uint8_t fan_control_get_current(void);
uint8_t fan_control_get_target(void);
void fan_control_ramp_step(void);

#endif // FAN_CONTROL_H
