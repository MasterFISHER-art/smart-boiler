#include "boiler_logic.h"

#include "esp_log.h"

#define ALARM_TEMP_C                (90.0f)
#define IGNITION_ENTRY_HYST_C       (5.0f)
#define HEATING_RETURN_THRESHOLD_C  (45.0f)
#define SUPPORT_REHEAT_HYST_C       (3.0f)
#define PUMP_SWITCH_TEMP_C          (55.0f)

static const char *TAG = "boiler_logic";
static boiler_state_t s_state = BOILER_STATE_OFF;

static float compute_pza_target(float outdoor_temp_c)
{
    // Weather compensation: target = 50 - 0.8 * outdoor.
    float target = 50.0f - (0.8f * outdoor_temp_c);

    // Clamp to realistic boiler range.
    if (target < 35.0f) {
        target = 35.0f;
    } else if (target > 75.0f) {
        target = 75.0f;
    }

    return target;
}

void boiler_logic_init(void)
{
    s_state = BOILER_STATE_OFF;
}

void boiler_logic_step(const sensor_snapshot_t *sensors, boiler_outputs_t *outputs)
{
    if ((sensors == NULL) || (outputs == NULL)) {
        return;
    }

    outputs->target_temp_c = compute_pza_target(sensors->outdoor_temp_c);
    outputs->alarm_active = (sensors->boiler_temp_c > ALARM_TEMP_C);

    if (outputs->alarm_active) {
        s_state = BOILER_STATE_ALARM;
    }

    switch (s_state) {
        case BOILER_STATE_OFF:
            if (sensors->boiler_temp_c < (outputs->target_temp_c - IGNITION_ENTRY_HYST_C)) {
                s_state = BOILER_STATE_IGNITION;
                ESP_LOGI(TAG, "Transition OFF -> IGNITION");
            }
            break;

        case BOILER_STATE_IGNITION:
            if (sensors->boiler_temp_c > HEATING_RETURN_THRESHOLD_C) {
                s_state = BOILER_STATE_HEATING;
                ESP_LOGI(TAG, "Transition IGNITION -> HEATING");
            }
            break;

        case BOILER_STATE_HEATING:
            if (sensors->boiler_temp_c >= outputs->target_temp_c) {
                s_state = BOILER_STATE_SUPPORT;
                ESP_LOGI(TAG, "Transition HEATING -> SUPPORT");
            }
            break;

        case BOILER_STATE_SUPPORT:
            if (sensors->boiler_temp_c < (outputs->target_temp_c - SUPPORT_REHEAT_HYST_C)) {
                s_state = BOILER_STATE_HEATING;
                ESP_LOGI(TAG, "Transition SUPPORT -> HEATING");
            }
            break;

        case BOILER_STATE_ALARM:
            // Stay latched in alarm for this mock project.
            break;

        default:
            s_state = BOILER_STATE_OFF;
            break;
    }

    outputs->state = s_state;

    switch (s_state) {
        case BOILER_STATE_OFF:
            outputs->fan_target_percent = 0U;
            break;
        case BOILER_STATE_IGNITION:
            outputs->fan_target_percent = 30U;
            break;
        case BOILER_STATE_HEATING:
            outputs->fan_target_percent = 80U;
            break;
        case BOILER_STATE_SUPPORT:
            outputs->fan_target_percent = 20U;
            break;
        case BOILER_STATE_ALARM:
        default:
            outputs->fan_target_percent = 0U;
            break;
    }

    // Pump #1: simple threshold.
    outputs->pump1_on = (sensors->boiler_temp_c >= PUMP_SWITCH_TEMP_C);

    // Pump #2: return protection.
    outputs->pump2_target_percent = (sensors->return_temp_c < PUMP_SWITCH_TEMP_C) ? 80U : 30U;
}

const char *boiler_logic_state_str(boiler_state_t state)
{
    switch (state) {
        case BOILER_STATE_OFF:      return "OFF";
        case BOILER_STATE_IGNITION: return "IGNITION";
        case BOILER_STATE_HEATING:  return "HEATING";
        case BOILER_STATE_SUPPORT:  return "SUPPORT";
        case BOILER_STATE_ALARM:    return "ALARM";
        default:                    return "UNKNOWN";
    }
}
