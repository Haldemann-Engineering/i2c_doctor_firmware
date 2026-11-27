/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  4   // addrH, addrL, START, BACK
#define SCOUT_N_READS         100 // reads per speed level
#define SCOUT_N_ERR_WARN      5   // warn when error reads > 0 but <= x
#define F_CNT                 6   // number of different frequencies

/* Structures */
//...

/* Function prototypes */
static void printSpeedScoutResults(uint8_t addr7bit, int8_t *results, const char **labels);

/* Global variables */
static const char *TAG = "SPEED_SCOUT";

/* Global functions */
void handleSpeedScout(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleSpeedScout()");
  /* phase: 0=input, 1=running/result */
  uint8_t phase = 0;
  /* Input screen state */
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  /* Scout state */
  static const uint32_t SCOUT_SPEEDS[F_CNT] = {10000, 50000, 100000, 200000, 400000, 1000000};
  static const char *SCOUT_LABELS[F_CNT]    = {"10kHz", "50kHz", "100kHz", "200kHz", "400kHz", "1MHz"};
  /* results: -1=pending, 0=good, 1=warn, 2=fail */
  int8_t results[F_CNT] = {-1, -1, -1, -1, -1, -1};
  int8_t testIdx = 0;
  bool testDone = false;
  /* Layout */
  uint8_t POP_UP_X = 16;
  uint8_t POP_UP_Y = TFT::HEIGHT - 32;
  xQueueReset(buttonEventQueue);
  while (1) {
    if (phase == 0) {
      /* === Input screen === */
      drawActionScreenTitle("SPEED  SCOUT");
      uint8_t X_START = 15;
      uint8_t Y_START = 36;
      uint8_t LINE_H = 28;
      /* Addr row */
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("Addr :", X_START, Y_START+LINE_H*1);
      HAL::tft.textFont(FONT_TEXT_BIG);
      uint8_t y_addr = Y_START+LINE_H*1-8;
      uint8_t addrNibbleHx = X_START+HAL::tft.textWidth("Addr :  0x");
      uint8_t addrNibbleLx = X_START+HAL::tft.textWidth("Addr :  0xC");
      uint8_t addrNibbleHw = HAL::tft.textWidth(addrNibbleHText);
      uint8_t addrNibbleLw = HAL::tft.textWidth(addrNibbleLText);
      HAL::tft.stroke(COLOR_INPUT);
      HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Addr :  "), y_addr);
      HAL::tft.drawText(addrNibbleHText, addrNibbleHx, y_addr);
      HAL::tft.drawText(addrNibbleLText, addrNibbleLx, y_addr);
      if (hasSelected) {
        if (selection == 0) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(addrNibbleHText, addrNibbleHx, y_addr); }
        if (selection == 1) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(addrNibbleLText, addrNibbleLx, y_addr); }
      } else {
        if (toggle && selection == 0) {
          HAL::tft.stroke(COLOR_CURSOR);
          HAL::tft.drawLine(addrNibbleHx-1, y_addr+24+2, addrNibbleHx+addrNibbleHw+1, y_addr+24+2);
          HAL::tft.drawLine(addrNibbleHx-1, y_addr+24+2+1, addrNibbleHx+addrNibbleHw+1, y_addr+24+2+1);
        }
        if (toggle && selection == 1) {
          HAL::tft.stroke(COLOR_CURSOR);
          HAL::tft.drawLine(addrNibbleLx-1, y_addr+24+2, addrNibbleLx+addrNibbleLw+1, y_addr+24+2);
          HAL::tft.drawLine(addrNibbleLx-1, y_addr+24+2+1, addrNibbleLx+addrNibbleLw+1, y_addr+24+2+1);
        }
      }
      /* START button */
      HAL::tft.textFont(FONT_MENU);
      uint8_t startTextW = HAL::tft.textWidth("START");
      uint8_t startBtnW = startTextW + 16;
      uint8_t startBtnH = 24;
      uint8_t startBtnX = TFT::WIDTH/2 - startBtnW/2;
      uint8_t startBtnY = Y_START+LINE_H*4 - 2;
      uint8_t startTextX = TFT::WIDTH/2 - startTextW/2;
      uint8_t startTextY = Y_START+LINE_H*4;
      uint16_t startBorderColor = (selection == 2) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
      HAL::tft.fill(0, 0, 0);
      HAL::tft.stroke(startBorderColor);
      HAL::tft.drawRectangle(startBtnX, startBtnY, startBtnW, startBtnH);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("START", startTextX, startTextY);
      /* BACK at bottom left */
      HAL::tft.fill(0, 0, 0);
      HAL::tft.noStroke();
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
      uint8_t backW = HAL::tft.textWidth("BACK");
      if (toggle && selection == 3) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+backW+1, POP_UP_Y+16+2);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+backW+1, POP_UP_Y+16+2+1);
      }
      toggle = !toggle;
      HAL::tft.pop();
      HAL::tft.update();
      /* Button handling */
      buttonEvent_t buttonEvent;
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          if (hasSelected) {
            if (selection == 0) {
              if (buttonEvent.id == BUTTON_UP) { addrNibbles.hPos++; if (addrNibbles.hPos >= 8) { addrNibbles.hPos = 0; } }
              else { addrNibbles.hPos--; if (addrNibbles.hPos < 0) { addrNibbles.hPos = 7; } }
              addrNibbleHText[0] = nibbleToHexChar(addrNibbles.hPos);
              global_addrNibbles.hPos = addrNibbles.hPos;
            }
            if (selection == 1) {
              if (buttonEvent.id == BUTTON_UP) { addrNibbles.lPos++; if (addrNibbles.lPos >= 16) { addrNibbles.lPos = 0; } }
              else { addrNibbles.lPos--; if (addrNibbles.lPos < 0) { addrNibbles.lPos = 15; } }
              addrNibbleLText[0] = nibbleToHexChar(addrNibbles.lPos);
              global_addrNibbles.lPos = addrNibbles.lPos;
            }
          } else {
            if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
            else { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; } }
          }
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          if (selection == 3) { break; } // BACK = exit
          else if (selection == 2) {
            /* START: reset results and switch to testing phase */
            for (uint8_t i = 0; i < F_CNT; i++) { results[i] = -1; }
            testIdx = 0;
            testDone = false;
            HAL::i2cEnable(1);
            HAL::delay(1);
            xQueueReset(buttonEventQueue);
            phase = 1;
          } else {
            hasSelected = !hasSelected;
            if (!hasSelected) { selection++; } // auto jump to next selection
          }
        }
        if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
          if (selection != 2) { break; } // long press = exit (except START)
        }
      }
    } else {
      /* === Running / Result screen === */
      uint8_t addr7bit = nibblesToByte(addrNibbles);
      uint8_t X_START = 15;
      uint8_t Y_START = 36;
      uint8_t LINE_H = 24;
      uint8_t STATUS_X = X_START + 90;
      /* Draw all speed rows with current results */
      drawActionScreenTitle("SPEED  SCOUT");
      HAL::tft.textFont(FONT_MENU);
      for (uint8_t i = 0; i < F_CNT; i++) {
        uint8_t y = Y_START + LINE_H*i;
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText(SCOUT_LABELS[i], X_START, y);
        if (results[i] == 0) {
          HAL::tft.stroke(COLOR_GOOD);
          drawCheckMark(STATUS_X, y);
        } else if (results[i] == 1) {
          HAL::tft.stroke(COLOR_WARN);
          drawHazard(STATUS_X, y);
        } else if (results[i] == 2) {
          HAL::tft.stroke(COLOR_BAD);
          drawCrossMark(STATUS_X, y);
        } else if (i == testIdx && !testDone) {
          HAL::tft.stroke(COLOR_TEXT);
          HAL::tft.drawText("...", STATUS_X, y);
        }
      }
      /* Max speed line (when done) */
      if (testDone) {
        int8_t maxIdx = -1;
        for (int8_t i = F_CNT-1; i >= 0; i--) {
          if (results[i] >= 0 && results[i] <= 1) { maxIdx = i; break; }
        }
        char maxStr[20] = {0};
        if (maxIdx >= 0) { snprintf(maxStr, 20, "Max: %s", SCOUT_LABELS[maxIdx]); }
        else { snprintf(maxStr, 20, "Max: none"); }
        HAL::tft.stroke(maxIdx >= 0 ? COLOR_GOOD : COLOR_BAD);
        HAL::tft.drawText(maxStr, X_START, Y_START + LINE_H*F_CNT);
        /* BACK popup */
        HAL::tft.pop();
        drawSelectionPopUp(false, "BACK", "");
        HAL::tft.update();
        /* Wait for BACK */
        buttonEvent_t buttonEvent;
        if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
          if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
            HAL::i2cEnable(0);
            hasSelected = false;
            selection = 2; // pre-select START
            phase = 0;
          }
          if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
            HAL::i2cEnable(0);
            break;
          }
        }
      } else {
        /* STOP label */
        HAL::tft.fill(0, 0, 0);
        HAL::tft.noStroke();
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText("STOP", POP_UP_X, POP_UP_Y);
        uint8_t stopW = HAL::tft.textWidth("STOP");
        if (toggle) {
          HAL::tft.stroke(COLOR_CURSOR);
          HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+stopW+1, POP_UP_Y+16+2);
          HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+stopW+1, POP_UP_Y+16+2+1);
        }
        static uint32_t ms = HAL::millis();
        if (HAL::millis() - ms >= POPUP_DELAY) {
          toggle = !toggle;
          ms = HAL::millis();
        }
        HAL::tft.pop();
        HAL::tft.update();
        /* Check for stop button (non-blocking) */
        buttonEvent_t buttonEvent;
        if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
          if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
            testDone = true;
            xQueueReset(buttonEventQueue);
          }
        }
        /* Test current speed */
        HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, SCOUT_SPEEDS[testIdx]);
        uint8_t useRegisterRead = 0;
        uint8_t errCount = 0;
        if (i2c_probeRead(addr7bit, 0, 0) != ESP_OK) {
          if (i2c_probeRead(addr7bit, 0, 1) == ESP_OK) { // e.g. MLX90393
            useRegisterRead = 1;
          }
        }
        for (uint8_t n = 0; n < SCOUT_N_READS; n++) {
          if (i2c_probeRead(addr7bit, 0, useRegisterRead) != ESP_OK) { errCount++; }
        }
        if (errCount == 0) { results[testIdx] = 0; }
        else if (errCount <= SCOUT_N_ERR_WARN) { results[testIdx] = 1; }
        else { results[testIdx] = 2; }
        testIdx++;
        if (testIdx >= F_CNT) { printSpeedScoutResults(addr7bit, results, SCOUT_LABELS); testDone = true; }
      }
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printSpeedScoutResults(uint8_t addr7bit, int8_t *results, const char **labels) {
  static const char *STATUS_LABELS[3] = {"OK", "WARN", "FAIL"};
  int8_t maxIdx = -1;
  printf("=== I2C DOCTOR - SPEED SCOUT ===\n");
  printf("Addr:   0x%02X\n", addr7bit);
  for (int i = 0; i < F_CNT; i++) {
    const char *s = (results[i] >= 0 && results[i] <= 2) ? STATUS_LABELS[results[i]] : "?";
    printf("%-7s %s\n", labels[i], s);
    if (results[i] >= 0 && results[i] <= 1) { maxIdx = i; }
  }
  if (maxIdx >= 0) { printf("Max:    %s\n", labels[maxIdx]); }
  else { printf("Max:    none\n"); }
  printf("================================\n");
}
