#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

typedef enum {
    BOILER_STATE_OFF = 0,
    BOILER_STATE_IGNITION,
    BOILER_STATE_HEATING,
    BOILER_STATE_SUPPORT,
    BOILER_STATE_ALARM,
} boiler_state_t;

typedef struct {
    float boiler_temp_c;
    float return_temp_c;
    float outdoor_temp_c;
} sensor_data_t;

typedef struct {
    float target_temp_c;
    float fan_target_percent;
    bool pump1_target_on;
    float pump2_target_percent;
} control_targets_t;

typedef struct {
    bool overheat;
    bool sensor_fault;
} safety_flags_t;

typedef struct {
    boiler_state_t fsm_state;
    sensor_data_t sensors;
    control_targets_t control;
    safety_flags_t safety;
    SemaphoreHandle_t mutex;
} system_state_t;

void system_state_init(system_state_t *state);

#endif // SYSTEM_STATE_H
