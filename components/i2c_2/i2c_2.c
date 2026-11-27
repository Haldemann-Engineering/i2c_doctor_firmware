/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "esp_log.h"
#include "driver/i2c_master.h"

#include "i2c_2.h"

#define I2C_TIMEOUT_DEFAULT 50 // in ms
#define I2C_TIMEOUT_SHORT   10 // in ms

static const char *TAG = "I2C_2";
static i2c_master_bus_handle_t s_bus     = NULL;
static i2c_master_dev_handle_t s_dev     = NULL;
static uint8_t                 s_dev_addr = 0xFF;
static uint32_t                s_speed    = 0;
static SemaphoreHandle_t       s_sem      = NULL;

static esp_err_t ensure_dev(uint8_t addr) {
  if (s_dev != NULL && addr == s_dev_addr) { return ESP_OK; }
  if (s_dev != NULL) { i2c_master_bus_rm_device(s_dev); s_dev = NULL; }
  i2c_device_config_t dev_cfg = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address  = addr,
    .scl_speed_hz    = s_speed,
  };
  esp_err_t ret = i2c_master_bus_add_device(s_bus, &dev_cfg, &s_dev);
  if (ret == ESP_OK) { s_dev_addr = addr; }
  return ret;
}

esp_err_t i2c_2_init(gpio_num_t sda, gpio_num_t scl, uint32_t speed) {
  if (s_sem == NULL) {
    s_sem = xSemaphoreCreateBinary();
    assert(s_sem != NULL);
    xSemaphoreGive(s_sem);
  }
  if (s_bus == NULL) {
    ESP_LOGI(TAG, "init");
    /* i2c_common_set_pins calls esp_gpio_reserve without revoking first, so it
     * spuriously warns "GPIO not usable" every time the driver re-configures its
     * own pins (FSM reset after timeout/busy-bus). Suppress that tag. */
    esp_log_level_set("i2c.common", ESP_LOG_ERROR);
    i2c_master_bus_config_t bus_cfg = {
      .clk_source        = I2C_CLK_SRC_DEFAULT,
      .i2c_port          = I2C_NUM_1,
      .scl_io_num        = scl,
      .sda_io_num        = sda,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = false,
    };
    esp_err_t ret = i2c_new_master_bus(&bus_cfg, &s_bus);
    if (ret != ESP_OK) { return ret; }
    s_speed = speed;
    return ESP_OK;
  }
  ESP_LOGI(TAG, "re-init");
  xSemaphoreTake(s_sem, portMAX_DELAY);
  if (speed != s_speed) {
    if (s_dev != NULL) {
      i2c_master_bus_rm_device(s_dev);
      s_dev = NULL;
      s_dev_addr = 0xFF;
    }
    s_speed = speed;
  }
  xSemaphoreGive(s_sem);
  return ESP_OK;
}

esp_err_t i2c_2_deinit(void) {
  if (s_bus == NULL) { return ESP_OK; }
  xSemaphoreTake(s_sem, portMAX_DELAY);
  if (s_dev != NULL) { i2c_master_bus_rm_device(s_dev); s_dev = NULL; }
  esp_err_t ret = i2c_del_master_bus(s_bus);
  s_bus = NULL;
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_probe(uint8_t slave_addr) {
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_log_level_set("i2c.master", ESP_LOG_NONE); // suppress: "i2c.master: probe device timeout"
  // esp_err_t ret = i2c_master_probe(s_bus, slave_addr, I2C_TIMEOUT_SHORT);
  /* A custom function is used here since i2c_master_probe() does not use s_speed (100kHz hardcoded)
   * i2c_master_probe_with_speed() was manually added to the esp-idf in:
   * - 'esp-idf/components/esp_driver_i2c/i2c_master.c'
   * - 'esp-idf/components/esp_driver_i2c/include/driver/i2c_master.h'
   * (See i2c_probe_speed.patch described in the README.md)
   */
  esp_err_t ret = i2c_master_probe_with_speed(s_bus, slave_addr, s_speed, I2C_TIMEOUT_SHORT);
  esp_log_level_set("i2c.master", ESP_LOG_ERROR);
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_probeRead(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size) {
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_err_t ret = ensure_dev(slave_addr);
  if (ret == ESP_OK) {
    uint8_t dummyByte = 0;
    esp_log_level_set("i2c.master", ESP_LOG_NONE); // suppress: "i2c.master: I2C software timeout"
    if (byte_addr_size > 0) {
      uint8_t write_buf[4];
      uint8_t write_len = 0;
      switch (byte_addr_size) {
        case 4: write_buf[write_len++] = (byte_addr >> 24) & 0xFF; // fallthrough
        case 3: write_buf[write_len++] = (byte_addr >> 16) & 0xFF; // fallthrough
        case 2: write_buf[write_len++] = (byte_addr >> 8)  & 0xFF; // fallthrough
        case 1: write_buf[write_len++] =  byte_addr        & 0xFF;
      }
      ret = i2c_master_transmit_receive(s_dev, write_buf, write_len, &dummyByte, 1, I2C_TIMEOUT_SHORT);
    } else {
      ret = i2c_master_receive(s_dev, &dummyByte, 1, I2C_TIMEOUT_SHORT);
    }
    esp_log_level_set("i2c.master", ESP_LOG_ERROR);
  }
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_readOnly(uint8_t slave_addr, uint8_t *data, size_t size) {
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_err_t ret = ensure_dev(slave_addr);
  if (ret == ESP_OK) { ret = i2c_master_receive(s_dev, data, size, I2C_TIMEOUT_DEFAULT); }
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_read(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size, uint8_t *data, size_t data_size) {
  uint8_t write_buf[4];
  uint8_t write_len = 0;
  switch (byte_addr_size) {
    case 4: write_buf[write_len++] = (byte_addr >> 24) & 0xFF; // fallthrough
    case 3: write_buf[write_len++] = (byte_addr >> 16) & 0xFF; // fallthrough
    case 2: write_buf[write_len++] = (byte_addr >> 8)  & 0xFF; // fallthrough
    case 1: write_buf[write_len++] =  byte_addr        & 0xFF;
  }
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_err_t ret = ensure_dev(slave_addr);
  if (ret == ESP_OK) { ret = i2c_master_transmit_receive(s_dev, write_buf, write_len, data, data_size, I2C_TIMEOUT_DEFAULT); }
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_writeOnly(uint8_t slave_addr, uint8_t *data, size_t size) {
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_err_t ret = ensure_dev(slave_addr);
  if (ret == ESP_OK) { ret = i2c_master_transmit(s_dev, data, size, I2C_TIMEOUT_DEFAULT); }
  xSemaphoreGive(s_sem);
  return ret;
}

esp_err_t i2c_2_write(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size, uint8_t *data, size_t data_size) {
  uint8_t write_buf[68]; // 4 addr bytes + max 64 data bytes
  assert(data_size <= 64);
  uint8_t write_len = 0;
  switch (byte_addr_size) {
    case 4: write_buf[write_len++] = (byte_addr >> 24) & 0xFF; // fallthrough
    case 3: write_buf[write_len++] = (byte_addr >> 16) & 0xFF; // fallthrough
    case 2: write_buf[write_len++] = (byte_addr >> 8)  & 0xFF; // fallthrough
    case 1: write_buf[write_len++] =  byte_addr        & 0xFF;
  }
  memcpy(write_buf + write_len, data, data_size);
  write_len += (uint8_t)data_size;
  xSemaphoreTake(s_sem, portMAX_DELAY);
  esp_err_t ret = ensure_dev(slave_addr);
  if (ret == ESP_OK) { ret = i2c_master_transmit(s_dev, write_buf, write_len, I2C_TIMEOUT_DEFAULT); }
  xSemaphoreGive(s_sem);
  return ret;
}
