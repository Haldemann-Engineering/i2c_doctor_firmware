/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"

/* Defines */
#define TOGGLE_LINE_TIME 100 // in ms

/* Structures */
//...

/* Function prototypes */
//static void setupMenu();

/* Global variables */
//static const char *TAG = "ACTION";

/* Global functions */
uint8_t check_mark_16x16[16*16] = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,24,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,24,24,24,0,
  0,0,0,0,0,0,0,0,0,0,0,24,24,24,24,24,
  0,0,0,0,0,0,0,0,0,0,24,24,24,24,24,24,
  0,0,24,0,0,0,0,0,0,24,24,24,24,24,24,0,
  0,24,24,24,0,0,0,0,24,24,24,24,24,24,0,0,
  24,24,24,24,24,0,0,24,24,24,24,24,24,0,0,0,
  24,24,24,24,24,24,24,24,24,24,24,24,0,0,0,0,
  0,24,24,24,24,24,24,24,24,24,24,0,0,0,0,0,
  0,0,24,24,24,24,24,24,24,24,0,0,0,0,0,0,
  0,0,0,24,24,24,24,24,24,0,0,0,0,0,0,0,
  0,0,0,0,24,24,24,24,0,0,0,0,0,0,0,0,
  0,0,0,0,0,24,24,0,0,0,0,0,0,0,0,0
};

void drawCheckMark(int16_t x, int16_t y) {
  HAL::tft.push();
  HAL::tft.translate(x,y);
  HAL::tft.drawSprite(check_mark_16x16,8,8,16,16,true);
  HAL::tft.pop();
}

uint8_t hazard_16x16[16*16] = {
  0,0,0,0,0,0,0,147,147,0,0,0,0,0,0,0,
  0,0,0,0,0,0,147,147,147,147,0,0,0,0,0,0,
  0,0,0,0,0,0,147,1,1,147,0,0,0,0,0,0,
  0,0,0,0,0,147,1,147,147,1,147,0,0,0,0,0,
  0,0,0,0,0,147,1,147,147,1,147,0,0,0,0,0,
  0,0,0,0,147,1,147,147,147,147,1,147,0,0,0,0,
  0,0,0,0,147,1,147,1,1,147,1,147,0,0,0,0,
  0,0,0,147,1,147,147,1,1,147,147,1,147,0,0,0,
  0,0,0,147,1,147,147,1,1,147,147,1,147,0,0,0,
  0,0,147,1,147,147,147,1,1,147,147,147,1,147,0,0,
  0,0,147,1,147,147,147,147,147,147,147,147,1,147,0,0,
  0,147,1,147,147,147,147,1,1,147,147,147,147,1,147,0,
  0,147,1,147,147,147,147,1,1,147,147,147,147,1,147,0,
  147,1,147,147,147,147,147,147,147,147,147,147,147,147,1,147,
  147,1,1,1,1,1,1,1,1,1,1,1,1,1,1,147,
  0,147,147,147,147,147,147,147,147,147,147,147,147,147,147,0
};

void drawHazard(int16_t x, int16_t y) {
  HAL::tft.push();
  HAL::tft.translate(x,y);
  HAL::tft.drawSprite(hazard_16x16,8,8,16,16,true);
  HAL::tft.pop();
}

uint8_t cross_mark_16x16[16*16] = {
  0,160,160,160,160,0,0,0,0,0,0,160,160,160,160,0,
  0,160,160,160,160,0,0,0,0,0,0,160,160,160,160,0,
  0,0,160,160,160,160,0,0,0,0,160,160,160,160,0,0,
  0,0,160,160,160,160,0,0,0,0,160,160,160,160,0,0,
  0,0,0,160,160,160,160,0,0,160,160,160,160,0,0,0,
  0,0,0,160,160,160,160,160,160,160,160,160,160,0,0,0,
  0,0,0,0,160,160,160,160,160,160,160,160,0,0,0,0,
  0,0,0,0,0,160,160,160,160,160,160,0,0,0,0,0,
  0,0,0,0,0,160,160,160,160,160,160,0,0,0,0,0,
  0,0,0,0,160,160,160,160,160,160,160,160,0,0,0,0,
  0,0,0,160,160,160,160,160,160,160,160,160,160,0,0,0,
  0,0,0,160,160,160,160,0,0,160,160,160,160,0,0,0,
  0,0,160,160,160,160,0,0,0,0,160,160,160,160,0,0,
  0,0,160,160,160,160,0,0,0,0,160,160,160,160,0,0,
  0,160,160,160,160,0,0,0,0,0,0,160,160,160,160,0,
  0,160,160,160,160,0,0,0,0,0,0,160,160,160,160,0
};

void drawCrossMark(int16_t x, int16_t y) {
  HAL::tft.push();
  HAL::tft.translate(x,y);
  HAL::tft.drawSprite(cross_mark_16x16,8,8,16,16,true);
  HAL::tft.pop();
}

void drawActionScreenTitle(const char *title, uint16_t speed) {
  HAL::tft.push(true);
  HAL::tft.clear();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_TITLE);
  uint16_t titleWidth = HAL::tft.textWidth(title);
  uint8_t yOffset = 4;
  HAL::tft.drawText(title, (TFT::WIDTH - titleWidth)/2, yOffset);
  HAL::tft.drawLine(TFT::WIDTH/2-titleWidth/2-2, yOffset+16+2, TFT::WIDTH/2+titleWidth/2+2, yOffset+16+2);
  if (speed > 0) {
    HAL::tft.textFont(FONT_TEXT_SMALL);
    char speedStr[10] = {0};
    if (speed >= 1000) {
      snprintf(speedStr, 10, "%u MHz", speed/1000);
    } else {
      snprintf(speedStr, 10, "%u kHz", speed);
    }
    HAL::tft.drawText(speedStr, yOffset+2, yOffset+2);
  }
  if (global_faultsInjectedCtr > 0) { drawHazard(TFT::WIDTH-20, yOffset+2); }
  HAL::tft.pop();
}

void clearSelectionPopUp(bool clearChoice1, bool clearChoice2) {
  static const uint16_t POP_UP_X = 0;
  static const uint16_t POP_UP_Y = (TFT::HEIGHT - 32);
  static uint16_t POP_UP_WIDTH = (TFT::WIDTH - 2*POP_UP_X);
  static uint16_t POP_UP_HEIGHT = (TFT::HEIGHT - POP_UP_Y);
  HAL::tft.push();
  HAL::tft.fill(0,0,0);
  HAL::tft.noStroke();
  if (clearChoice1 && !clearChoice2) {
    HAL::tft.drawRectangle(0, POP_UP_Y, POP_UP_WIDTH/3, POP_UP_HEIGHT);
  } else if (!clearChoice1 && clearChoice2) {
    HAL::tft.drawRectangle(TFT::WIDTH-0-POP_UP_WIDTH/3, POP_UP_Y, POP_UP_WIDTH/3, POP_UP_HEIGHT);
  } else {
    HAL::tft.drawRectangle(0, POP_UP_Y, POP_UP_WIDTH, POP_UP_HEIGHT);
  }
  HAL::tft.pop();
}

void drawSelectionPopUp(uint8_t selection, const char *choice1, const char *choice2) {
  static const uint16_t POP_UP_X = 16;
  static const uint16_t POP_UP_Y = (TFT::HEIGHT - 32);
  static bool toggleSelectPopUp = true;
  clearSelectionPopUp(strlen(choice1), strlen(choice2));
  HAL::tft.push();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_MENU);
  if (strlen(choice1)) {
    HAL::tft.drawText(choice1, POP_UP_X, POP_UP_Y);
  }
  if (strlen(choice2)) {
    HAL::tft.drawText(choice2, TFT::WIDTH-POP_UP_X-HAL::tft.textWidth(choice2), POP_UP_Y);
  }
  // underline selection
  uint8_t yLine = POP_UP_Y + 16;
  uint8_t x_start_1 = POP_UP_X;
  uint8_t x_end_1 = x_start_1 + HAL::tft.textWidth(choice1);
  uint8_t x_start_2 = TFT::WIDTH - POP_UP_X - HAL::tft.textWidth(choice2);
  uint8_t x_end_2 = x_start_2 + HAL::tft.textWidth(choice2);
  // first clear both lines
  HAL::tft.stroke(0,0,0);
  HAL::tft.drawLine(x_start_1-2, yLine+2, x_end_1+2, yLine+2);
  HAL::tft.drawLine(x_start_1-2, yLine+2+1, x_end_1+2, yLine+2+1);
  HAL::tft.drawLine(x_start_2-2, yLine+2, x_end_2+2, yLine+2);
  HAL::tft.drawLine(x_start_2-2, yLine+2+1, x_end_2+2, yLine+2+1);
  // draw selected line
  if (toggleSelectPopUp) { HAL::tft.stroke(COLOR_CURSOR); }
  else { HAL::tft.stroke(0,0,0); }
  if (selection == 0) {
    HAL::tft.drawLine(x_start_1-2, yLine+2, x_end_1+2, yLine+2);
    HAL::tft.drawLine(x_start_1-2, yLine+2+1, x_end_1+2, yLine+2+1);
  } else {
    HAL::tft.drawLine(x_start_2-2, yLine+2, x_end_2+2, yLine+2);
    HAL::tft.drawLine(x_start_2-2, yLine+2+1, x_end_2+2, yLine+2+1);
  }
  static uint32_t lastToggleLineTime = 0;
  if (HAL::millis() - lastToggleLineTime >= TOGGLE_LINE_TIME) {
    toggleSelectPopUp = !toggleSelectPopUp;
    lastToggleLineTime = HAL::millis();
  }
  HAL::tft.pop();
}

void updateInjectedFaultValue(int16_t *faultValuePtr, int16_t value, bool isTaskFault) {
  int16_t newValue = (value < 0) ? 0 : value;
  int16_t prevValue = *faultValuePtr;
  if (prevValue == 0 && newValue > 0) {
    global_faultsInjectedCtr++;
    if (isTaskFault) { global_faultTaskFaultsInjectedCtr++; }
  } else if (prevValue > 0 && newValue == 0) {
    if (global_faultsInjectedCtr > 0) { global_faultsInjectedCtr--; }
    if (isTaskFault && global_faultTaskFaultsInjectedCtr > 0) { global_faultTaskFaultsInjectedCtr--; }
  }
  *faultValuePtr = newValue;
}

/* Static functions */
// static void ...
