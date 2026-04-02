#ifndef PID_INTERFACE_H
#define PID_INTERFACE_H

#include <stdbool.h>

typedef struct {
    float kp;
    float ki;
    float kd;
    float out_min;
    float out_max;
} pid_config_t;

void pid_interface_init(const pid_config_t *cfg);
float pid_interface_compute(float setpoint, float measured, float dt_s);
void pid_interface_reset(void);
bool pid_interface_is_ready(void);

#endif // PID_INTERFACE_H
