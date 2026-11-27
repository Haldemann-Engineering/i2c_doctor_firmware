/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _LIB_I2C_2_H_
#define _LIB_I2C_2_H_

#include "driver/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t i2c_2_init(gpio_num_t sda, gpio_num_t scl, uint32_t speed); // speed in Hz: 100000 (for 100kHz) or 400000 (for 400kHz)
esp_err_t i2c_2_deinit(void);
esp_err_t i2c_2_probe(uint8_t slave_addr);
esp_err_t i2c_2_probeRead(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size);
esp_err_t i2c_2_readOnly(uint8_t slave_addr, uint8_t *data, size_t size);
esp_err_t i2c_2_read(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size, uint8_t *data, size_t size);
esp_err_t i2c_2_writeOnly(uint8_t slave_addr, uint8_t *data, size_t size);
esp_err_t i2c_2_write(uint8_t slave_addr, uint32_t byte_addr, uint8_t byte_addr_size, uint8_t *data, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* _LIB_I2C_2_H_ */