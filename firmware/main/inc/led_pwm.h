#ifndef _LED_PWM_
#define _LED_PWM_

#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "driver/ledc.h"
#include "driver/gpio.h"


/* LEDC CHANNEL CONSTANTS */
#define LEDC_SPEED_MODE LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL LEDC_CHANNEL_0
#define LEDC_TIMER LEDC_TIMER_0

#define LEDC_GPIO_OUTPUT 0
#define CHANNEL_FREQ 1024
#define DUTY_RES 10


esp_err_t initialize_ledc_pwm();
esp_err_t update_ledc_pwm_duty_cycle(uint16_t duty_cycle_val);

#endif
