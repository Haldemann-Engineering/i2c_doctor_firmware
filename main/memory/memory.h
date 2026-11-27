/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef MEMORY_H
#define MEMORY_H

#include <string.h>
/* FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
/* ESP32 includes */
#include "esp_log.h"
/* Component includes */
#include "nvm.h"

struct calibrationData_t {
  float vAdcSda_10k, vAdcScl_10k;
  float vAdcSda_4k7, vAdcScl_4k7;
  float vAdcSda_2k2, vAdcScl_2k2;
  float vAdcSda_1k,  vAdcScl_1k;
  float tRiseSda_10k, tRiseScl_10k;
  float tRiseSda_4k7, tRiseScl_4k7;
  float tRiseSda_2k2, tRiseScl_2k2;
  float tRiseSda_1k,  tRiseScl_1k;
  float dcSda_10k, dcScl_10k;
  float dcSda_4k7, dcScl_4k7;
  float dcSda_2k2, dcScl_2k2;
  float dcSda_1k,  dcScl_1k;
};

namespace Memory {

  void init();

  void initSystem();
  bool readHwTestPassed();
  bool storeHwTestPassed(bool hwTestPassed);
  bool readFirstCalibration();
  bool storeFirstCalibration(bool firstCali);

  void initSettings();
  uint16_t readTargetSpeed();
  bool storeTargetSpeed(uint16_t targetSpeed);
  uint16_t readRotation();
  bool storeRotation(uint16_t rotation);
  uint8_t readBrightness();
  bool storeBrightness(uint8_t brightness);

  void initCalibrations();
  bool storeAllCalibrations(const calibrationData_t &data);
  float readVAdcSda_10k();
  float readVAdcScl_10k();
  bool storeVAdcI2c_10k(float vAdcSda10k, float vAdcScl10k);
  float readVAdcSda_4k7();
  float readVAdcScl_4k7();
  bool storeVAdcI2c_4k7(float vAdcSda4k7, float vAdcScl4k7);
  float readVAdcSda_2k2();
  float readVAdcScl_2k2();
  bool storeVAdcI2c_2k2(float vAdcSda2k2, float vAdcScl2k2);
  float readVAdcSda_1k();
  float readVAdcScl_1k();
  bool storeVAdcI2c_1k(float vAdcSda1k, float vAdcScl1k);
  float readTRiseSda_10k();
  float readTRiseScl_10k();
  bool storeTRiseI2c_10k(float tRiseSda10k, float tRiseScl10k);
  float readTRiseSda_4k7();
  float readTRiseScl_4k7();
  bool storeTRiseI2c_4k7(float tRiseSda4k7, float tRiseScl4k7);
  float readTRiseSda_2k2();
  float readTRiseScl_2k2();
  bool storeTRiseI2c_2k2(float tRiseSda2k2, float tRiseScl2k2);
  float readTRiseSda_1k();
  float readTRiseScl_1k();
  bool storeTRiseI2c_1k(float tRiseSda1k, float tRiseScl1k);
  float readDeltaCSda_10k();
  float readDeltaCSda_4k7();
  float readDeltaCSda_2k2();
  float readDeltaCSda_1k();
  float readDeltaCScl_10k();
  float readDeltaCScl_4k7();
  float readDeltaCScl_2k2();
  float readDeltaCScl_1k();
  bool storeDeltaCI2c_10k(float dcSda10k, float dcScl10k);
  bool storeDeltaCI2c_4k7(float dcSda4k7, float dcScl4k7);
  bool storeDeltaCI2c_2k2(float dcSda2k2, float dcScl2k2);
  bool storeDeltaCI2c_1k(float dcSda1k, float dcScl1k);

  bool storeFactoryCalis(const calibrationData_t &data);
  bool readFactoryCalis(calibrationData_t &data);
  bool factoryReset();

};

#endif //MEMORY_H
