/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#include <string.h>

/* FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "esp_log.h"
#include "driver/spi_master.h"

#include "hspi.h"

#define HSPI_HOST SPI2_HOST // HSPI = SPI2

static const char *TAG = "HSPI";
static const uint32_t MAX_TRANSFER_BYTES = 115200;
static volatile SemaphoreHandle_t hspiSemaphore;

static spi_device_handle_t hspi = NULL;

esp_err_t hspi_init(gpio_num_t miso, gpio_num_t mosi, gpio_num_t clk) {
  esp_err_t ret = ESP_OK;
  static uint8_t isInit = 0;
  if (!isInit) {
    ESP_LOGI(TAG, "init");
    spi_bus_config_t bus_cfg = {0};
    spi_device_interface_config_t spi_dev_cfg = {0};
    bus_cfg.miso_io_num = miso;
    bus_cfg.mosi_io_num = mosi;
    bus_cfg.sclk_io_num = clk;
    bus_cfg.quadwp_io_num = -1; //not used
    bus_cfg.quadhd_io_num = -1; //not used
    bus_cfg.max_transfer_sz = MAX_TRANSFER_BYTES + 8;
    bus_cfg.flags = 0;
    bus_cfg.intr_flags = 0;
    spi_dev_cfg.clock_speed_hz=SPI_MASTER_FREQ_80M;
    spi_dev_cfg.mode=0;                     //SPI mode 0
    spi_dev_cfg.spics_io_num=-1;            //CS pin not used
    spi_dev_cfg.queue_size=1;
    esp_err_t ret;
    ret = spi_bus_initialize(HSPI_HOST, &bus_cfg, 1);
    ESP_ERROR_CHECK(ret);
    ret = spi_bus_add_device(HSPI_HOST, &spi_dev_cfg, &hspi);
    ESP_ERROR_CHECK(ret);
    hspiSemaphore = xSemaphoreCreateBinary(); // creates a taken semaphore
    assert(hspiSemaphore != NULL);
    xSemaphoreGive(hspiSemaphore);
    isInit = 1;
  } else {
    ESP_LOGW(TAG, "already init");
  }
  return ret;
}

void hspi_writeBytes(uint8_t *data, uint32_t size) {
  if (data == NULL || size == 0) { return; }
  xSemaphoreTake(hspiSemaphore, portMAX_DELAY);
  while (size > 0) {
    uint32_t chunk = (size > MAX_TRANSFER_BYTES) ? MAX_TRANSFER_BYTES : size;
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length    = chunk * 8;   // length in bits
    t.tx_buffer = data;
    esp_err_t ret = spi_device_transmit(hspi, &t);
    if (ret != ESP_OK)
    {
      ESP_LOGE(TAG, "SPI transmit failed: %s", esp_err_to_name(ret));
      break;
    }
    data += chunk;
    size -= chunk;
  }
  xSemaphoreGive(hspiSemaphore);
}

