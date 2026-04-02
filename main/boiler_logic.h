#ifndef BOILER_LOGIC_H
#define BOILER_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    BOILER_STATE_OFF = 0,
    BOILER_STATE_IGNITION,
    BOILER_STATE_HEATING,
    BOILER_STATE_SUPPORT,
    BOILER_STATE_ALARM
} boiler_state_t;

typedef struct {
    float boiler_temp_c;
    float return_temp_c;
    float outdoor_temp_c;
} sensor_snapshot_t;

typedef struct {
    boiler_state_t state;
    float target_temp_c;
    uint8_t fan_target_percent;
    bool pump1_on;
    uint8_t pump2_target_percent;
    bool alarm_active;
} boiler_outputs_t;

void boiler_logic_init(void);
void boiler_logic_step(const sensor_snapshot_t *sensors, boiler_outputs_t *outputs);
const char *boiler_logic_state_str(boiler_state_t state);

#endif // BOILER_LOGIC_H
