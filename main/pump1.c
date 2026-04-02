#include "pump1.h"

#include "driver/gpio.h"

#define PUMP1_GPIO    (5)

static bool s_pump1_on = false;

void pump1_init(void)
{
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << PUMP1_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&cfg);
    pump1_set(false);
}

void pump1_set(bool on)
{
    s_pump1_on = on;
    gpio_set_level(PUMP1_GPIO, on ? 1 : 0);
}

bool pump1_get(void)
{
    return s_pump1_on;
}
