#include <stdio.h>

#include "boiler_logic.h"
#include "fan_control.h"
#include "mqtt_interface.h"
#include "pump1.h"
#include "pump2_mix.h"
#include "sensors.h"
#include "web_server_interface.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TASK_STACK_SMALL           (3072)
#define TASK_STACK_MEDIUM          (4096)
#define TASK_PRIO_LOW              (4)
#define TASK_PRIO_MEDIUM           (5)
#define TASK_PRIO_HIGH             (6)

#define SENSOR_TASK_PERIOD_MS      (500)
#define LOGIC_TASK_PERIOD_MS       (200)
#define FAN_TASK_PERIOD_MS         (50)
#define MONITOR_TASK_PERIOD_MS     (1000)

static const char *TAG = "main";

static sensor_snapshot_t g_sensors;
static boiler_outputs_t g_outputs;

static void sensors_task(void *arg)
{
    (void)arg;
    for (;;) {
        sensors_mock_update();
        sensors_get_snapshot(&g_sensors);
        vTaskDelay(pdMS_TO_TICKS(SENSOR_TASK_PERIOD_MS));
    }
}

static void boiler_logic_task(void *arg)
{
    (void)arg;
    for (;;) {
        boiler_logic_step(&g_sensors, &g_outputs);

        fan_control_set_target(g_outputs.fan_target_percent);
        pump1_set(g_outputs.pump1_on);
        pump2_mix_set_target(g_outputs.pump2_target_percent);

        vTaskDelay(pdMS_TO_TICKS(LOGIC_TASK_PERIOD_MS));
    }
}

static void fan_task(void *arg)
{
    (void)arg;
    for (;;) {
        fan_control_ramp_step();
        vTaskDelay(pdMS_TO_TICKS(FAN_TASK_PERIOD_MS));
    }
}

static void monitor_task(void *arg)
{
    (void)arg;
    for (;;) {
        ESP_LOGI(TAG,
                 "state=%s target=%.1fC boiler=%.1fC return=%.1fC outdoor=%.1fC fan=%u/%u pump1=%d pump2=%u",
                 boiler_logic_state_str(g_outputs.state),
                 (double)g_outputs.target_temp_c,
                 (double)g_sensors.boiler_temp_c,
                 (double)g_sensors.return_temp_c,
                 (double)g_sensors.outdoor_temp_c,
                 fan_control_get_current(),
                 fan_control_get_target(),
                 g_outputs.pump1_on,
                 g_outputs.pump2_target_percent);

        vTaskDelay(pdMS_TO_TICKS(MONITOR_TASK_PERIOD_MS));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "BoilerMaster S3 INDUSTRIAL startup");

    // Low-level module init.
    sensors_init();
    boiler_logic_init();
    fan_control_init();
    pump1_init();
    pump2_mix_init();

    // Future communication interfaces (stub for now).
    web_server_interface_init();
    mqtt_interface_init();

    // Preload first snapshot before tasks begin.
    sensors_get_snapshot(&g_sensors);
    boiler_logic_step(&g_sensors, &g_outputs);

    xTaskCreatePinnedToCore(sensors_task, "sensors_task", TASK_STACK_SMALL, NULL, TASK_PRIO_MEDIUM, NULL, 0);
    xTaskCreatePinnedToCore(boiler_logic_task, "boiler_logic_task", TASK_STACK_MEDIUM, NULL, TASK_PRIO_HIGH, NULL, 1);
    xTaskCreatePinnedToCore(fan_task, "fan_task", TASK_STACK_SMALL, NULL, TASK_PRIO_MEDIUM, NULL, 1);
    xTaskCreatePinnedToCore(monitor_task, "monitor_task", TASK_STACK_MEDIUM, NULL, TASK_PRIO_LOW, NULL, 0);
}
