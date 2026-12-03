#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "esp_log.h"

#include "bmp280.h"

#define TAG "BMP280_APP"

#define PIN_NUM_MISO 19
#define PIN_NUM_MOSI 23
#define PIN_NUM_SCLK 18
#define PIN_NUM_CS 5

void app_main(void) {
    spi_bus_config_t buscfg = {
        .miso_io_num = PIN_NUM_MISO,
        .mosi_io_num = PIN_NUM_MOSI,
        .sclk_io_num = PIN_NUM_SCLK,
        .quadhd_io_num = -1,
        .quadwp_io_num = -1,
        .max_transfer_sz = 32,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1 * 1000 * 1000, 
        .mode = 0,
        .spics_io_num = PIN_NUM_CS,
        .queue_size = 1,
    };

    spi_device_handle_t bmp280_handle = NULL;
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &devcfg, &bmp280_handle));

    esp_err_t ret = bmp280_init(bmp280_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "BMP280 BASLATILAMADI HATA: %s", esp_err_to_name(ret));
        return;
    }
    ESP_LOGI(TAG, "BMP280 BASARIYLA BASLATILDI id dogrulandi...");

    bmp280_raw_data_t raw_data = { 0 };
    while (1) {
        ret = bmp280_read_raw(bmp280_handle, &raw_data);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "Ham Sicaklik: %" PRId32 " | Ham Basinc: %" PRId32,
                     raw_data.raw_temp, raw_data.raw_press);
        }
        else {
            ESP_LOGE(TAG, "Okuma hatasi: %s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}