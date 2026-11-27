/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _LIB_HSPI_H_
#define _LIB_HSPI_H_

#include "driver/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t hspi_init(gpio_num_t miso, gpio_num_t mosi, gpio_num_t clk);
void hspi_writeBytes(uint8_t *data, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif /* _LIB_HSPI_H_ */
