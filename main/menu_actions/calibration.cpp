/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"
#include "i2c_diagnose.h"

/* Defines */
#define V_MIN_VALID      0.9f    // in V
#define V_MAX_VALID      3.6f    // in V
#define V_ADC_MAX_DIFF   0.2f    // in V, max allowed SDA/SCL difference (same VDD)
#define T_RISE_MIN_VALID 20.0f   // in ns, below this is likely a measurement artifact
#define T_RISE_MAX_VALID 8000.0f // in ns, above this suggests missing/shorted pullup
#define MAX_ERROR_MSGS   4       // max errors per step (vAdc + tRise + deltaC + ordering)

/* Structures */
//...

/* Function prototypes */
//...

/* Global variables */
static const char *TAG = "CALIBRATION";

/* Helper macro: record error string and increment counter */
#define CALI_ERROR(msgs, ctr, str) do { if ((ctr) < MAX_ERROR_MSGS) { snprintf((msgs)[(ctr)], 20, (str)); } (ctr)++; } while(0)

/* Global functions */
void handleCalibration(QueueHandle_t buttonEventQueue, bool isFirst) {
  ESP_LOGI(TAG, "handleCalibration()");

  uint8_t X_START  = 15;
  uint8_t Y_START  = 36;
  uint8_t LINE_H   = 28;
  uint8_t lineNr   = 0;
  uint8_t errorCtr = 0;
  char errorMsgs[MAX_ERROR_MSGS][20] = {};
  buttonEvent_t buttonEvent;
  bool selection   = false;
  bool hasSelected = false;
  float vddUsr     = 0.0f;
  calibrationData_t caliData = {};

  drawActionScreenTitle("CALIBRATION");

  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);

  lineNr = 0;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("1. Disconnect all periphery", X_START, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 1;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("2. Disable all pullups", X_START, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("3. Enable VDD 3V (ON)", X_START, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  HAL::tft.pop();

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  selection = isFirst; // default is BACK or NEXT if isFirst
  hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(selection, "BACK", "NEXT");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        selection = !selection;
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }

  /* when BACK selected -> return */
  if (!selection) { return; }

  /* Measure vddUsr */
  vddUsr = readVddUsr();
  ESP_LOGW(TAG, "vddUsr = %.2f V", vddUsr);
  if (!(vddUsr > VDD_USR_MIN && vddUsr < VDD_USR_MAX)) {
    ESP_LOGE(TAG, "vddUsr sanity check failed! vddUsr=%.2f", vddUsr);
    CALI_ERROR(errorMsgs, errorCtr, "vddUsr");
  }

  /* Normalize sanity check defines */
  float vMinValid = V_MIN_VALID/vddUsr;
  float vMaxValid = V_MAX_VALID/vddUsr;
  float vAdcMaxDiff = V_ADC_MAX_DIFF/vddUsr;

  /* ---------------- 10k */
  if (errorCtr == 0) {
    drawActionScreenTitle("CALIBRATION");

    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT);

    lineNr = 0;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("4. Enable 10k pullup on SDA", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("5. Enable 10k pullup on SCL", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("6. Click NEXT when ready", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    HAL::tft.pop();

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "NEXT");
      HAL::tft.update();
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          selection = !selection;
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          hasSelected = true;
        }
      }
    }

    /* when BACK selected -> return */
    if (!selection) { return; }

    /* measure 10k calibration points */
    /* vAdc */
    HAL::adcEnable(1);
    HAL::delay(100);
    caliData.vAdcSda_10k = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100) / vddUsr; // normalize by dividing by vddUsr!
    caliData.vAdcScl_10k = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100) / vddUsr;
    ESP_LOGW(TAG, "vAdcSda = %.2f V", caliData.vAdcSda_10k);
    ESP_LOGW(TAG, "vAdcScl = %.2f V", caliData.vAdcScl_10k);
    if (!(caliData.vAdcSda_10k > vMinValid && caliData.vAdcSda_10k < vMaxValid && caliData.vAdcScl_10k > vMinValid && caliData.vAdcScl_10k < vMaxValid && (caliData.vAdcSda_10k-caliData.vAdcScl_10k < vAdcMaxDiff) && (caliData.vAdcScl_10k-caliData.vAdcSda_10k < vAdcMaxDiff))) {
      ESP_LOGE(TAG, "vAdcI2c_10k sanity check failed! sda=%.2f scl=%.2f", caliData.vAdcSda_10k, caliData.vAdcScl_10k);
      CALI_ERROR(errorMsgs, errorCtr, "vAdc 10k");
    }
    HAL::adcEnable(0);
    /* tRise */
    HAL::tRiseEnable(1);
    HAL::delay(10);
    caliData.tRiseSda_10k = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.tRiseScl_10k = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "tRiseSda = %.2f ns", caliData.tRiseSda_10k);
    ESP_LOGW(TAG, "tRiseScl = %.2f ns", caliData.tRiseScl_10k);
    if (!(caliData.tRiseSda_10k > T_RISE_MIN_VALID && caliData.tRiseSda_10k < T_RISE_MAX_VALID && caliData.tRiseScl_10k > T_RISE_MIN_VALID && caliData.tRiseScl_10k < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "tRiseI2c_10k sanity check failed! sda=%.2f scl=%.2f", caliData.tRiseSda_10k, caliData.tRiseScl_10k);
      CALI_ERROR(errorMsgs, errorCtr, "tRise 10k");
    }
    /* tRiseDeltaC */
    caliData.dcSda_10k = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.dcScl_10k = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "dcSda10k = %.2f ns", caliData.dcSda_10k);
    ESP_LOGW(TAG, "dcScl10k = %.2f ns", caliData.dcScl_10k);
    if (!(caliData.dcSda_10k > T_RISE_MIN_VALID && caliData.dcScl_10k > T_RISE_MIN_VALID && caliData.dcSda_10k < T_RISE_MAX_VALID && caliData.dcScl_10k < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "deltaCI2c_10k sanity check failed! sda=%.2f scl=%.2f", caliData.dcSda_10k, caliData.dcScl_10k);
      CALI_ERROR(errorMsgs, errorCtr, "deltaC 10k");
    }
    HAL::tRiseEnable(0);
  }

  /* ---------------- 4.7k */
  if (errorCtr == 0) {
    drawActionScreenTitle("CALIBRATION");

    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT);

    lineNr = 0;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("7. Disable all pullups", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("8. Enable 4.7k pullup on SDA", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("9. Enable 4.7k pullup on SCL", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("10. Click NEXT when ready", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    HAL::tft.pop();

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "NEXT");
      HAL::tft.update();
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          selection = !selection;
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          hasSelected = true;
        }
      }
    }

    /* when BACK selected -> return */
    if (!selection) { return; }

    /* measure 4.7k calibration points */
    /* vAdc */
    HAL::adcEnable(1);
    HAL::delay(100);
    caliData.vAdcSda_4k7 = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100) / vddUsr;
    caliData.vAdcScl_4k7 = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100) / vddUsr;
    ESP_LOGW(TAG, "vAdcSda = %.2f V", caliData.vAdcSda_4k7);
    ESP_LOGW(TAG, "vAdcScl = %.2f V", caliData.vAdcScl_4k7);
    if (!(caliData.vAdcSda_4k7 > vMinValid && caliData.vAdcSda_4k7 < vMaxValid && caliData.vAdcScl_4k7 > vMinValid && caliData.vAdcScl_4k7 < vMaxValid && (caliData.vAdcSda_4k7-caliData.vAdcScl_4k7 < vAdcMaxDiff) && (caliData.vAdcScl_4k7-caliData.vAdcSda_4k7 < vAdcMaxDiff))) {
      ESP_LOGE(TAG, "vAdcI2c_4k7 sanity check failed! sda=%.2f scl=%.2f", caliData.vAdcSda_4k7, caliData.vAdcScl_4k7);
      CALI_ERROR(errorMsgs, errorCtr, "vAdc 4k7");
    }
    HAL::adcEnable(0);
    /* tRise */
    HAL::tRiseEnable(1);
    HAL::delay(10);
    caliData.tRiseSda_4k7 = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.tRiseScl_4k7 = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "tRiseSda = %.2f ns", caliData.tRiseSda_4k7);
    ESP_LOGW(TAG, "tRiseScl = %.2f ns", caliData.tRiseScl_4k7);
    if (!(caliData.tRiseSda_4k7 > T_RISE_MIN_VALID && caliData.tRiseSda_4k7 < T_RISE_MAX_VALID && caliData.tRiseScl_4k7 > T_RISE_MIN_VALID && caliData.tRiseScl_4k7 < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "tRiseI2c_4k7 sanity check failed! sda=%.2f scl=%.2f", caliData.tRiseSda_4k7, caliData.tRiseScl_4k7);
      CALI_ERROR(errorMsgs, errorCtr, "tRise 4k7");
    }
    caliData.dcSda_4k7 = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.dcScl_4k7 = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "dcSda4k7 = %.2f ns", caliData.dcSda_4k7);
    ESP_LOGW(TAG, "dcScl4k7 = %.2f ns", caliData.dcScl_4k7);
    if (!(caliData.dcSda_4k7 > T_RISE_MIN_VALID && caliData.dcScl_4k7 > T_RISE_MIN_VALID && caliData.dcSda_4k7 < T_RISE_MAX_VALID && caliData.dcScl_4k7 < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "deltaCI2c_4k7 sanity check failed! sda=%.2f scl=%.2f", caliData.dcSda_4k7, caliData.dcScl_4k7);
      CALI_ERROR(errorMsgs, errorCtr, "deltaC 4k7");
    }
    HAL::tRiseEnable(0);
  }

  /* ---------------- 2.2k */
  if (errorCtr == 0) {
    drawActionScreenTitle("CALIBRATION");

    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT);

    lineNr = 0;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("11. Disable all pullups", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("12. Enable 2.2k pullup on SDA", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("13. Enable 2.2k pullup on SCL", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("14. Click NEXT when ready", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    HAL::tft.pop();

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "NEXT");
      HAL::tft.update();
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          selection = !selection;
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          hasSelected = true;
        }
      }
    }

    /* when BACK selected -> return */
    if (!selection) { return; }

    /* measure 2.2k calibration points */
    /* vAdc */
    HAL::adcEnable(1);
    HAL::delay(100);
    caliData.vAdcSda_2k2 = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100) / vddUsr;
    caliData.vAdcScl_2k2 = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100) / vddUsr;
    ESP_LOGW(TAG, "vAdcSda = %.2f V", caliData.vAdcSda_2k2);
    ESP_LOGW(TAG, "vAdcScl = %.2f V", caliData.vAdcScl_2k2);
    if (!(caliData.vAdcSda_2k2 > vMinValid && caliData.vAdcSda_2k2 < vMaxValid && caliData.vAdcScl_2k2 > vMinValid && caliData.vAdcScl_2k2 < vMaxValid && (caliData.vAdcSda_2k2-caliData.vAdcScl_2k2 < vAdcMaxDiff) && (caliData.vAdcScl_2k2-caliData.vAdcSda_2k2 < vAdcMaxDiff))) {
      ESP_LOGE(TAG, "vAdcI2c_2k2 sanity check failed! sda=%.2f scl=%.2f", caliData.vAdcSda_2k2, caliData.vAdcScl_2k2);
      CALI_ERROR(errorMsgs, errorCtr, "vAdc 2k2");
    }
    HAL::adcEnable(0);
    /* tRise */
    HAL::tRiseEnable(1);
    HAL::delay(10);
    caliData.tRiseSda_2k2 = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.tRiseScl_2k2 = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "tRiseSda = %.2f ns", caliData.tRiseSda_2k2);
    ESP_LOGW(TAG, "tRiseScl = %.2f ns", caliData.tRiseScl_2k2);
    if (!(caliData.tRiseSda_2k2 > T_RISE_MIN_VALID && caliData.tRiseSda_2k2 < T_RISE_MAX_VALID && caliData.tRiseScl_2k2 > T_RISE_MIN_VALID && caliData.tRiseScl_2k2 < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "tRiseI2c_2k2 sanity check failed! sda=%.2f scl=%.2f", caliData.tRiseSda_2k2, caliData.tRiseScl_2k2);
      CALI_ERROR(errorMsgs, errorCtr, "tRise 2k2");
    }
    caliData.dcSda_2k2 = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.dcScl_2k2 = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "dcSda2k2 = %.2f ns", caliData.dcSda_2k2);
    ESP_LOGW(TAG, "dcScl2k2 = %.2f ns", caliData.dcScl_2k2);
    if (!(caliData.dcSda_2k2 > T_RISE_MIN_VALID && caliData.dcScl_2k2 > T_RISE_MIN_VALID && caliData.dcSda_2k2 < T_RISE_MAX_VALID && caliData.dcScl_2k2 < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "deltaCI2c_2k2 sanity check failed! sda=%.2f scl=%.2f", caliData.dcSda_2k2, caliData.dcScl_2k2);
      CALI_ERROR(errorMsgs, errorCtr, "deltaC 2k2");
    }
    HAL::tRiseEnable(0);
  }

  /* ---------------- 1k */
  if (errorCtr == 0) {
    drawActionScreenTitle("CALIBRATION");

    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT);

    lineNr = 0;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("15. Disable all pullups", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("16. Enable 1k pullup on SDA", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("17. Enable 1k pullup on SCL", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("18. Click NEXT when ready", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    HAL::tft.pop();

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "NEXT");
      HAL::tft.update();
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          selection = !selection;
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          hasSelected = true;
        }
      }
    }

    /* when BACK selected -> return */
    if (!selection) { return; }

    /* measure 1k calibration points */
    /* vAdc */
    HAL::adcEnable(1);
    HAL::delay(100);
    caliData.vAdcSda_1k = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100) / vddUsr;
    caliData.vAdcScl_1k = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100) / vddUsr;
    ESP_LOGW(TAG, "vAdcSda = %.2f V", caliData.vAdcSda_1k);
    ESP_LOGW(TAG, "vAdcScl = %.2f V", caliData.vAdcScl_1k);
    if (!(caliData.vAdcSda_1k > vMinValid && caliData.vAdcSda_1k < vMaxValid && caliData.vAdcScl_1k > vMinValid && caliData.vAdcScl_1k < vMaxValid && (caliData.vAdcSda_1k-caliData.vAdcScl_1k < vAdcMaxDiff) && (caliData.vAdcScl_1k-caliData.vAdcSda_1k < vAdcMaxDiff))) {
      ESP_LOGE(TAG, "vAdcI2c_1k sanity check failed! sda=%.2f scl=%.2f", caliData.vAdcSda_1k, caliData.vAdcScl_1k);
      CALI_ERROR(errorMsgs, errorCtr, "vAdc 1k");
    }
    HAL::adcEnable(0);
    /* tRise */
    HAL::tRiseEnable(1);
    HAL::delay(10);
    caliData.tRiseSda_1k = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.tRiseScl_1k = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "tRiseSda = %.2f ns", caliData.tRiseSda_1k);
    ESP_LOGW(TAG, "tRiseScl = %.2f ns", caliData.tRiseScl_1k);
    if (!(caliData.tRiseSda_1k > T_RISE_MIN_VALID && caliData.tRiseSda_1k < T_RISE_MAX_VALID && caliData.tRiseScl_1k > T_RISE_MIN_VALID && caliData.tRiseScl_1k < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "tRiseI2c_1k sanity check failed! sda=%.2f scl=%.2f", caliData.tRiseSda_1k, caliData.tRiseScl_1k);
      CALI_ERROR(errorMsgs, errorCtr, "tRise 1k");
    }
    caliData.dcSda_1k = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SDA);
    caliData.dcScl_1k = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "dcSda1k = %.2f ns", caliData.dcSda_1k);
    ESP_LOGW(TAG, "dcScl1k = %.2f ns", caliData.dcScl_1k);
    if (!(caliData.dcSda_1k > T_RISE_MIN_VALID && caliData.dcScl_1k > T_RISE_MIN_VALID && caliData.dcSda_1k < T_RISE_MAX_VALID && caliData.dcScl_1k < T_RISE_MAX_VALID)) {
      ESP_LOGE(TAG, "deltaCI2c_1k sanity check failed! sda=%.2f scl=%.2f", caliData.dcSda_1k, caliData.dcScl_1k);
      CALI_ERROR(errorMsgs, errorCtr, "deltaC 1k");
    }
    HAL::tRiseEnable(0);
  }

  /* tRise ordering check: smaller R must yield smaller tRise */
  if (errorCtr == 0) {
    if (caliData.tRiseSda_1k >= caliData.tRiseSda_2k2 || caliData.tRiseSda_2k2 >= caliData.tRiseSda_4k7 || caliData.tRiseSda_4k7 >= caliData.tRiseSda_10k || caliData.tRiseScl_1k >= caliData.tRiseScl_2k2 || caliData.tRiseScl_2k2 >= caliData.tRiseScl_4k7 || caliData.tRiseScl_4k7 >= caliData.tRiseScl_10k) {
      ESP_LOGE(TAG, "tRise ordering check failed! sda: 1k=%.1f 2k2=%.1f 4k7=%.1f 10k=%.1f", caliData.tRiseSda_1k, caliData.tRiseSda_2k2, caliData.tRiseSda_4k7, caliData.tRiseSda_10k);
      ESP_LOGE(TAG, "tRise ordering check failed! scl: 1k=%.1f 2k2=%.1f 4k7=%.1f 10k=%.1f", caliData.tRiseScl_1k, caliData.tRiseScl_2k2, caliData.tRiseScl_4k7, caliData.tRiseScl_10k);
      CALI_ERROR(errorMsgs, errorCtr, "tRise ordering");
    }
  }
  if (errorCtr == 0) {
    Memory::storeAllCalibrations(caliData);
    if (isFirst) { Memory::storeFactoryCalis(caliData); }
  }

  /* ---------------- finish */
  drawActionScreenTitle("CALIBRATION");

  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);

  lineNr = 0;
  if (errorCtr == 0) {
    HAL::tft.stroke(COLOR_GOOD);
    HAL::tft.drawText("19. Calibration OK", X_START, Y_START+LINE_H*lineNr);
  } else {
    HAL::tft.stroke(COLOR_BAD);
    HAL::tft.drawText("19. Calibration FAILED:", X_START, Y_START+LINE_H*lineNr);
    for (uint8_t i = 0; i < errorCtr && i < MAX_ERROR_MSGS; i++) {
      lineNr++;
      HAL::tft.drawText(errorMsgs[i], X_START+8, Y_START+LINE_H*lineNr);
    }
  }
  //HAL::tft.update();

  HAL::tft.pop();

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }

  /* handle isFirst */
  if (isFirst) {
    if (errorCtr == 0) {
      Memory::storeFirstCalibration(true);
    } else {
      HAL::restart();
    }
  }
}
