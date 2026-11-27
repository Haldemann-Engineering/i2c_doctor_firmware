/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef GLOBALS_H
#define GLOBALS_H

/* Global CPP includes */
#include <bitset>
#include <stdint.h> // uint8_t
#include <stdio.h>
#include <string.h> // NULL

/* Global FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* Global ESP32 includes */
#include "esp_log.h"

/* Global app includes */
#include "hal/app_hal.h"
#include "memory/memory.h"
#include "versions.h"

/* Global defines */
#define DEVICE_TYPE_NAME "I2C Doctor"
#define DEVICE_SUBTYPE_NAME "ESP32"
#define HARDWARE_ID "300026"
#define PRODUCT_ID  "A00026"
#define PRODUCT_URL "https://i2c-doctor.com"
// #define FOTA_NAME   "i2c_doctor_esp32"
// #define FOTA_URL    "https://i2c-doctor.com/fota"

#define AP_SSID DEVICE_TYPE_NAME
#define AP_PASSWORD "" // WPA2_PSK only enabled when >= 8 characters

/* Global app structs */
typedef enum : uint8_t {
  BUTTON_UP = 0,
  BUTTON_MIDDLE,
  BUTTON_DOWN
} buttonId_t;

typedef enum : uint8_t {
  BUTTON_EVENT_PRESSED,
  BUTTON_EVENT_RELEASED,
  BUTTON_EVENT_LONG_PRESS,
  BUTTON_EVENT_REPEAT
} buttonEventType_t;

typedef struct {
  buttonId_t id;
  buttonEventType_t type;
  uint32_t dt;
} buttonEvent_t;

typedef struct {
  int16_t longCable;
  int16_t noise;
  int16_t sdaHold;
  int16_t clockStretch;
} injectedFaultValues_t;

typedef struct {
  int8_t hPos;
  int8_t lPos;
} nibbles_t;

/* Global app defines */
#define COLOR_GOOD color(0,200,0)
#define COLOR_WARN color(200,200,0)
#define COLOR_BAD color(200,0,0)
#define COLOR_TEXT color(200,200,200)
#define COLOR_TEXT_WEAK color(80,80,80)
#define COLOR_INPUT color(160,32,240)
#define COLOR_CURSOR color(50,100,250)
#define COLOR_SCROLLBAR_BACK color(5,5,5)
#define COLOR_SCROLLBAR color(90,90,90)

#define FONT_TITLE_BIG TFT::FONT_NOTO_SANS_MEDIUM_32
#define FONT_TITLE TFT::FONT_NOTO_SANS_BOLD_16
#define FONT_TEXT_BIG TFT::FONT_NOTO_SANS_MEDIUM_24
#define FONT_TEXT TFT::FONT_NOTO_SANS_MEDIUM_16
#define FONT_TEXT_SMALL TFT::FONT_NOTO_SANS_MEDIUM_8
#define FONT_MENU TFT::FONT_NOTO_SANS_BOLD_16

/* Global app defines (runtime) */
#define I2C_SPEED_KHZ (Memory::readTargetSpeed())
#define I2C_SPEED_HZ (Memory::readTargetSpeed() * 1000)

/* Global app variables */
extern uint16_t global_faultsInjectedCtr;
extern uint16_t global_faultTaskFaultsInjectedCtr;
extern injectedFaultValues_t global_injectedFaultValues;
extern volatile bool global_isMenuActionActive; // volatile since used in two different tasks
extern nibbles_t global_addrNibbles; // last used I2C address (high nibble 0-7 & low nibble 0-F)

/* Global inline helper functions */
inline uint8_t nibblesToByte(nibbles_t n) {
  return ((uint8_t)(((n.hPos & 0x0F) << 4) | (n.lPos & 0x0F)));
}

inline nibbles_t byteToNibbles(uint8_t byteVal) {
  return {(int8_t)(byteVal >> 4), (int8_t)(byteVal & 0x0F)};
}

inline char nibbleToHexChar(int8_t nibble) {
  uint8_t val = (uint8_t)(nibble & 0x0F);
  return ((val < 10) ? (char)('0' + val) : (char)('A' + (val - 10)));
}

inline float map_f(float value, float inMin, float inMax, float outMin, float outMax) {
  float denom = inMax - inMin;
  if (denom == 0.0f) { return outMin; } // prevent division by zero
  return (outMin + ((value - inMin) * (outMax - outMin)) / denom);
}

#endif /* GLOBALS_H */
