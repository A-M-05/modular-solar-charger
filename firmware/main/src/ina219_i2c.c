#include "ina219_i2c.h"

/* Defined here, not in the header: a "static" variable in a header makes a separate
   copy in every .c file that includes it (and unused copies are build errors in ESP-IDF). */
static const char *TAG = "INA219";
static i2c_master_bus_handle_t bus_handle;
static i2c_master_dev_handle_t ina219_handle;


// resources for I2C
// https://esp32tutorials.com/esp32-i2c-communication-tutorial-esp-idf/
// I2C pins: INA_219_I2C_SDA / INA_219_I2C_SCL in ina219_i2c.h
esp_err_t initialize_ina_219_i2c() {
    esp_err_t ret;

    // configure I2C master bus
    i2c_master_bus_config_t bus_config = {
        .clk_source = INA_219_CLK_SRC,
        .i2c_port = INA_219_PORT,
        .scl_io_num = INA_219_I2C_SCL,
        .sda_io_num = INA_219_I2C_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    // configure INA219 as an I2C device
    i2c_device_config_t ina219_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7, // INA219 uses a 7-bit address
        .device_address = INA_219_I2C_ADDRESS,
        .scl_speed_hz = INA_219_I2C_FREQ
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &ina219_config, &ina219_handle));
    // ESP_LOGI(TAG, "INA219 I2C initialized successfully")

    // check connection of ina219;
    ret = ina219_check_connection();
    if (ret != ESP_OK) return ret;

    // calibrate the INA219
    ina219_calibrate();

    return ESP_OK;
}


esp_err_t ina219_check_connection() {
    esp_err_t ret = i2c_master_probe(bus_handle, INA_219_I2C_ADDRESS, 1000);
    if (ret == ESP_OK) ESP_LOGI(TAG, "INA219 Detected");
    else ESP_LOGE(TAG, "INA219 not detected: %s", esp_err_to_name(ret));
    return ret;
}


esp_err_t ina219_calibrate() {
    /* FORMULAS FOR CALIBRATION 
    Current LSB (smallest possible val for current) = Imax / 32768
    NOTE: Current is in AMPS

    CAL (calibration value) = 0.04096 / [(Current LSB) * (Rshunt)]
    NOTE: Resistance is in OHMS

    Power LSB = 20 * Current LSB */
    ESP_ERROR_CHECK(ina219_write_reg(CALIBRATION_REG, CALIBRATION_VAL));
    return ESP_OK;
}



esp_err_t ina219_write_reg(uint8_t reg, uint16_t data) {
    // 3 element array of uint8_t
    uint8_t write_buffer[3];

    // write_buffer[0] will specify the register we are writing to
    write_buffer[0] = reg;
    // INA219 wants the high byte first
    write_buffer[1] = (data >> 8) & 0xFF;
    write_buffer[2] = data & 0xFF;

    ESP_ERROR_CHECK(i2c_master_transmit(ina219_handle, write_buffer, sizeof(write_buffer), 1000));
    return ESP_OK;
}


esp_err_t ina219_read_reg(uint8_t reg, uint16_t *data) {
    uint8_t read_buffer[2];
    // will read from the ina219 and place information into reg
    ESP_ERROR_CHECK(i2c_master_transmit_receive(ina219_handle, &reg, 1, read_buffer, 2, 1000));

    *data = ((uint16_t)read_buffer[0] << 8) | read_buffer[1];

    return ESP_OK;
}