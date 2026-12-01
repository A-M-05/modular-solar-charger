#ifndef _MPPT_H_
#define _MPPT_H_

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#include "led_pwm.h"
#include "ina219_i2c.h"


/* TODO: can change all functions calling ESP32 functions to 
return the error instead of calling ESP_ERROR_CHECK(); */ 

/* P&O Adjustment Value */
#define PO_ADJ_VAL 1
/* 10 Bit (0-1023) Resolution for Duty Cycle -- 5% min, 90% max */
#define DUTY_CYCLE_MAX 921 // or 920 for round down
#define DUTY_CYCLE_MIN 51 // or 50 for round down
/* Panel must be above this to charge the battery (14.4-14.6 V charging, rounded down).
   In mV, because read_power_adc() returns mV. */
#define BATTERY_VOLTAGE_MV 14000
// TODO: change this constant depending on results of testing solar panel for its output voltages


// TODO: make sure changing size of power to 16 bits is OK
typedef struct {
    uint16_t voltage;
    uint16_t current;
    uint16_t power;
} power_t;



/* Reads the INA219: voltage in mV, current in mA, power in mW */
esp_err_t read_power_adc(uint16_t *voltage,
                         uint16_t *current,
                         uint16_t *power);
/* Test inputs for Panel Simulation */
void read_test_inputs(power_t *output_holder);


/* Runs Preturb and Observe and return DAC value 
    INPUT: Current Power Value, Previous Power Value
    OUTPUT: Integer Value Corresponding to Duty Cycle */
uint16_t perturb_and_observe(uint16_t duty_cycle,
                             const power_t *cur,
                             const power_t *prev,
                             const power_t *old);


/* All of the initializer functions necessary for MPPT to work */
// this should include setting up I2C for the ADC and initializing LEDC PWM
esp_err_t initialize_MPPT(void);


uint16_t _adjust_duty_cycle(bool to_add,
                            uint16_t duty_cycle);

/* Main MPPT Block */
/* NOTE: THIS IS NOT A LOOP AS IT ALREADY RUNS INSIDE A LOOP */
esp_err_t mppt_main(uint16_t *duty_cycle, 
                    power_t* cur, 
                    power_t* prev, 
                    power_t* old);

esp_err_t read_and_update_power(power_t* cur, 
                                power_t* prev, 
                                power_t* old);

esp_err_t update_duty_cycle(uint16_t *duty_cycle, 
                            const power_t* cur, 
                            const power_t* prev, 
                            const power_t* old);


void sim_compare_duty_cycles();


#endif