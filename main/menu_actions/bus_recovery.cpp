/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"
#include "i2c_diagnose.h"

/* Defines */
#define FAKE_RECOVERY_DELAY 500

/* Structures */
//...

/* Global variables */
static const char *TAG = "BUS_RECOVERY";

/* Global functions */
void handleBusRecovery(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleBusRecovery()");

  HAL::i2cEnable(1);

  float vddUsr = readVddUsr();
  float vSda, vScl;
  readI2cVoltage(&vSda, &vScl);
  float vMinPresent = V_MIN_PRESENT_VDD_PERCENT * vddUsr;

  drawActionScreenTitle("BUS  RECOVERY");

  HAL::tft.push();
  uint8_t X_START = 15;
  uint8_t Y_START = 36;
  uint8_t LINE_H = 28;
  uint8_t X_START_STATUS = 80;
  uint8_t lineNr = 1;
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("SDA :", X_START, Y_START+LINE_H*lineNr);
  bool sda = HAL::readGPIO(GPIO_I2C_SDA) && vSda >= vMinPresent;
  HAL::tft.textFont(FONT_TEXT_BIG);
  HAL::tft.stroke(sda ? COLOR_GOOD : COLOR_BAD);
  HAL::tft.drawText(sda ? "HIGH" : "LOW", X_START_STATUS, Y_START+LINE_H*lineNr-8);
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("SCL :", X_START, Y_START+LINE_H*lineNr);
  bool scl = HAL::readGPIO(GPIO_I2C_SCL) && vScl >= vMinPresent;
  HAL::tft.textFont(FONT_TEXT_BIG);
  HAL::tft.stroke(scl ? COLOR_GOOD : COLOR_BAD);
  HAL::tft.drawText(scl ? "HIGH" : "LOW", X_START_STATUS, Y_START+LINE_H*lineNr-8);
  //HAL::tft.update();

  lineNr = 4;
  HAL::tft.textFont(FONT_MENU);
  HAL::tft.stroke(COLOR_TEXT);
  if (sda && scl) {
    HAL::tft.drawText("No bus stuck detected", (TFT::WIDTH - HAL::tft.textWidth("No bus stuck detected"))/2, Y_START+LINE_H*lineNr);
  } else {
    HAL::tft.drawText("Bus stuck detected !", (TFT::WIDTH - HAL::tft.textWidth("Bus stuck detected !"))/2, Y_START+LINE_H*lineNr);
  }
  //HAL::tft.update();

  HAL::tft.pop();

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  buttonEvent_t buttonEvent;
  bool selection = !(sda && scl);
  bool hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(selection, "BACK", "RECOVER");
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
  if (!selection) {
    HAL::i2cEnable(0);
    return;
  }

  drawActionScreenTitle("RECOVER");

  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);

  X_START = 30;
  Y_START = 32;
  LINE_H = 30;
  X_START_STATUS = 140;
  lineNr = 1;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Sending 9 to 36 clock pulses", 8, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("+ STOP condition...", 8, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 4;
  int16_t y = Y_START+LINE_H*lineNr-LINE_H/2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Bus released", X_START, y);
  HAL::tft.update();
  /* attempt recovery */
  int8_t pulses = recoverI2CBus();
  HAL::delay(FAKE_RECOVERY_DELAY);
  sda = HAL::readGPIO(GPIO_I2C_SDA);
  scl = HAL::readGPIO(GPIO_I2C_SCL);
  char pulsesStr[30] = {0};
  if (pulses >= 0 && scl && sda) {
    ESP_LOGI(TAG, "Bus released: OK (after %d pulse%s)", pulses, (pulses > 1 ? "s" : ""));
    drawCheckMark(X_START_STATUS, y);
    snprintf(pulsesStr, 30, "( after %d pulse%s )", pulses, (pulses > 1 ? "s" : ""));
  } else {
    ESP_LOGE(TAG, "Bus released: ERROR ( NOT within %d pulses )", MAX_RECOVER_PULSES);
    drawCrossMark(X_START_STATUS, y);
    snprintf(pulsesStr, 30, "( NOT within %d pulses )", MAX_RECOVER_PULSES);
  }
  lineNr = 5;
  y = Y_START+LINE_H*lineNr-LINE_H/2;
  HAL::tft.drawText(pulsesStr, X_START+8, y-4);
  //HAL::tft.update();

  HAL::tft.pop();

  HAL::i2cEnable(0);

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
}
