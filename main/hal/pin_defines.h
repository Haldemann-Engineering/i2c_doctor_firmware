/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef APP_PIN_DEFINES_H
#define APP_PIN_DEFINES_H

#include "versions.h"

/* Pin defines -------------------------------------------------------------- */
#define GPIO_BTN_UP         35
#define GPIO_BTN_DOWN_V11   25 // was swapped with GPIO_LED_Y in V11
#define GPIO_BTN_DOWN_V10   23
extern uint8_t GPIO_BTN_DOWN;
#define GPIO_BTN_LEFT       GPIO_BTN_DOWN
#define GPIO_BTN_RIGHT      GPIO_BTN_UP
#define GPIO_BTN_MIDDLE     0 // LOW active

#define GPIO_TFT_RESET      4 // LOW active
#define GPIO_TFT_DC         27
#define GPIO_TFT_CS         15 // LOW active
#define GPIO_TFT_MISO       -1
#define GPIO_TFT_MOSI       13
#define GPIO_TFT_CLK        14
#define GPIO_TFT_BACKLIGHT  2

#define GPIO_I2C_SDA        21
#define GPIO_I2C_SCL        22
#define GPIO_I2C_2_SDA      19
#define GPIO_I2C_2_SCL      18

#define GPIO_ADC_VDD_USR    34
#define GPIO_ADC_SDA        36
#define GPIO_ADC_SCL        39

#define GPIO_T_RISE_SDA     32
#define GPIO_T_RISE_SCL     33

#define GPIO_EN_I2C_V12     16 // was swapped with GPIO_EN_T_RISE in V12
#define GPIO_EN_I2C_V10     12
extern uint8_t GPIO_EN_I2C;
#define GPIO_EN_T_RISE_V12  12 // was swapped with GPIO_EN_I2C in V12
#define GPIO_EN_T_RISE_V10  16
extern uint8_t GPIO_EN_T_RISE;
#define GPIO_EN_ADC         17
#define GPIO_EN_PULLUPS     5

#define GPIO_LED_Y_V11      23 // was swapped with GPIO_BTN_DOWN in V11
#define GPIO_LED_Y_V10      25
extern uint8_t GPIO_LED_Y;
#define GPIO_LED_R          26

#endif //APP_PIN_DEFINES_H
