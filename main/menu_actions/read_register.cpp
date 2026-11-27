/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  6 // addrH, addrL, regH, regL, READ, BACK

/* Structures */
//...

/* Function prototypes */
static void printReadRegister(uint8_t addr7bit, uint8_t reg, uint8_t data, bool success);

/* Global variables */
static const char *TAG = "READ_REGISTER";
static nibbles_t regNibbles = {};

/* Global functions */
void handleReadRegister(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleReadRegister()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  char regNibbleHText[2] = {nibbleToHexChar(regNibbles.hPos), 0};
  char regNibbleLText[2] = {nibbleToHexChar(regNibbles.lPos), 0};
  bool readSuccess = false;
  bool hasReadResult = false;
  bool isContinuous = false;
  uint8_t readData = 0;
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while (1) {
    /* Continuous read */
    if (isContinuous) {
      uint8_t addr7bit = nibblesToByte(addrNibbles);
      uint8_t regByte = nibblesToByte(regNibbles);
      readData = 0;
      esp_err_t ret = i2c_read(addr7bit, regByte, 1, &readData, 1);
      readSuccess = (ret == ESP_OK);
      hasReadResult = true;
    }
    drawActionScreenTitle("READ  REGISTER", I2C_SPEED_KHZ);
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
    /* Reg row */
    lineNr = 2;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Reg :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    uint8_t y_reg = Y_START+LINE_H*lineNr-8;
    uint8_t regNibbleHx = X_START+HAL::tft.textWidth("Addr :  0x");
    uint8_t regNibbleLx = X_START+HAL::tft.textWidth("Addr :  0xC");
    uint8_t regNibbleHw = HAL::tft.textWidth(regNibbleHText);
    uint8_t regNibbleLw = HAL::tft.textWidth(regNibbleLText);
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Addr :  "), y_reg);
    HAL::tft.drawText(regNibbleHText, regNibbleHx, y_reg);
    HAL::tft.drawText(regNibbleLText, regNibbleLx, y_reg);
    if (hasSelected) {
      if (selection == 2) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(regNibbleHText, regNibbleHx, y_reg); }
      if (selection == 3) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(regNibbleLText, regNibbleLx, y_reg); }
    } else {
      if (toggle && selection == 2) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(regNibbleHx-1, y_reg+24+2, regNibbleHx+regNibbleHw+1, y_reg+24+2);
        HAL::tft.drawLine(regNibbleHx-1, y_reg+24+2+1, regNibbleHx+regNibbleHw+1, y_reg+24+2+1);
      }
      if (toggle && selection == 3) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(regNibbleLx-1, y_reg+24+2, regNibbleLx+regNibbleLw+1, y_reg+24+2);
        HAL::tft.drawLine(regNibbleLx-1, y_reg+24+2+1, regNibbleLx+regNibbleLw+1, y_reg+24+2+1);
      }
    }
    /* Result value (below Reg row) */
    lineNr = 3;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Data :", X_START, Y_START+LINE_H*lineNr);
    if (hasReadResult && readSuccess) {
      char resultStr[5] = {0};
      snprintf(resultStr, 5, "0x%02X", readData);
      HAL::tft.textFont(FONT_TEXT_BIG);
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.drawText(resultStr, X_START+HAL::tft.textWidth("Addr :  "), Y_START+LINE_H*lineNr-8);
    }
    /* READ button (centered, two LINE_H below reg) */
    lineNr = 5; // -LINE_H/2
    HAL::tft.textFont(FONT_MENU);
    uint8_t readTextW = HAL::tft.textWidth("READ");
    uint8_t readBtnW = readTextW + 16;
    uint8_t readBtnH = 24;
    uint8_t readBtnX = TFT::WIDTH/2 - readBtnW/2;
    uint8_t readBtnY = Y_START+LINE_H*lineNr-LINE_H/2 - 2;
    uint8_t readTextX = TFT::WIDTH/2 - readTextW/2;
    uint8_t readTextY = Y_START+LINE_H*lineNr-LINE_H/2;
    uint16_t readBorderColor = isContinuous ? COLOR_CURSOR : ((selection == 4) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT);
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
      /* Any press stops continuous read */
      if (isContinuous) {
        if (buttonEvent.type == BUTTON_EVENT_PRESSED) { isContinuous = false; }
      } else {
      /* UP & DOWN: navigate between fields or change nibble value */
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
          if (selection == 2) {
            if (buttonEvent.id == BUTTON_UP) { regNibbles.hPos++; if (regNibbles.hPos >= 16) { regNibbles.hPos = 0; } }
            else { regNibbles.hPos--; if (regNibbles.hPos < 0) { regNibbles.hPos = 15; } }
            regNibbleHText[0] = nibbleToHexChar(regNibbles.hPos);
            hasReadResult = false;
          }
          if (selection == 3) {
            if (buttonEvent.id == BUTTON_UP) { regNibbles.lPos++; if (regNibbles.lPos >= 16) { regNibbles.lPos = 0; } }
            else { regNibbles.lPos--; if (regNibbles.lPos < 0) { regNibbles.lPos = 15; } }
            regNibbleLText[0] = nibbleToHexChar(regNibbles.lPos);
            hasReadResult = false;
          }
        } else {
          if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
          else { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; } }
        }
      }
      /* MIDDLE: enter/exit edit mode, read, or back */
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 4) { hasReadResult = false; } // clear result on press
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 5) { break; } // BACK
        else if (selection == 4) {
          /* READ: write reg address, then read 1 byte */
          uint8_t addr7bit = nibblesToByte(addrNibbles);
          uint8_t regByte = nibblesToByte(regNibbles);
          readData = 0;
          esp_err_t ret = i2c_read(addr7bit, regByte, 1, &readData, 1);
          readSuccess = (ret == ESP_OK);
          hasReadResult = true;
          ESP_LOGI(TAG, "read addr=0x%02X reg=0x%02X -> %s data=0x%02X", addr7bit, regByte, readSuccess ? "OK" : "FAIL", readData);
          printReadRegister(addr7bit, regByte, readData, readSuccess);
        } else {
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 4) { isContinuous = true; hasReadResult = false; } // long press READ = start continuous
        else { break; }
      }
      } // end else (not isContinuous)
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printReadRegister(uint8_t addr7bit, uint8_t reg, uint8_t data, bool success) {
  printf("=== I2C DOCTOR - READ REGISTER ===\n");
  printf("Addr:   0x%02X\n", addr7bit);
  printf("Reg:    0x%02X\n", reg);
  if (success) { printf("Data:   0x%02X\n", data); }
  printf("Status: %s\n", success ? "OK" : "FAIL");
  printf("==================================\n");
}
