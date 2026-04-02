#include "fan_control.h"

#include "esp_log.h"

static const char *TAG = "fan_control";

void fan_init(void)
{
    ESP_LOGI(TAG, "fan_init");
}

void fan_set_power(float percent)
{
    (void)percent;
}
