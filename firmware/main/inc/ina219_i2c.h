#ifndef _ADC_I2C_
#define _ADC_I2C_

#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"

/* I2C CONSTANTS FOR INA219 */
#define INA_219_I2C_SDA 25
#define INA_219_I2C_SCL 26
#define INA_219_I2C_FREQ 100000
#define INA_219_PORT I2C_NUM_0
#define INA_219_CLK_SRC I2C_CLK_SRC_DEFAULT
#define INA_219_I2C_ADDRESS 0x40



/* REGISTERS AND CONSTANTS FOR USING INA219 */
#define CONFIGURATION_REG 0x00
#define SHUNT_VOLTAGE_REG 0x01
#define BUS_VOLTAGE_REG 0x02
#define POWER_REG 0x03
#define CURRENT_REG 0x04
#define CALIBRATION_REG 0x05
/* CALIBRATION (datasheet section 8.5.1)
   Current_LSB = Imax / 32768          -> 3.2 A / 32768 ≈ 0.1 mA per bit
   CAL         = 0.04096 / (Current_LSB[A] * R_shunt[ohm])
               = 0.04096 / (0.0001 * 0.1) = 4096
   Power_LSB   = 20 * Current_LSB      -> 2 mW per bit
   TODO: check the shunt resistor on your board (marked "R100" = 0.1 ohm) and recompute if different */
#define INA_219_SHUNT_MOHM      100    // shunt resistor, milliohms
#define INA_219_CURRENT_LSB_uA  100    // 0.1 mA per bit
#define INA_219_POWER_LSB_uW    (20 * INA_219_CURRENT_LSB_uA)   // 2 mW per bit
#define CALIBRATION_VAL         4096
// NOTE: all of the above registers are 16 bit
// NOTE: for bus voltage, only the upper 13 bits have information so we have to shift right 3



/* initializes I2C master bus and initialize INA219 as a I2C device */
esp_err_t initialize_ina_219_i2c();
/* check connection of INA219 to ESP */
esp_err_t ina219_check_connection();

//TODO: need a function that calibrates the INA219 to read current and power
esp_err_t ina219_calibrate();

/* write to a register on the INA219 */
esp_err_t ina219_write_reg(uint8_t reg, uint16_t data);
/* read data from the INA219 */
esp_err_t ina219_read_reg(uint8_t reg, uint16_t *data);




#endif