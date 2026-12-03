 #ifndef BMP280_H
 #define BMP280_H

#include <stdint.h>
#include "esp_err.h"
#include "driver/spi_master.h"

#define BMP280_SPI_READ_MASK 0x80 
#define BMP280_SPI_WRITE_MASK 0x7F

#define BMP280_CHIP_ID_VAL 0x58  
#define BMP280_SOFR_RESET_CMD 0xB6 

#define BMP280_REG_ID 0xD0 
#define BMP280_REG_RESET 0xE0  

#define BMP280_REG_STATUS 0xF3

#define BMP280_REG_CONFIG 0xF5 
#define BMP280_REG_CTRL_MEAS 0xF4 
#define BMP280_REG_PRESS_MSB 0xF7 

typedef struct {
    int32_t raw_temp;
    int32_t raw_press;
}bmp280_raw_data_t;

esp_err_t bmp280_read_id(spi_device_handle_t handle, uint8_t *chip_id);

esp_err_t bmp280_soft_reset(spi_device_handle_t handle);

esp_err_t bmp280_init(spi_device_handle_t handle);

esp_err_t bmp280_read_raw(spi_device_handle_t handle, bmp280_raw_data_t *data);

#endif