#include "led_pwm.h"

/* setup led pwm
    example: https://randomnerdtutorials.com/esp-idf-esp32-gpio-pwm-ledc/
*/
//TODO: function main calls to initialize ledc pwm 
// initialize ledc pwm
esp_err_t initialize_ledc_pwm() {
    // TODO: we can define constants but thats for later

    // configure LED timer
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_SPEED_MODE, // don't need high speed; output goes to a LPF
        .duty_resolution = DUTY_RES, // 10-bit resolution
        .timer_num = LEDC_TIMER, // idk use the default timer
        .freq_hz = CHANNEL_FREQ // 1024 Hz frequency for pwn signal
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // configure LED channel
    ledc_channel_config_t ledc_channel = {
        .gpio_num = LEDC_GPIO_OUTPUT, // arbitrary for now; will be the output gpio pin
        .speed_mode = LEDC_SPEED_MODE,
        .channel = LEDC_CHANNEL, // just pick channel 0 for now
        .timer_sel = LEDC_TIMER,
        .duty = 0 // set initial duty cycle to 0; this will be updated later by MPPT
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    return ESP_OK;
}


/* Update duty cycle of ledc channel with input duty_cycle_val */
esp_err_t update_ledc_pwm_duty_cycle(uint16_t duty_cycle_val) {
    // ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty);
    // ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_SPEED_MODE, LEDC_CHANNEL, duty_cycle_val));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_SPEED_MODE, LEDC_CHANNEL));

    return ESP_OK;
}

