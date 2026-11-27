/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  6  // addrH, addrL, count, baud, START, BACK
#define BATCH_SIZE            20 // i2c reads per display update cycle
#define F_CNT                 6  // number of different frequencies

/* Structures */
//...

/* Function prototypes */
static void printStressResults(uint8_t addr7bit, const char *baudLabel, uint32_t txCount, uint32_t errCount, uint32_t durationMs, const char *status);

/* Global variables */
static const char *TAG = "STRESS_TEST";
static int8_t countPos = 1; // default: 1k
static int8_t baudPos = 2; // default: 100k

/* Global functions */
void handleStressTest(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleStressTest()");
  /* phase: 0=input, 1=running, 2=result */
  uint8_t phase = 0;
  /* Input screen state */
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  static const uint32_t COUNTS[4]      = {100, 1000, 10000, 0};
  static const char *COUNT_LABELS[4]   = {"100", "1'000", "10'000", "infinite"};
  static const uint32_t BAUD_SPEEDS[F_CNT] = {10, 50, 100, 200, 400, 1000};
  static const char *BAUD_LABELS[F_CNT]    = {"10kHz", "50kHz", "100kHz", "200kHz", "400kHz", "1MHz"};
  /* Running / result state */
  uint32_t txCount = 0;
  uint32_t errCount = 0;
  uint32_t testTotal = 0;
  uint32_t startTime = 0;
  uint32_t endTime = 0;
  uint8_t useRegisterRead = 0;
  bool testInfinite = false;
  /* Layout */
  uint8_t POP_UP_X = 16;
  uint8_t POP_UP_Y = TFT::HEIGHT - 32;
  /* I2C */
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, BAUD_SPEEDS[baudPos] * 1000);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue);
  while (1) {
    if (phase == 0) {
      /* === Input screen === */
      drawActionScreenTitle("STRESS  TEST");
      uint8_t X_START = 15;
      uint8_t Y_START = 36;
      uint8_t LINE_H = 28;
      /* Addr row */
      uint8_t lineNr = 1;
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("Addr :", X_START, Y_START+LINE_H*lineNr);
      HAL::tft.textFont(FONT_TEXT_BIG);
      uint8_t y_addr = Y_START+LINE_H*lineNr-8;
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
      /* Count row */
      lineNr = 2;
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("Count :", X_START, Y_START+LINE_H*lineNr);
      HAL::tft.textFont(FONT_TEXT_BIG);
      uint8_t y_count = Y_START+LINE_H*lineNr-8;
      uint8_t countX = X_START+HAL::tft.textWidth("Addr :  ");
      uint8_t countW = HAL::tft.textWidth(COUNT_LABELS[countPos]);
      HAL::tft.stroke(COLOR_INPUT);
      HAL::tft.drawText(COUNT_LABELS[countPos], countX, y_count);
      if (toggle && selection == 2) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(countX-1, y_count+24+2, countX+countW+1, y_count+24+2);
        HAL::tft.drawLine(countX-1, y_count+24+2+1, countX+countW+1, y_count+24+2+1);
      }
      /* Speed row */
      lineNr = 3;
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("Speed :", X_START, Y_START+LINE_H*lineNr);
      HAL::tft.textFont(FONT_TEXT_BIG);
      uint8_t y_baud = Y_START+LINE_H*lineNr-8;
      uint8_t baudX = X_START+HAL::tft.textWidth("Addr :  ");
      uint8_t baudW = HAL::tft.textWidth(BAUD_LABELS[baudPos]);
      HAL::tft.stroke(COLOR_INPUT);
      HAL::tft.drawText(BAUD_LABELS[baudPos], baudX, y_baud);
      if (toggle && selection == 3) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(baudX-1, y_baud+24+2, baudX+baudW+1, y_baud+24+2);
        HAL::tft.drawLine(baudX-1, y_baud+24+2+1, baudX+baudW+1, y_baud+24+2+1);
      }
      /* START button (centered) */
      lineNr = 5; // -LINE_H/2
      HAL::tft.textFont(FONT_MENU);
      uint8_t startTextW = HAL::tft.textWidth("START");
      uint8_t startBtnW = startTextW + 16;
      uint8_t startBtnH = 24;
      uint8_t startBtnX = TFT::WIDTH/2 - startBtnW/2;
      uint8_t startBtnY = Y_START+LINE_H*lineNr-LINE_H/2 - 2;
      uint8_t startTextX = TFT::WIDTH/2 - startTextW/2;
      uint8_t startTextY = Y_START+LINE_H*lineNr-LINE_H/2;
      uint16_t startBorderColor = (selection == 4) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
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
      if (toggle && selection == 5) {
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
          if (selection == 5) { break; } // BACK = exit
          else if (selection == 2) { countPos++; if (countPos >= 4) { countPos = 0; } }
          else if (selection == 3) { baudPos++; if (baudPos >= F_CNT) { baudPos = 0; } }
          else if (selection == 4) {
            /* START: reinit I2C with selected baudrate, initialize test and switch to running phase */
            ESP_LOGW(TAG, "i2cInit(%lu)", BAUD_SPEEDS[baudPos] * 1000);
            HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, BAUD_SPEEDS[baudPos] * 1000);
            /* Auto detect if register read is required */
            uint8_t addr7bit = nibblesToByte(addrNibbles);
            if (i2c_probeRead(addr7bit, 0, 0) != ESP_OK) {
              if (i2c_probeRead(addr7bit, 0, 1) == ESP_OK) { // e.g. MLX90393
                useRegisterRead = 1;
              }
            }
            txCount = 0;
            errCount = 0;
            testTotal = COUNTS[countPos];
            testInfinite = (testTotal == 0);
            xQueueReset(buttonEventQueue);
            phase = 1;
            startTime = HAL::millis();
          } else {
            hasSelected = !hasSelected;
            if (!hasSelected) { selection++; } // auto jump to next selection
          }
        }
        if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
          if (selection != 4) { break; } // long press = exit (except START)
        }
      }
    } else if (phase == 1) {
      /* === Running screen === */
      uint8_t addr7bit = nibblesToByte(addrNibbles);
      /* Batch reads */
      for (uint8_t b = 0; b < BATCH_SIZE && (testInfinite || txCount < testTotal); b++) {
        if (i2c_probeRead(addr7bit, 0, useRegisterRead) != ESP_OK) { errCount++; }
        txCount++;
      }
      /* Compute color */
      uint16_t runColor;
      if (errCount == 0) { runColor = COLOR_GOOD; }
      else if ((float)errCount / (float)txCount < 0.01f) { runColor = COLOR_WARN; }
      else { runColor = COLOR_BAD; }
      /* Draw */
      drawActionScreenTitle("STRESS  TEST", BAUD_SPEEDS[baudPos]);
      uint8_t X_START = 15;
      uint8_t Y_START = 36;
      uint8_t LINE_H = 32;
      /* Progress */
      char progStr[20] = {0};
      if (testInfinite) { snprintf(progStr, 20, "%lu tx", (unsigned long)txCount); }
      else { snprintf(progStr, 20, "%lu / %lu", (unsigned long)txCount, (unsigned long)testTotal); }
      HAL::tft.textFont(FONT_TEXT_BIG);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(progStr, X_START, Y_START+LINE_H*1-8);
      /* Errors */
      char errStr[16] = {0};
      snprintf(errStr, 16, "Errors : %lu", (unsigned long)errCount);
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(runColor);
      HAL::tft.drawText(errStr, X_START, Y_START+LINE_H*2);
      /* Rate */
      float rate = (txCount > 0) ? (float)(txCount - errCount) / (float)txCount * 100.0f : 100.0f;
      char rateStr[16] = {0};
      snprintf(rateStr, 16, "Rate : %.1f%%", rate);
      HAL::tft.stroke(runColor);
      HAL::tft.drawText(rateStr, X_START, Y_START+LINE_H*3);
      /* Progress bar (finite only) */
      if (!testInfinite) {
        uint8_t barX = X_START;
        uint8_t barY = Y_START+LINE_H*4;
        uint8_t barW = TFT::WIDTH - 2*X_START;
        uint8_t barH = 12;
        HAL::tft.fill(0, 0, 0);
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawRectangle(barX, barY, barW, barH);
        uint8_t fillW = (uint8_t)((float)(barW - 2) * txCount / testTotal);
        if (fillW > 0) {
          HAL::tft.fill(50, 100, 250);
          HAL::tft.noStroke();
          HAL::tft.drawRectangle(barX+1, barY+1, fillW, barH-2);
        }
      }
      /* STOP label */
      HAL::tft.fill(0, 0, 0);
      HAL::tft.noStroke();
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.textFont(FONT_MENU);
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
      /* Check for completion */
      if (!testInfinite && txCount >= testTotal) {
        xQueueReset(buttonEventQueue);
        endTime = HAL::millis();
        uint8_t addr7bit_res = nibblesToByte(addrNibbles);
        const char *status_res = (errCount == 0) ? "PERFECT" : ((float)errCount / (float)txCount < 0.01f ? "UNSTABLE" : "UNRELIABLE");
        printStressResults(addr7bit_res, BAUD_LABELS[baudPos], txCount, errCount, endTime - startTime, status_res);
        phase = 2;
      }
      /* Check for stop button (non-blocking) */
      buttonEvent_t buttonEvent;
      if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          xQueueReset(buttonEventQueue);
          endTime = HAL::millis();
          uint8_t addr7bit_res = nibblesToByte(addrNibbles);
          const char *status_res = (errCount == 0) ? "PERFECT" : ((float)errCount / (float)txCount < 0.01f ? "UNSTABLE" : "UNRELIABLE");
          printStressResults(addr7bit_res, BAUD_LABELS[baudPos], txCount, errCount, endTime - startTime, status_res);
          phase = 2;
        }
      }
      HAL::delay(1); // short delay to prevent WDT resets
    } else {
      /* === Result screen === */
      uint16_t resultColor;
      const char *resultStatus;
      if (errCount == 0) { resultColor = COLOR_GOOD; resultStatus = "PERFECT"; }
      else if ((float)errCount / (float)txCount < 0.01f) { resultColor = COLOR_WARN; resultStatus = "UNSTABLE"; }
      else { resultColor = COLOR_BAD; resultStatus = "UNRELIABLE"; }
      /* Draw */
      drawActionScreenTitle("STRESS  TEST", BAUD_SPEEDS[baudPos]);
      uint8_t X_START = 15;
      uint8_t Y_START = 36;
      uint8_t LINE_H = 32;
      /* Done */
      char doneStr[30] = {0};
      snprintf(doneStr, 30, "Done : %lu  reads", (unsigned long)txCount);
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(doneStr, X_START, Y_START+LINE_H*1);
      /* dt */
      char dtStr[30] = {0};
      snprintf(dtStr, 30, "Time : %.1f s", (float)(endTime - startTime)/1000.0);
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(dtStr, X_START, Y_START+LINE_H*2);
      /* Errors */
      char errStr[16] = {0};
      snprintf(errStr, 16, "Errors : %lu", (unsigned long)errCount);
      HAL::tft.stroke(resultColor);
      HAL::tft.drawText(errStr, X_START, Y_START+LINE_H*3);
      /* Rate + status */
      float rate = (txCount > 0) ? (float)(txCount - errCount) / (float)txCount * 100.0f : 100.0f;
      char rateStr[24] = {0};
      snprintf(rateStr, 24, "%.1f%%  ->  %s", rate, resultStatus);
      HAL::tft.stroke(resultColor);
      HAL::tft.drawText(rateStr, X_START, Y_START+LINE_H*4);
      /* Popup: BACK / AGAIN */
      HAL::tft.pop();
      drawSelectionPopUp(false, "BACK", "");
      HAL::tft.update();
      /* Button handling */
      buttonEvent_t buttonEvent;
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          /* BACK: return to input screen */
          hasSelected = false;
          selection = 4; // pre-select START
          phase = 0;
        }
        if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
          break; // long press = exit
        }
      }
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printStressResults(uint8_t addr7bit, const char *baudLabel, uint32_t txCount, uint32_t errCount, uint32_t durationMs, const char *status) {
  float rate = (txCount > 0) ? (float)(txCount - errCount) / (float)txCount * 100.0f : 100.0f;
  printf("=== I2C DOCTOR - STRESS TEST ===\n");
  printf("Addr:    0x%02X\n", addr7bit);
  printf("Speed:   %s\n", baudLabel);
  printf("Reads:   %lu\n", (unsigned long)txCount);
  printf("Errors:  %lu\n", (unsigned long)errCount);
  printf("Rate:    %.1f%%\n", rate);
  printf("Time:    %.1fs\n", durationMs / 1000.0f);
  printf("Status:  %s\n", status);
  printf("================================\n");
}
