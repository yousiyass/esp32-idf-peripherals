#include "bmp280.h"
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

esp_err_t bmp280_read_id(spi_device_handle_t handle, uint8_t *chip_id) {
    if (handle == NULL || chip_id == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t tx_data[2] = {BMP280_REG_ID | BMP280_SPI_READ_MASK, 0x00};
    uint8_t rx_data[2] = { 0 };

    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = sizeof(tx_data) * 8;
    t.tx_buffer = tx_data;
    t.rx_buffer = rx_data;

    esp_err_t ret = spi_device_transmit(handle, &t);
    if (ret != ESP_OK) {
        return ret;
    }

    *chip_id = rx_data[1];
    return ESP_OK;
}

esp_err_t bmp280_soft_reset(spi_device_handle_t handle) {
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t tx_data[2] = { BMP280_REG_RESET & BMP280_SPI_WRITE_MASK, BMP280_SOFR_RESET_CMD};

    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.tx_buffer = tx_data;

    esp_err_t ret = spi_device_transmit(handle, &t);
    if (ret != ESP_OK) {
        return ret;
    }

    vTaskDelay(pdMS_TO_TICKS(10));
    return ESP_OK;
}

static esp_err_t bmp280_write_reg(spi_device_handle_t handle, uint8_t reg, uint8_t value) {
    uint8_t tx_data[2] = { reg & BMP280_SPI_WRITE_MASK, value};
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = sizeof(tx_data) * 8;
    t.tx_buffer = tx_data;

    return spi_device_transmit(handle, &t);
}

esp_err_t bmp280_init(spi_device_handle_t handle) {
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t chip_id = 0;
    esp_err_t ret = bmp280_read_id(handle, &chip_id);
    if (ret != ESP_OK) {
        return ret;
    }
    if (chip_id != BMP280_CHIP_ID_VAL) {
        return ESP_ERR_NOT_FOUND;
    }

    ret = bmp280_soft_reset(handle);
    if (ret != ESP_OK) {
        return ret;
    }

    uint8_t config_val = (0x04 << 5) | (0x02 << 2);
    ret = bmp280_write_reg(handle, BMP280_REG_CONFIG, config_val);
    if (ret != ESP_OK) {
        return ret;
    }

    uint8_t ctrl_meas_val = (0x01 << 5) | (0x01 << 2) | 0x03;
    ret = bmp280_write_reg(handle, BMP280_REG_CTRL_MEAS, ctrl_meas_val);
    if (ret != ESP_OK) {
        return ret;
    }

    return ESP_OK;
}

esp_err_t bmp280_read_raw(spi_device_handle_t handle, bmp280_raw_data_t *data) {
    if (handle == NULL || data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t tx_data[7] = { BMP280_REG_PRESS_MSB | BMP280_SPI_READ_MASK, 0};
    uint8_t rx_data[7] = { 0 };

    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = sizeof(tx_data) * 8;
    t.tx_buffer = tx_data;
    t.rx_buffer = rx_data;

    esp_err_t ret = spi_device_transmit(handle, &t); 
    if(ret != ESP_OK) {
        return ret;
    }

    data->raw_press = ((int32_t)rx_data[1] << 12 | (int32_t)rx_data[2] << 4 | (int32_t)rx_data[3] >> 4);

    data->raw_temp = ((int32_t)rx_data[4] << 12 | (int32_t)rx_data[5] << 4 | (int32_t)rx_data[6] >> 4);

    return ESP_OK;
}















