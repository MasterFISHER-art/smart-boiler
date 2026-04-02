#include "pump2_mix.h"

#include "driver/ledc.h"

#define PUMP2_LEDC_MODE         LEDC_LOW_SPEED_MODE
#define PUMP2_LEDC_TIMER        LEDC_TIMER_1
#define PUMP2_LEDC_CHANNEL      LEDC_CHANNEL_1
#define PUMP2_PWM_GPIO          (6)
#define PUMP2_PWM_FREQ_HZ       (1000)
#define PUMP2_PWM_RESOLUTION    LEDC_TIMER_10_BIT
#define PUMP2_DUTY_MAX          ((1U << 10) - 1U)

static uint8_t s_target_percent = 0U;

static uint32_t percent_to_duty(uint8_t percent)
{
    if (percent > 100U) {
        percent = 100U;
    }
    return (uint32_t)((percent * PUMP2_DUTY_MAX) / 100U);
}

void pump2_mix_init(void)
{
    const ledc_timer_config_t timer_cfg = {
        .speed_mode = PUMP2_LEDC_MODE,
        .duty_resolution = PUMP2_PWM_RESOLUTION,
        .timer_num = PUMP2_LEDC_TIMER,
        .freq_hz = PUMP2_PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&timer_cfg);

    const ledc_channel_config_t channel_cfg = {
        .gpio_num = PUMP2_PWM_GPIO,
        .speed_mode = PUMP2_LEDC_MODE,
        .channel = PUMP2_LEDC_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = PUMP2_LEDC_TIMER,
        .duty = 0,
        .hpoint = 0,
    };
    ledc_channel_config(&channel_cfg);

    pump2_mix_set_target(0U);
}

void pump2_mix_set_target(uint8_t percent)
{
    s_target_percent = (percent > 100U) ? 100U : percent;
    uint32_t duty = percent_to_duty(s_target_percent);
    ledc_set_duty(PUMP2_LEDC_MODE, PUMP2_LEDC_CHANNEL, duty);
    ledc_update_duty(PUMP2_LEDC_MODE, PUMP2_LEDC_CHANNEL);
}

uint8_t pump2_mix_get_target(void)
{
    return s_target_percent;
}
