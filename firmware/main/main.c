
#include "mppt.h"

void app_main(void)
{
    /*
    // Create variables for duty cycle and power measurements
    uint16_t duty_cycle = 0;
    // Create structs for current, previous, and older measurements
    power_t cur = {0, 0, 0};
    power_t prev = {0, 0, 0};
    power_t old = {0, 0, 0};

    // Initialize LCD, I2C, and PWM
    ESP_ERROR_CHECK(initialize_MPPT());

    while (1)
    {
        // Run one iteration of the MPPT algorithm
        ESP_ERROR_CHECK(
            mppt_main(&duty_cycle, &cur, &prev, &old)
        );

        // Delay before the next MPPT iteration
    }
    */
   uint16_t voltage;
   uint16_t current;
   uint16_t power;

   initialize_ina_219_i2c();
   while (true) read_power_adc(voltage, current, power);
}

