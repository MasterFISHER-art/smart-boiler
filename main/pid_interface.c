#include "pid_interface.h"

#include <stddef.h>

static bool s_ready = false;
static pid_config_t s_cfg;
static float s_integral = 0.0f;
static float s_prev_error = 0.0f;

void pid_interface_init(const pid_config_t *cfg)
{
    if (cfg == NULL) {
        s_ready = false;
        return;
    }

    s_cfg = *cfg;
    s_integral = 0.0f;
    s_prev_error = 0.0f;
    s_ready = true;
}

float pid_interface_compute(float setpoint, float measured, float dt_s)
{
    if ((!s_ready) || (dt_s <= 0.0f)) {
        return 0.0f;
    }

    float error = setpoint - measured;
    s_integral += error * dt_s;
    float derivative = (error - s_prev_error) / dt_s;
    s_prev_error = error;

    float out = (s_cfg.kp * error) + (s_cfg.ki * s_integral) + (s_cfg.kd * derivative);
    if (out > s_cfg.out_max) {
        out = s_cfg.out_max;
    } else if (out < s_cfg.out_min) {
        out = s_cfg.out_min;
    }

    return out;
}

void pid_interface_reset(void)
{
    s_integral = 0.0f;
    s_prev_error = 0.0f;
}

bool pid_interface_is_ready(void)
{
    return s_ready;
}
