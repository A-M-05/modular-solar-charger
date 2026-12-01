
#include "mppt.h"

/*
 * Reads ADC registers and stores voltage, current, and power.
 * Each argument is a pointer to a uint16_t.
 */
esp_err_t read_power_adc(uint16_t *voltage,
                         uint16_t *current,
                         uint16_t *power)
{
    if (voltage == NULL || current == NULL || power == NULL)
        return ESP_ERR_INVALID_ARG;

    ESP_ERROR_CHECK(ina219_read_reg(SHUNT_VOLTAGE_REG, voltage));
    ESP_ERROR_CHECK(ina219_read_reg(CURRENT_REG, current));
    ESP_ERROR_CHECK(ina219_read_reg(POWER_REG, power));

    return ESP_OK;
}


/*
 * Test inputs for panel simulation.
 * Modifies the structure passed into the function.
 */
void read_test_inputs(power_t *output_holder)
{
    if (output_holder == NULL)
        return;

    // TODO: Assign simulated voltage, current, and power.
}


/*
 * Initializes I2C and LEDC PWM.
 */
esp_err_t initialize_MPPT(void)
{
    ESP_ERROR_CHECK(initialize_ledc_pwm());
    ESP_ERROR_CHECK(initialize_ina_219_i2c());

    return ESP_OK;
}


/*
 * Adjusts duty cycle.
 * Returns a uint16_t, NOT a uint16_t pointer.
 */
uint16_t _adjust_duty_cycle(bool to_add,
                            uint16_t duty_cycle)
{
    uint16_t temp_duty_cycle;

    if (to_add)
    {
        temp_duty_cycle = duty_cycle + PO_ADJ_VAL;
    }
    else
    {
        temp_duty_cycle = duty_cycle - PO_ADJ_VAL;
    }

    if (temp_duty_cycle > DUTY_CYCLE_MAX)
        return DUTY_CYCLE_MAX;

    if (temp_duty_cycle < DUTY_CYCLE_MIN)
        return DUTY_CYCLE_MIN;

    return temp_duty_cycle;
}


/*
 * Perturb and Observe algorithm.
 */
uint16_t perturb_and_observe(uint16_t duty_cycle,
                             const power_t *cur,
                             const power_t *prev,
                             const power_t *old)
{
    if (cur == NULL || prev == NULL || old == NULL)
        return duty_cycle;

    // Under voltage
    if (cur->voltage <= BATTERY_VOLTAGE)
        return 0;

    // Calculate power and voltage differences
    double power_past_difference =
        (double)prev->power - (double)old->power;

    double power_current_difference =
        (double)cur->power - (double)prev->power;

    double voltage_current_difference =
        (double)cur->voltage - (double)prev->voltage;

    double threshold = cur->power * 0.05;

    // Large power decrease: stall algorithm
    if (power_current_difference < -threshold &&
        power_past_difference < -threshold)
    {
        return duty_cycle;
    }

    // Large power increase: stall algorithm
    if (power_current_difference > threshold &&
        power_past_difference > threshold)
    {
        return duty_cycle;
    }

    bool to_add;

    if (power_current_difference > 0)
    {
        to_add = (voltage_current_difference >= 0);
    }
    else
    {
        to_add = (voltage_current_difference < 0);
    }

    return _adjust_duty_cycle(to_add, duty_cycle);
}


/*
 * Reads ADC values and updates the three power structures.
 */
esp_err_t read_and_update_power(power_t *cur,
                                power_t *prev,
                                power_t *old)
{
    if (cur == NULL || prev == NULL || old == NULL)
        return ESP_ERR_INVALID_ARG;

    uint16_t voltage = 0;
    uint16_t current = 0;
    uint16_t power = 0;

    ESP_ERROR_CHECK(read_power_adc(&voltage, &current, &power));

    // Older = Previous
    *old = *prev;

    // Previous = Current
    *prev = *cur;

    // Current = Newly measured values
    cur->voltage = voltage;
    cur->current = current;
    cur->power = power;

    return ESP_OK;
}


/*
 * Updates the duty cycle based on P&O.
 */
esp_err_t update_duty_cycle(uint16_t *duty_cycle,
                            const power_t *cur,
                            const power_t *prev,
                            const power_t *old)
{
    if (duty_cycle == NULL ||
        cur == NULL || prev == NULL || old == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    uint16_t updated_duty_cycle =
        perturb_and_observe(*duty_cycle, cur, prev, old);

    ESP_ERROR_CHECK(
        update_ledc_pwm_duty_cycle(updated_duty_cycle)
    );

    *duty_cycle = updated_duty_cycle;

    return ESP_OK;
}


/*
 * Main MPPT function.
 * Runs one iteration of the algorithm.
 */
esp_err_t mppt_main(uint16_t *duty_cycle,
                    power_t *cur,
                    power_t *prev,
                    power_t *old)
{
    if (duty_cycle == NULL ||
        cur == NULL || prev == NULL || old == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    ESP_ERROR_CHECK(read_and_update_power(cur, prev, old));

    ESP_ERROR_CHECK(
        update_duty_cycle(duty_cycle, cur, prev, old)
    );

    return ESP_OK;
}
