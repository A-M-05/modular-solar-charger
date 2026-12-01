#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "mppt.h"

#define LOOP_PERIOD_MS 100   // how often to read the sensor / run one MPPT step

static const char *TAG = "main";

void app_main(void)
{
    /*
    // ---- Full MPPT (turn this on once the sensor test below works) ----
    uint16_t duty_cycle = DUTY_CYCLE_MIN;
    power_t cur = {0, 0, 0};
    power_t prev = {0, 0, 0};
    power_t old = {0, 0, 0};

    ESP_ERROR_CHECK(initialize_MPPT());   // I2C + PWM

    while (true)
    {
        ESP_ERROR_CHECK(mppt_main(&duty_cycle, &cur, &prev, &old));
        ESP_LOGI(TAG, "duty %u | %u mV %u mA %u mW", duty_cycle, cur.voltage, cur.current, cur.power);
        vTaskDelay(pdMS_TO_TICKS(LOOP_PERIOD_MS));   // lets other tasks run; without it the watchdog resets the chip
    }
    */

    // ---- Sensor test: read the INA219 and print it ----
    uint16_t voltage = 0;   // mV
    uint16_t current = 0;   // mA
    uint16_t power = 0;     // mW

    ESP_ERROR_CHECK(initialize_ina_219_i2c());

    while (true)
    {
        ESP_ERROR_CHECK(read_power_adc(&voltage, &current, &power));   // & = pass the address so the function can fill them in
        ESP_LOGI(TAG, "panel %u mV, %u mA, %u mW", voltage, current, power);
        vTaskDelay(pdMS_TO_TICKS(LOOP_PERIOD_MS));
    }
}
