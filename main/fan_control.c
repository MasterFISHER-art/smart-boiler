#include "fan_control.h"

#include "driver/ledc.h"
#include "esp_log.h"

#define FAN_LEDC_MODE             LEDC_LOW_SPEED_MODE
#define FAN_LEDC_TIMER            LEDC_TIMER_0
#define FAN_LEDC_CHANNEL          LEDC_CHANNEL_0
#define FAN_PWM_GPIO              (4)
#define FAN_PWM_FREQ_HZ           (25000)
#define FAN_PWM_RESOLUTION        LEDC_TIMER_10_BIT
#define FAN_DUTY_MAX              ((1U << 10) - 1U)
#define FAN_RAMP_STEP_PERCENT     (1U)

static const char *TAG = "fan_control";
static uint8_t s_target_percent = 0U;
static uint8_t s_current_percent = 0U;

static uint32_t percent_to_inverted_duty(uint8_t percent)
{
    if (percent > 100U) {
        percent = 100U;
    }

    uint32_t linear = (uint32_t)((percent * FAN_DUTY_MAX) / 100U);
    return FAN_DUTY_MAX - linear; // Inverted PWM for APE-type blowers.
}

static void apply_pwm(uint8_t percent)
{
    uint32_t duty = percent_to_inverted_duty(percent);
    ledc_set_duty(FAN_LEDC_MODE, FAN_LEDC_CHANNEL, duty);
    ledc_update_duty(FAN_LEDC_MODE, FAN_LEDC_CHANNEL);
}

void fan_control_init(void)
{
    const ledc_timer_config_t timer_cfg = {
        .speed_mode = FAN_LEDC_MODE,
        .duty_resolution = FAN_PWM_RESOLUTION,
        .timer_num = FAN_LEDC_TIMER,
        .freq_hz = FAN_PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&timer_cfg);

    const ledc_channel_config_t channel_cfg = {
        .gpio_num = FAN_PWM_GPIO,
        .speed_mode = FAN_LEDC_MODE,
        .channel = FAN_LEDC_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = FAN_LEDC_TIMER,
        .duty = FAN_DUTY_MAX,
        .hpoint = 0,
    };
    ledc_channel_config(&channel_cfg);

    s_current_percent = 0U;
    s_target_percent = 0U;
    apply_pwm(0U);
    ESP_LOGI(TAG, "Fan control initialized");
}

void fan_control_set_target(uint8_t percent)
{
    if (percent > 100U) {
        percent = 100U;
    }
    s_target_percent = percent;
}

uint8_t fan_control_get_current(void)
{
    return s_current_percent;
}

uint8_t fan_control_get_target(void)
{
    return s_target_percent;
}

void fan_control_ramp_step(void)
{
    if (s_current_percent < s_target_percent) {
        uint8_t next = s_current_percent + FAN_RAMP_STEP_PERCENT;
        s_current_percent = (next > s_target_percent) ? s_target_percent : next;
    } else if (s_current_percent > s_target_percent) {
        uint8_t next = s_current_percent - FAN_RAMP_STEP_PERCENT;
        s_current_percent = (next < s_target_percent) ? s_target_percent : next;
    }

    apply_pwm(s_current_percent);
}
