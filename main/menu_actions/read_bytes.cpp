/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  5 // addrH, addrL, len, READ, BACK

/* Structures */
//...

/* Function prototypes */
static void printReadBytes(uint8_t addr7bit, uint8_t *buf, uint8_t len, bool success);

/* Global variables */
static const char *TAG = "READ_BYTES";
static int8_t lenPos = 1; // 1-4

/* Global functions */
void handleReadBytes(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleReadBytes()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  char lenText[2] = {(char)('0'+lenPos), 0};
  bool readSuccess = false;
  bool hasReadResult = false;
  bool isContinuous = false;
  uint8_t readBuf[4] = {0, 0, 0, 0};
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while (1) {
    /* Continuous read */
    if (isContinuous) {
      uint8_t addr7bit = nibblesToByte(addrNibbles);
      memset(readBuf, 0, sizeof(readBuf));
      esp_err_t ret = i2c_readOnly(addr7bit, readBuf, lenPos);
      readSuccess = (ret == ESP_OK);
      hasReadResult = true;
    }
    drawActionScreenTitle("READ  BYTES", I2C_SPEED_KHZ);
    /* Layout constants */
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
    /* Len row */
    lineNr = 2;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Len :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    uint8_t y_len = Y_START+LINE_H*lineNr-8;
    uint8_t lenX = X_START+HAL::tft.textWidth("Addr :  ");
    uint8_t lenW = HAL::tft.textWidth(lenText);
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText(lenText, lenX, y_len);
    if (toggle && selection == 2) {
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.drawLine(lenX-1, y_len+24+2, lenX+lenW+1, y_len+24+2);
      HAL::tft.drawLine(lenX-1, y_len+24+2+1, lenX+lenW+1, y_len+24+2+1);
    }
    /* Data row (result) */
    lineNr = 3;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Data :", X_START, Y_START+LINE_H*lineNr);
    if (hasReadResult && readSuccess) {
      char resultStr[11] = {0};
      if (lenPos == 1) { snprintf(resultStr, 11, "0x%02X", readBuf[0]); }
      else if (lenPos == 2) { snprintf(resultStr, 11, "0x%02X%02X", readBuf[0], readBuf[1]); }
      else if (lenPos == 3) { snprintf(resultStr, 11, "0x%02X%02X%02X", readBuf[0], readBuf[1], readBuf[2]); }
      else { snprintf(resultStr, 11, "0x%02X%02X%02X%02X", readBuf[0], readBuf[1], readBuf[2], readBuf[3]); }
      HAL::tft.textFont(FONT_TEXT_BIG);
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.drawText(resultStr, X_START+HAL::tft.textWidth("Addr :  "), Y_START+LINE_H*lineNr-8);
    }
    /* READ button (centered) */
    lineNr = 5;
    HAL::tft.textFont(FONT_MENU);
    uint8_t readTextW = HAL::tft.textWidth("READ");
    uint8_t readBtnW = readTextW + 16;
    uint8_t readBtnH = 24;
    uint8_t readBtnX = TFT::WIDTH/2 - readBtnW/2;
    uint8_t readBtnY = Y_START+LINE_H*lineNr-LINE_H/2 - 2;
    uint8_t readTextX = TFT::WIDTH/2 - readTextW/2;
    uint8_t readTextY = Y_START+LINE_H*lineNr-LINE_H/2;
    uint16_t readBorderColor = isContinuous ? COLOR_CURSOR : ((selection == 3) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT);
    HAL::tft.fill(0, 0, 0);
    HAL::tft.stroke(readBorderColor);
    HAL::tft.drawRectangle(readBtnX, readBtnY, readBtnW, readBtnH);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("READ", readTextX, readTextY);
    /* Checkmark/cross (right of READ button) */
    if (hasReadResult) {
      uint8_t iconX = TFT::WIDTH/4*3 - 8;
      uint8_t iconY = Y_START+LINE_H*lineNr-LINE_H/2 + 2;
      if (readSuccess) { drawCheckMark(iconX, iconY); }
      else { drawCrossMark(iconX, iconY); }
    }
    /* BACK at bottom left */
    uint8_t POP_UP_X = 16;
    uint8_t POP_UP_Y = TFT::HEIGHT-32;
    HAL::tft.fill(0, 0, 0);
    HAL::tft.noStroke();
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
    uint8_t backW = HAL::tft.textWidth("BACK");
    if (toggle && selection == 4) {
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
      /* Any press stops continuous read */
      if (isContinuous) {
        if (buttonEvent.type == BUTTON_EVENT_PRESSED) { isContinuous = false; }
      } else {
      /* UP & DOWN: navigate between fields or change value */
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        if (hasSelected) {
          if (selection == 0) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.hPos++; if (addrNibbles.hPos >= 8) { addrNibbles.hPos = 0; } }
            else { addrNibbles.hPos--; if (addrNibbles.hPos < 0) { addrNibbles.hPos = 7; } }
            addrNibbleHText[0] = nibbleToHexChar(addrNibbles.hPos);
            global_addrNibbles.hPos = addrNibbles.hPos;
            hasReadResult = false;
          }
          if (selection == 1) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.lPos++; if (addrNibbles.lPos >= 16) { addrNibbles.lPos = 0; } }
            else { addrNibbles.lPos--; if (addrNibbles.lPos < 0) { addrNibbles.lPos = 15; } }
            addrNibbleLText[0] = nibbleToHexChar(addrNibbles.lPos);
            global_addrNibbles.lPos = addrNibbles.lPos;
            hasReadResult = false;
          }
        } else {
          if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
          else { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; } }
        }
      }
      /* MIDDLE: enter/exit edit mode, read, or back */
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 3) { hasReadResult = false; } // clear result on press
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 4) { break; } // BACK
        else if (selection == 2) {
          lenPos++;
          if (lenPos > 4) { lenPos = 1; }
          lenText[0] = '0'+lenPos;
          hasReadResult = false;
        }
        else if (selection == 3) {
          /* READ: read N bytes without register address */
          uint8_t addr7bit = nibblesToByte(addrNibbles);
          memset(readBuf, 0, sizeof(readBuf));
          esp_err_t ret = i2c_readOnly(addr7bit, readBuf, lenPos);
          readSuccess = (ret == ESP_OK);
          hasReadResult = true;
          ESP_LOGI(TAG, "read addr=0x%02X len=%d -> %s", addr7bit, lenPos, readSuccess ? "OK" : "FAIL");
          printReadBytes(addr7bit, readBuf, lenPos, readSuccess);
        } else {
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 3) { isContinuous = true; hasReadResult = false; } // long press READ = start continuous
        else { break; }
      }
      } // end else (not isContinuous)
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printReadBytes(uint8_t addr7bit, uint8_t *buf, uint8_t len, bool success) {
  printf("=== I2C DOCTOR - READ BYTES ===\n");
  printf("Addr:   0x%02X\n", addr7bit);
  printf("Len:    %u\n", len);
  if (success) {
    printf("Data:   ");
    for (int i = 0; i < len; i++) { printf("0x%02X ", buf[i]); }
    printf("\n");
  }
  printf("Status: %s\n", success ? "OK" : "FAIL");
  printf("===============================\n");
}
