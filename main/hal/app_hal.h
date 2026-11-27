/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef APP_HAL_H
#define APP_HAL_H

#include <string.h>
/* FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
/* ESP32 includes */
#include "esp_log.h"
#include "esp_sleep.h"
#include "driver/gpio.h"
/* Component includes */
#include "adc.h"
#include "hspi.h"
#include "tft.h"
/* App includes */
#include "pin_defines.h"

namespace HAL {

  extern TFT tft;

  void init(uint16_t rotation);

  typedef enum : uint8_t {
    INPUT = 0x01,           // bit0
    OUTPUT = 0x02,          // bit1
    INPUT_OUTPUT = 0x03,    // bit0 + bit1
    OUTPUT_OD = 0x06,       // bit1 + bit2 (OD)
    INPUT_OUTPUT_OD = 0x07, // bit0 + bit1 + bit2 (OD)
    INPUT_PULLUP = 0x11,
    OUTPUT_OD_PULLUP = 0x16,
    INPUT_OUTPUT_OD_PULLUP = 0x17,
    INPUT_PULLDOWN = 0x21
  } io_mode_t;

  int8_t initGPIO(uint8_t pinNr, io_mode_t mode);
  void writeGPIO(uint8_t pinNr, bool value);
  bool readGPIO(uint8_t pinNr);
  uint16_t analogReadGPIO(uint8_t pinNr, uint32_t nSamples, adc_atten_t atten);
  float measureGPIOVoltage(uint8_t pinNr, uint32_t nSamples); // in V
  float measureGPIORiseTime(uint8_t pinNr); // in ns

  typedef enum : uint8_t { // gpio_int_type_t
    INTR_TYPE_EDGE_POS = GPIO_INTR_POSEDGE, // 1
    INTR_TYPE_EDGE_NEG = GPIO_INTR_NEGEDGE, // 2
    INTR_TYPE_EDGE_ANY = GPIO_INTR_ANYEDGE, // 3
    INTR_TYPE_LEVEL_LOW = GPIO_INTR_LOW_LEVEL, // 4
    INTR_TYPE_LEVEL_HIGH = GPIO_INTR_HIGH_LEVEL, // 5
  } io_intr_type_t;

  //static void IRAM_ATTR my_gpio_isr_handler(void* arg) { uint32_t gpio_num = (uint32_t)(arg); }
  bool enableGPIOInterrupt(uint8_t pinNr, void (*funcPtr)(void*), io_intr_type_t intrType);
  bool disableGPIOInterrupt(uint8_t pinNr);

  bool readBtnUp();
  bool readBtnDown();
  bool readBtnLeft();
  bool readBtnRight();
  bool readBtnMiddle();
  uint8_t readBtnByte();
  bool isAnyButtonPressed();
  void setButtonRotation(uint16_t rotation);
  TFT::rotation_t getButtonRotation();
  
  void setTftCsPin(bool value);
  void setTftDcPin(bool value);
  void setTftResetPin(bool value);
  void setTftBacklight(uint8_t percent); // 0... 100
  uint8_t getTftBacklight(); // 0... 100
  void setTftBacklightPin(bool value);
  bool getTftBacklightPin();
  
  void setPWMFrequency(uint32_t freq); // 10... 9765 Hz (13bit) or 19... 19531 Hz (12bit) or 38... 39062 Hz (11bit) etc.
  void setPWMDutyCycleResolution(uint8_t res); // 0... 20 (default: 13)
  void writePWM(gpio_num_t pinNr, uint32_t dutyCycleValue); // 0... 8192 (13bit) or 4096 (12bit) or 2048 (11bit) etc.
  void stopPWM(gpio_num_t pinNr);
  
  void writeDAC(gpio_num_t pinNr, uint8_t value);
  
  void delay(uint32_t time);
  uint32_t millis();
  uint32_t micros();
  uint32_t cycles();
  
  void restart();
  void turnOff(uint64_t us = 0);

  void initIOExp();
  void writeIOExp(uint8_t data);
  uint8_t readIOExpOutputRegister();

  void i2cEnable(bool en);
  void tRiseEnable(bool en);
  void adcEnable(bool en);

  void i2cInit(uint8_t sda, uint8_t scl, uint32_t speed); // i2c_init() wrapper

};

#endif //APP_HAL_H
