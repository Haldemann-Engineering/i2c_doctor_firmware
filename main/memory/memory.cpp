/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "memory.h"

static const char *TAG = "MEMORY";

void Memory::init() {
  ESP_LOGI(TAG, "init");
  nvm_init();
  Memory::initSystem();
  Memory::initSettings();
  Memory::initCalibrations();
}

// -------------------------------------------------
void Memory::initSystem() {
  bool commit = false;
  nvm_open("system", true);
  uint8_t hwTestPassed = 0;
  if(nvm_getUInt8("hwTestPassed", &hwTestPassed) != ESP_OK) {
    nvm_setUInt8("hwTestPassed", 0);
    commit = true;
  }
  uint8_t firstCali = 0;
  if(nvm_getUInt8("firstCali", &firstCali) != ESP_OK) {
    nvm_setUInt8("firstCali", 0);
    commit = true;
  }
  if (commit) { nvm_commit(); }
  nvm_close();
}

bool Memory::readHwTestPassed() {
  uint8_t hwTestPassed = 0;
  nvm_open("system", false);
  nvm_getUInt8("hwTestPassed", &hwTestPassed);
  nvm_close();
  return hwTestPassed;
}

bool Memory::storeHwTestPassed(bool hwTestPassed) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing hwTestPassed");
  nvm_open("system", true);
  ret = nvm_setUInt8("hwTestPassed", hwTestPassed);
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

bool Memory::readFirstCalibration() {
  uint8_t firstCali = 0;
  nvm_open("system", false);
  nvm_getUInt8("firstCali", &firstCali);
  nvm_close();
  return firstCali;
}

bool Memory::storeFirstCalibration(bool firstCali) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing firstCali");
  nvm_open("system", true);
  ret = nvm_setUInt8("firstCali", firstCali);
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

// -------------------------------------------------
void Memory::initSettings() {
  bool commit = false;
  nvm_open("settings", true);
  uint16_t targetSpeed = 0;
  if(nvm_getUInt16("targetSpeed", &targetSpeed) != ESP_OK) {
    nvm_setUInt16("targetSpeed", 100); // DEFAULT_TARGET_SPEED
    commit = true;
  }
  uint16_t rotation = 0;
  if(nvm_getUInt16("rotation", &rotation) != ESP_OK) {
    nvm_setUInt16("rotation", 0); // DEFAULT_ROTATION
    commit = true;
  }
  uint8_t brightness = 0;
  if(nvm_getUInt8("brightness", &brightness) != ESP_OK) {
    nvm_setUInt8("brightness", 64); // DEFAULT_BRIGHTNESS
    commit = true;
  }
  if (commit) { nvm_commit(); }
  nvm_close();
}

uint16_t Memory::readTargetSpeed() {
  uint16_t targetSpeed = 0;
  nvm_open("settings", false);
  nvm_getUInt16("targetSpeed", &targetSpeed);
  nvm_close();
  return targetSpeed;
}

bool Memory::storeTargetSpeed(uint16_t targetSpeed) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing targetSpeed");
  nvm_open("settings", true);
  ret = nvm_setUInt16("targetSpeed", targetSpeed);
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

uint16_t Memory::readRotation() {
  uint16_t rotation = 0;
  nvm_open("settings", false);
  nvm_getUInt16("rotation", &rotation);
  nvm_close();
  return rotation;
}

bool Memory::storeRotation(uint16_t rotation) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing rotation");
  nvm_open("settings", true);
  ret = nvm_setUInt16("rotation", rotation);
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

uint8_t Memory::readBrightness() {
  uint8_t brightness = 0;
  nvm_open("settings", false);
  nvm_getUInt8("brightness", &brightness);
  nvm_close();
  return brightness;
}

bool Memory::storeBrightness(uint8_t brightness) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing brightness");
  nvm_open("settings", true);
  ret = nvm_setUInt8("brightness", brightness);
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

// -------------------------------------------------
void Memory::initCalibrations() {
  bool commit = false;
  nvm_open("calibrations", true);
  // SDA - vAdc
  uint32_t vAdcSda10k = 0;
  if(nvm_getUInt32("vAdcSda10k", &vAdcSda10k) != ESP_OK) { nvm_setUInt32("vAdcSda10k", 0); commit = true; }
  uint32_t vAdcSda4k7 = 0;
  if(nvm_getUInt32("vAdcSda4k7", &vAdcSda4k7) != ESP_OK) { nvm_setUInt32("vAdcSda4k7", 0); commit = true; }
  uint32_t vAdcSda2k2 = 0;
  if(nvm_getUInt32("vAdcSda2k2", &vAdcSda2k2) != ESP_OK) { nvm_setUInt32("vAdcSda2k2", 0); commit = true; }
  uint32_t vAdcSda1k = 0;
  if(nvm_getUInt32("vAdcSda1k", &vAdcSda1k) != ESP_OK) { nvm_setUInt32("vAdcSda1k", 0); commit = true; }
  // SCL - vAdc
  uint32_t vAdcScl10k = 0;
  if(nvm_getUInt32("vAdcScl10k", &vAdcScl10k) != ESP_OK) { nvm_setUInt32("vAdcScl10k", 0); commit = true; }
  uint32_t vAdcScl4k7 = 0;
  if(nvm_getUInt32("vAdcScl4k7", &vAdcScl4k7) != ESP_OK) { nvm_setUInt32("vAdcScl4k7", 0); commit = true; }
  uint32_t vAdcScl2k2 = 0;
  if(nvm_getUInt32("vAdcScl2k2", &vAdcScl2k2) != ESP_OK) { nvm_setUInt32("vAdcScl2k2", 0); commit = true; }
  uint32_t vAdcScl1k = 0;
  if(nvm_getUInt32("vAdcScl1k", &vAdcScl1k) != ESP_OK) { nvm_setUInt32("vAdcScl1k", 0); commit = true; }
  // SDA - tRise
  uint32_t tRiseSda10k = 0;
  if(nvm_getUInt32("tRiseSda10k", &tRiseSda10k) != ESP_OK) { nvm_setUInt32("tRiseSda10k", 0); commit = true; }
  uint32_t tRiseSda4k7 = 0;
  if(nvm_getUInt32("tRiseSda4k7", &tRiseSda4k7) != ESP_OK) { nvm_setUInt32("tRiseSda4k7", 0); commit = true; }
  uint32_t tRiseSda2k2 = 0;
  if(nvm_getUInt32("tRiseSda2k2", &tRiseSda2k2) != ESP_OK) { nvm_setUInt32("tRiseSda2k2", 0); commit = true; }
  uint32_t tRiseSda1k = 0;
  if(nvm_getUInt32("tRiseSda1k", &tRiseSda1k) != ESP_OK) { nvm_setUInt32("tRiseSda1k", 0); commit = true; }
  // SCL - tRise
  uint32_t tRiseScl10k = 0;
  if(nvm_getUInt32("tRiseScl10k", &tRiseScl10k) != ESP_OK) { nvm_setUInt32("tRiseScl10k", 0); commit = true; }
  uint32_t tRiseScl4k7 = 0;
  if(nvm_getUInt32("tRiseScl4k7", &tRiseScl4k7) != ESP_OK) { nvm_setUInt32("tRiseScl4k7", 0); commit = true; }
  uint32_t tRiseScl2k2 = 0;
  if(nvm_getUInt32("tRiseScl2k2", &tRiseScl2k2) != ESP_OK) { nvm_setUInt32("tRiseScl2k2", 0); commit = true; }
  uint32_t tRiseScl1k = 0;
  if(nvm_getUInt32("tRiseScl1k", &tRiseScl1k) != ESP_OK) { nvm_setUInt32("tRiseScl1k", 0); commit = true; }
  // SDA - deltaC
  uint32_t dcSda10k = 0;
  if(nvm_getUInt32("dcSda10k", &dcSda10k) != ESP_OK) { nvm_setUInt32("dcSda10k", 0); commit = true; }
  uint32_t dcSda4k7 = 0;
  if(nvm_getUInt32("dcSda4k7", &dcSda4k7) != ESP_OK) { nvm_setUInt32("dcSda4k7", 0); commit = true; }
  uint32_t dcSda2k2 = 0;
  if(nvm_getUInt32("dcSda2k2", &dcSda2k2) != ESP_OK) { nvm_setUInt32("dcSda2k2", 0); commit = true; }
  uint32_t dcSda1k = 0;
  if(nvm_getUInt32("dcSda1k", &dcSda1k) != ESP_OK) { nvm_setUInt32("dcSda1k", 0); commit = true; }
  // SCL - deltaC
  uint32_t dcScl10k = 0;
  if(nvm_getUInt32("dcScl10k", &dcScl10k) != ESP_OK) { nvm_setUInt32("dcScl10k", 0); commit = true; }
  uint32_t dcScl4k7 = 0;
  if(nvm_getUInt32("dcScl4k7", &dcScl4k7) != ESP_OK) { nvm_setUInt32("dcScl4k7", 0); commit = true; }
  uint32_t dcScl2k2 = 0;
  if(nvm_getUInt32("dcScl2k2", &dcScl2k2) != ESP_OK) { nvm_setUInt32("dcScl2k2", 0); commit = true; }
  uint32_t dcScl1k = 0;
  if(nvm_getUInt32("dcScl1k", &dcScl1k) != ESP_OK) { nvm_setUInt32("dcScl1k", 0); commit = true; }
  if (commit) { nvm_commit(); }
  nvm_close();
}

bool Memory::storeAllCalibrations(const calibrationData_t &data) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing all calibrations");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("vAdcSda10k",  (uint32_t)(data.vAdcSda_10k  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl10k",  (uint32_t)(data.vAdcScl_10k  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda4k7",  (uint32_t)(data.vAdcSda_4k7  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl4k7",  (uint32_t)(data.vAdcScl_4k7  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda2k2",  (uint32_t)(data.vAdcSda_2k2  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl2k2",  (uint32_t)(data.vAdcScl_2k2  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda1k",   (uint32_t)(data.vAdcSda_1k   * 1000.0f));
  ret = nvm_setUInt32("vAdcScl1k",   (uint32_t)(data.vAdcScl_1k   * 1000.0f));
  ret = nvm_setUInt32("tRiseSda10k", (uint32_t)(data.tRiseSda_10k * 1000.0f));
  ret = nvm_setUInt32("tRiseScl10k", (uint32_t)(data.tRiseScl_10k * 1000.0f));
  ret = nvm_setUInt32("tRiseSda4k7", (uint32_t)(data.tRiseSda_4k7 * 1000.0f));
  ret = nvm_setUInt32("tRiseScl4k7", (uint32_t)(data.tRiseScl_4k7 * 1000.0f));
  ret = nvm_setUInt32("tRiseSda2k2", (uint32_t)(data.tRiseSda_2k2 * 1000.0f));
  ret = nvm_setUInt32("tRiseScl2k2", (uint32_t)(data.tRiseScl_2k2 * 1000.0f));
  ret = nvm_setUInt32("tRiseSda1k",  (uint32_t)(data.tRiseSda_1k  * 1000.0f));
  ret = nvm_setUInt32("tRiseScl1k",  (uint32_t)(data.tRiseScl_1k  * 1000.0f));
  ret = nvm_setUInt32("dcSda10k",    (uint32_t)(data.dcSda_10k    * 1000.0f));
  ret = nvm_setUInt32("dcScl10k",    (uint32_t)(data.dcScl_10k    * 1000.0f));
  ret = nvm_setUInt32("dcSda4k7",    (uint32_t)(data.dcSda_4k7    * 1000.0f));
  ret = nvm_setUInt32("dcScl4k7",    (uint32_t)(data.dcScl_4k7    * 1000.0f));
  ret = nvm_setUInt32("dcSda2k2",    (uint32_t)(data.dcSda_2k2    * 1000.0f));
  ret = nvm_setUInt32("dcScl2k2",    (uint32_t)(data.dcScl_2k2    * 1000.0f));
  ret = nvm_setUInt32("dcSda1k",     (uint32_t)(data.dcSda_1k     * 1000.0f));
  ret = nvm_setUInt32("dcScl1k",     (uint32_t)(data.dcScl_1k     * 1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

// SDA - vAdc
float Memory::readVAdcSda_10k() {
  uint32_t vAdcSda10k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcSda10k", &vAdcSda10k);
  nvm_close();
  return ((float)(vAdcSda10k)/1000.0f);
}

bool Memory::storeVAdcI2c_10k(float vAdcSda10k, float vAdcScl10k) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing vAdcSda10k & vAdcScl10k");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("vAdcSda10k", (uint32_t)(vAdcSda10k*1000.0f));
  ret = nvm_setUInt32("vAdcScl10k", (uint32_t)(vAdcScl10k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readVAdcSda_4k7() {
  uint32_t vAdcSda4k7 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcSda4k7", &vAdcSda4k7);
  nvm_close();
  return ((float)(vAdcSda4k7)/1000.0f);
}

bool Memory::storeVAdcI2c_4k7(float vAdcSda4k7, float vAdcScl4k7) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing vAdcSda4k7 & vAdcScl4k7");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("vAdcSda4k7", (uint32_t)(vAdcSda4k7*1000.0f));
  ret = nvm_setUInt32("vAdcScl4k7", (uint32_t)(vAdcScl4k7*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readVAdcSda_2k2() {
  uint32_t vAdcSda2k2 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcSda2k2", &vAdcSda2k2);
  nvm_close();
  return ((float)(vAdcSda2k2)/1000.0f);
}

bool Memory::storeVAdcI2c_2k2(float vAdcSda2k2, float vAdcScl2k2) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing vAdcSda2k2 & vAdcScl2k2");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("vAdcSda2k2", (uint32_t)(vAdcSda2k2*1000.0f));
  ret = nvm_setUInt32("vAdcScl2k2", (uint32_t)(vAdcScl2k2*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readVAdcSda_1k() {
  uint32_t vAdcSda1k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcSda1k", &vAdcSda1k);
  nvm_close();
  return ((float)(vAdcSda1k)/1000.0f);
}

bool Memory::storeVAdcI2c_1k(float vAdcSda1k, float vAdcScl1k) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing vAdcSda1k & vAdcScl1k");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("vAdcSda1k", (uint32_t)(vAdcSda1k*1000.0f));
  ret = nvm_setUInt32("vAdcScl1k", (uint32_t)(vAdcScl1k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

// SCL - vAdc
float Memory::readVAdcScl_10k() {
  uint32_t vAdcScl10k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcScl10k", &vAdcScl10k);
  nvm_close();
  return ((float)(vAdcScl10k)/1000.0f);
}

float Memory::readVAdcScl_4k7() {
  uint32_t vAdcScl4k7 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcScl4k7", &vAdcScl4k7);
  nvm_close();
  return ((float)(vAdcScl4k7)/1000.0f);
}

float Memory::readVAdcScl_2k2() {
  uint32_t vAdcScl2k2 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcScl2k2", &vAdcScl2k2);
  nvm_close();
  return ((float)(vAdcScl2k2)/1000.0f);
}

float Memory::readVAdcScl_1k() {
  uint32_t vAdcScl1k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("vAdcScl1k", &vAdcScl1k);
  nvm_close();
  return ((float)(vAdcScl1k)/1000.0f);
}

// SDA - tRise
float Memory::readTRiseSda_10k() {
  uint32_t tRiseSda10k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseSda10k", &tRiseSda10k);
  nvm_close();
  return ((float)(tRiseSda10k)/1000.0f);
}

bool Memory::storeTRiseI2c_10k(float tRiseSda10k, float tRiseScl10k) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing tRiseSda10k & tRiseScl10k");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("tRiseSda10k", (uint32_t)(tRiseSda10k*1000.0f));
  ret = nvm_setUInt32("tRiseScl10k", (uint32_t)(tRiseScl10k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readTRiseSda_4k7() {
  uint32_t tRiseSda4k7 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseSda4k7", &tRiseSda4k7);
  nvm_close();
  return ((float)(tRiseSda4k7)/1000.0f);
}

bool Memory::storeTRiseI2c_4k7(float tRiseSda4k7, float tRiseScl4k7) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing tRiseSda4k7 & tRiseScl4k7");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("tRiseSda4k7", (uint32_t)(tRiseSda4k7*1000.0f));
  ret = nvm_setUInt32("tRiseScl4k7", (uint32_t)(tRiseScl4k7*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readTRiseSda_2k2() {
  uint32_t tRiseSda2k2 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseSda2k2", &tRiseSda2k2);
  nvm_close();
  return ((float)(tRiseSda2k2)/1000.0f);
}

bool Memory::storeTRiseI2c_2k2(float tRiseSda2k2, float tRiseScl2k2) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing tRiseSda2k2 & tRiseScl2k2");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("tRiseSda2k2", (uint32_t)(tRiseSda2k2*1000.0f));
  ret = nvm_setUInt32("tRiseScl2k2", (uint32_t)(tRiseScl2k2*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

float Memory::readTRiseSda_1k() {
  uint32_t tRiseSda1k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseSda1k", &tRiseSda1k);
  nvm_close();
  return ((float)(tRiseSda1k)/1000.0f);
}

bool Memory::storeTRiseI2c_1k(float tRiseSda1k, float tRiseScl1k) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing tRiseSda1k & tRiseScl1k");
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("tRiseSda1k", (uint32_t)(tRiseSda1k*1000.0f));
  ret = nvm_setUInt32("tRiseScl1k", (uint32_t)(tRiseScl1k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

// SCL - tRise
float Memory::readTRiseScl_10k() {
  uint32_t tRiseScl10k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseScl10k", &tRiseScl10k);
  nvm_close();
  return ((float)(tRiseScl10k)/1000.0f);
}

float Memory::readTRiseScl_4k7() {
  uint32_t tRiseScl4k7 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseScl4k7", &tRiseScl4k7);
  nvm_close();
  return ((float)(tRiseScl4k7)/1000.0f);
}

float Memory::readTRiseScl_2k2() {
  uint32_t tRiseScl2k2 = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseScl2k2", &tRiseScl2k2);
  nvm_close();
  return ((float)(tRiseScl2k2)/1000.0f);
}

float Memory::readTRiseScl_1k() {
  uint32_t tRiseScl1k = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("tRiseScl1k", &tRiseScl1k);
  nvm_close();
  return ((float)(tRiseScl1k)/1000.0f);
}

// SDA - deltaC
float Memory::readDeltaCSda_10k() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcSda10k", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCSda_4k7() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcSda4k7", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCSda_2k2() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcSda2k2", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCSda_1k() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcSda1k", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
bool Memory::storeDeltaCI2c_10k(float dcSda10k, float dcScl10k) {
  esp_err_t ret = ESP_FAIL;
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("dcSda10k", (uint32_t)(dcSda10k*1000.0f));
  ret = nvm_setUInt32("dcScl10k", (uint32_t)(dcScl10k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}
bool Memory::storeDeltaCI2c_4k7(float dcSda4k7, float dcScl4k7) {
  esp_err_t ret = ESP_FAIL;
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("dcSda4k7", (uint32_t)(dcSda4k7*1000.0f));
  ret = nvm_setUInt32("dcScl4k7", (uint32_t)(dcScl4k7*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}
bool Memory::storeDeltaCI2c_2k2(float dcSda2k2, float dcScl2k2) {
  esp_err_t ret = ESP_FAIL;
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("dcSda2k2", (uint32_t)(dcSda2k2*1000.0f));
  ret = nvm_setUInt32("dcScl2k2", (uint32_t)(dcScl2k2*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}
bool Memory::storeDeltaCI2c_1k(float dcSda1k, float dcScl1k) {
  esp_err_t ret = ESP_FAIL;
  nvm_open("calibrations", true);
  ret = nvm_setUInt32("dcSda1k", (uint32_t)(dcSda1k*1000.0f));
  ret = nvm_setUInt32("dcScl1k", (uint32_t)(dcScl1k*1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}
// SCL - deltaC
float Memory::readDeltaCScl_10k() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcScl10k", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCScl_4k7() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcScl4k7", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCScl_2k2() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcScl2k2", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}
float Memory::readDeltaCScl_1k() {
  uint32_t v = 0;
  nvm_open("calibrations", false);
  nvm_getUInt32("dcScl1k", &v);
  nvm_close();
  return ((float)(v)/1000.0f);
}

// -------------------------------------------------
bool Memory::storeFactoryCalis(const calibrationData_t &data) {
  esp_err_t ret = ESP_FAIL;
  ESP_LOGI(TAG, "storing factory calibrations");
  nvm_open("factoryCalis", true);
  ret = nvm_setUInt32("vAdcSda10k",  (uint32_t)(data.vAdcSda_10k  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl10k",  (uint32_t)(data.vAdcScl_10k  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda4k7",  (uint32_t)(data.vAdcSda_4k7  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl4k7",  (uint32_t)(data.vAdcScl_4k7  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda2k2",  (uint32_t)(data.vAdcSda_2k2  * 1000.0f));
  ret = nvm_setUInt32("vAdcScl2k2",  (uint32_t)(data.vAdcScl_2k2  * 1000.0f));
  ret = nvm_setUInt32("vAdcSda1k",   (uint32_t)(data.vAdcSda_1k   * 1000.0f));
  ret = nvm_setUInt32("vAdcScl1k",   (uint32_t)(data.vAdcScl_1k   * 1000.0f));
  ret = nvm_setUInt32("tRiseSda10k", (uint32_t)(data.tRiseSda_10k * 1000.0f));
  ret = nvm_setUInt32("tRiseScl10k", (uint32_t)(data.tRiseScl_10k * 1000.0f));
  ret = nvm_setUInt32("tRiseSda4k7", (uint32_t)(data.tRiseSda_4k7 * 1000.0f));
  ret = nvm_setUInt32("tRiseScl4k7", (uint32_t)(data.tRiseScl_4k7 * 1000.0f));
  ret = nvm_setUInt32("tRiseSda2k2", (uint32_t)(data.tRiseSda_2k2 * 1000.0f));
  ret = nvm_setUInt32("tRiseScl2k2", (uint32_t)(data.tRiseScl_2k2 * 1000.0f));
  ret = nvm_setUInt32("tRiseSda1k",  (uint32_t)(data.tRiseSda_1k  * 1000.0f));
  ret = nvm_setUInt32("tRiseScl1k",  (uint32_t)(data.tRiseScl_1k  * 1000.0f));
  ret = nvm_setUInt32("dcSda10k",    (uint32_t)(data.dcSda_10k    * 1000.0f));
  ret = nvm_setUInt32("dcScl10k",    (uint32_t)(data.dcScl_10k    * 1000.0f));
  ret = nvm_setUInt32("dcSda4k7",    (uint32_t)(data.dcSda_4k7    * 1000.0f));
  ret = nvm_setUInt32("dcScl4k7",    (uint32_t)(data.dcScl_4k7    * 1000.0f));
  ret = nvm_setUInt32("dcSda2k2",    (uint32_t)(data.dcSda_2k2    * 1000.0f));
  ret = nvm_setUInt32("dcScl2k2",    (uint32_t)(data.dcScl_2k2    * 1000.0f));
  ret = nvm_setUInt32("dcSda1k",     (uint32_t)(data.dcSda_1k     * 1000.0f));
  ret = nvm_setUInt32("dcScl1k",     (uint32_t)(data.dcScl_1k     * 1000.0f));
  nvm_commit();
  nvm_close();
  return (ret == ESP_OK);
}

bool Memory::readFactoryCalis(calibrationData_t &data) {
  uint32_t v[24] = {0};
  nvm_open("factoryCalis", false);
  esp_err_t r = ESP_OK;
  if (nvm_getUInt32("vAdcSda10k",  &v[0])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcScl10k",  &v[1])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcSda4k7",  &v[2])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcScl4k7",  &v[3])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcSda2k2",  &v[4])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcScl2k2",  &v[5])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcSda1k",   &v[6])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("vAdcScl1k",   &v[7])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseSda10k", &v[8])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseScl10k", &v[9])  != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseSda4k7", &v[10]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseScl4k7", &v[11]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseSda2k2", &v[12]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseScl2k2", &v[13]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseSda1k",  &v[14]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("tRiseScl1k",  &v[15]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcSda10k",    &v[16]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcScl10k",    &v[17]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcSda4k7",    &v[18]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcScl4k7",    &v[19]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcSda2k2",    &v[20]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcScl2k2",    &v[21]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcSda1k",     &v[22]) != ESP_OK) { r = ESP_FAIL; }
  if (nvm_getUInt32("dcScl1k",     &v[23]) != ESP_OK) { r = ESP_FAIL; }
  nvm_close();
  if (r != ESP_OK) { return false; }
  data.vAdcSda_10k  = v[0]  / 1000.0f;  data.vAdcScl_10k  = v[1]  / 1000.0f;
  data.vAdcSda_4k7  = v[2]  / 1000.0f;  data.vAdcScl_4k7  = v[3]  / 1000.0f;
  data.vAdcSda_2k2  = v[4]  / 1000.0f;  data.vAdcScl_2k2  = v[5]  / 1000.0f;
  data.vAdcSda_1k   = v[6]  / 1000.0f;  data.vAdcScl_1k   = v[7]  / 1000.0f;
  data.tRiseSda_10k = v[8]  / 1000.0f;  data.tRiseScl_10k = v[9]  / 1000.0f;
  data.tRiseSda_4k7 = v[10] / 1000.0f;  data.tRiseScl_4k7 = v[11] / 1000.0f;
  data.tRiseSda_2k2 = v[12] / 1000.0f;  data.tRiseScl_2k2 = v[13] / 1000.0f;
  data.tRiseSda_1k  = v[14] / 1000.0f;  data.tRiseScl_1k  = v[15] / 1000.0f;
  data.dcSda_10k    = v[16] / 1000.0f;  data.dcScl_10k    = v[17] / 1000.0f;
  data.dcSda_4k7    = v[18] / 1000.0f;  data.dcScl_4k7    = v[19] / 1000.0f;
  data.dcSda_2k2    = v[20] / 1000.0f;  data.dcScl_2k2    = v[21] / 1000.0f;
  data.dcSda_1k     = v[22] / 1000.0f;  data.dcScl_1k     = v[23] / 1000.0f;
  return true;
}

bool Memory::factoryReset() {
  calibrationData_t factoryCaliData;
  if (!Memory::readFactoryCalis(factoryCaliData)) { return false; }
  /* reset settings */
  nvm_open("settings", true);
  nvm_clearAll();
  nvm_commit();
  nvm_close();
  Memory::initSettings();
  /* reset games */
  nvm_open("games", true);
  nvm_clearAll();
  nvm_commit();
  nvm_close();
  /* reset calibrations */
  Memory::storeAllCalibrations(factoryCaliData);
  return true;
}
