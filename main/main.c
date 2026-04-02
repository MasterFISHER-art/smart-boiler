#include "boiler_logic.h"
#include "fan_control.h"
#include "monitor.h"
#include "pump1.h"
#include "pump2_mix.h"
#include "sensors.h"
#include "system_state.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static system_state_t g_system_state;

static void sensor_task(void *arg)
{
    system_state_t *state = (system_state_t *)arg;

    for (;;) {
        if ((state != NULL) && (state->mutex != NULL) && (xSemaphoreTake(state->mutex, portMAX_DELAY) == pdTRUE)) {
            sensors_update(state);
            xSemaphoreGive(state->mutex);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void boiler_task(void *arg)
{
    system_state_t *state = (system_state_t *)arg;

    for (;;) {
        if ((state != NULL) && (state->mutex != NULL) && (xSemaphoreTake(state->mutex, portMAX_DELAY) == pdTRUE)) {
            boiler_logic_update(state);
            xSemaphoreGive(state->mutex);
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

static void fan_task(void *arg)
{
    system_state_t *state = (system_state_t *)arg;

    for (;;) {
        if ((state != NULL) && (state->mutex != NULL) && (xSemaphoreTake(state->mutex, portMAX_DELAY) == pdTRUE)) {
            fan_set_power(state->control.fan_target_percent);
            pump1_set(state->control.pump1_target_on);
            pump2_mix_set_power(state->control.pump2_target_percent);
            xSemaphoreGive(state->mutex);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

static void monitor_task(void *arg)
{
    system_state_t *state = (system_state_t *)arg;

    for (;;) {
        if ((state != NULL) && (state->mutex != NULL) && (xSemaphoreTake(state->mutex, portMAX_DELAY) == pdTRUE)) {
            monitor_update(state);
            xSemaphoreGive(state->mutex);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    system_state_init(&g_system_state);

    sensors_init();
    boiler_logic_init();
    fan_init();
    pump1_init();
    pump2_mix_init();
    monitor_init();

    xTaskCreate(sensor_task, "sensor_task", 3072, &g_system_state, 5, NULL);
    xTaskCreate(boiler_task, "boiler_task", 3072, &g_system_state, 6, NULL);
    xTaskCreate(fan_task, "fan_task", 3072, &g_system_state, 5, NULL);
    xTaskCreate(monitor_task, "monitor_task", 3072, &g_system_state, 4, NULL);
}
