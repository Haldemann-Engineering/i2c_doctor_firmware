/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define FLASH_DURATION 2 // scans a new/lost device stays highlighted

/* Structures */
//...

/* Function prototypes */
static void drawCell(char c, uint8_t x, uint8_t y);

/* Global variables */
static const char *TAG = "CONT_SCAN";

/* Global functions */
void handleContinuousScan(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleContinuousScan()");
  bool prevFound[128] = {};
  bool curFound[128] = {};
  int8_t flashCtr[128] = {};
  uint32_t scanCtr = 0;
  uint8_t foundCtr = 0; // persisted across passes for footer during scan
  bool toggle = true;
  /* Layout — same grid as scan */
  const uint8_t X_START    = 32;
  const uint8_t Y_START    = 32;
  const uint8_t CHAR_WIDTH = 13;
  const uint8_t LINE_H     = 19;
  const uint8_t POP_UP_X   = 16;
  const uint8_t POP_UP_Y   = TFT::HEIGHT - 32;
  char charArray[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue);
  while (1) {
    /* Draw title and start frame */
    drawActionScreenTitle("CONT.  SCAN", I2C_SPEED_KHZ);
    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT);
    /* Header row */
    HAL::tft.stroke(COLOR_TEXT);
    for (uint8_t i = 0; i < 16; i++) { drawCell(charArray[i], X_START+CHAR_WIDTH*i, Y_START+LINE_H*0); }
    /* Row labels */
    char rowLabel[4] = {0};
    for (uint8_t row = 0; row <= 0x70; row += 16) {
      snprintf(rowLabel, 4, "%02X:", row);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(rowLabel, 2, Y_START+LINE_H*(row/16+1));
    }
    /* Footer with previous pass result (visible during scan) */
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
    uint8_t backW = HAL::tft.textWidth("BACK");
    char statusStr[20] = {0};
    snprintf(statusStr, 20, "Found: %u  #%lu", foundCtr, (unsigned long)(scanCtr + 1));
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText(statusStr, TFT::WIDTH/2, POP_UP_Y);
    /* Scan each address progressively */
    bool stopped = false;
    uint8_t newFoundCtr = 0;
    for (uint8_t row = 0; row <= 0x70 && !stopped; row += 16) {
      for (uint8_t col = 0; col < 16 && !stopped; col++) {
        uint8_t addr = row + col;
        if (addr < 0x03 || addr > 0x77) { continue; }
        uint8_t x = X_START + CHAR_WIDTH*col;
        uint8_t y = Y_START + LINE_H*(row/16 + 1);
        curFound[addr] = (i2c_probe(addr) == ESP_OK);
        if (curFound[addr]) {
          newFoundCtr++;
          HAL::tft.textFont(FONT_TEXT);
          HAL::tft.stroke(!prevFound[addr] || flashCtr[addr] > 0 ? COLOR_GOOD : COLOR_TEXT);
          drawCell('X', x, y);
        } else if (prevFound[addr] || flashCtr[addr] < 0) {
          HAL::tft.textFont(FONT_TEXT);
          HAL::tft.stroke(COLOR_BAD);
          drawCell('/', x, y);
        } else {
          HAL::tft.textFont(FONT_TEXT);
          HAL::tft.stroke(COLOR_TEXT_WEAK);
          drawCell('-', x+2, y);
        }
        HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+backW+1, POP_UP_Y+16+2);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+backW+1, POP_UP_Y+16+2+1);
        static uint32_t ms = HAL::millis();
        if (HAL::millis() - ms >= POPUP_DELAY) {
          toggle = !toggle;
          ms = HAL::millis();
        }
        HAL::tft.update();
        /* Check button after each address */
        buttonEvent_t buttonEvent;
        if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
          if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) { stopped = true; }
          if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) { stopped = true; }
        }
      }
    }
    HAL::tft.pop();
    if (stopped) { break; }
    /* Update flash counters */
    for (uint8_t addr = 0x03; addr <= 0x77; addr++) {
      if (curFound[addr] && !prevFound[addr] && scanCtr > 0) { flashCtr[addr] = FLASH_DURATION-1; }
      else if (!curFound[addr] && prevFound[addr]) { flashCtr[addr] = -(int8_t)(FLASH_DURATION)+1; }
      else if (flashCtr[addr] > 0) { flashCtr[addr]--; }
      else if (flashCtr[addr] < 0) { flashCtr[addr]++; }
    }
    /* Save current scan as previous */
    for (uint8_t i = 0; i < 128; i++) { prevFound[i] = curFound[i]; }
    foundCtr = newFoundCtr;
    scanCtr++;
    HAL::delay(100); // short delay to see all results
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void drawCell(char c, uint8_t x, uint8_t y) {
  char str[2] = {c, 0};
  HAL::tft.drawText(str, x, y);
}
