/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  6 // addrH, addrL, cmdH, cmdL, WRITE, BACK

/* Structures */
//...

/* Function prototypes */
static void printWriteByte(uint8_t addr7bit, uint8_t cmdByte, bool success);

/* Global variables */
static const char *TAG = "WRITE_COMMAND";
static nibbles_t cmdNibbles = {};

/* Global functions */
void handleWriteByte(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleWriteByte()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  char cmdNibbleHText[2] = {nibbleToHexChar(cmdNibbles.hPos), 0};
  char cmdNibbleLText[2] = {nibbleToHexChar(cmdNibbles.lPos), 0};
  bool writeSuccess = false;
  bool hasWriteResult = false;
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while (1) {
    drawActionScreenTitle("WRITE  BYTE", I2C_SPEED_KHZ);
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
    HAL::tft.drawText("Byte :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    uint8_t y_cmd = Y_START+LINE_H*lineNr-8;
    uint8_t cmdNibbleHx = X_START+HAL::tft.textWidth("Addr :  0x");
    uint8_t cmdNibbleLx = X_START+HAL::tft.textWidth("Addr :  0xC");
    uint8_t cmdNibbleHw = HAL::tft.textWidth(cmdNibbleHText);
    uint8_t cmdNibbleLw = HAL::tft.textWidth(cmdNibbleLText);
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Addr :  "), y_cmd);
    HAL::tft.drawText(cmdNibbleHText, cmdNibbleHx, y_cmd);
    HAL::tft.drawText(cmdNibbleLText, cmdNibbleLx, y_cmd);
    if (hasSelected) {
      if (selection == 2) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(cmdNibbleHText, cmdNibbleHx, y_cmd); }
      if (selection == 3) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(cmdNibbleLText, cmdNibbleLx, y_cmd); }
    } else {
      if (toggle && selection == 2) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(cmdNibbleHx-1, y_cmd+24+2, cmdNibbleHx+cmdNibbleHw+1, y_cmd+24+2);
        HAL::tft.drawLine(cmdNibbleHx-1, y_cmd+24+2+1, cmdNibbleHx+cmdNibbleHw+1, y_cmd+24+2+1);
      }
      if (toggle && selection == 3) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(cmdNibbleLx-1, y_cmd+24+2, cmdNibbleLx+cmdNibbleLw+1, y_cmd+24+2);
        HAL::tft.drawLine(cmdNibbleLx-1, y_cmd+24+2+1, cmdNibbleLx+cmdNibbleLw+1, y_cmd+24+2+1);
      }
    }
    /* WRITE button (centered, one LINE_H below cmd) */
    lineNr = 4;
    HAL::tft.textFont(FONT_MENU);
    uint8_t writeTextW = HAL::tft.textWidth("WRITE");
    uint8_t writeBtnW = writeTextW + 16;
    uint8_t writeBtnH = 24;
    uint8_t writeBtnX = TFT::WIDTH/2 - writeBtnW/2;
    uint8_t writeBtnY = Y_START+LINE_H*lineNr - 2;
    uint8_t writeTextX = TFT::WIDTH/2 - writeTextW/2;
    uint8_t writeTextY = Y_START+LINE_H*lineNr;
    uint16_t writeBorderColor = (selection == 4) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
    HAL::tft.fill(0, 0, 0);
    HAL::tft.stroke(writeBorderColor);
    HAL::tft.drawRectangle(writeBtnX, writeBtnY, writeBtnW, writeBtnH);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("WRITE", writeTextX, writeTextY);
    /* Result icon (centered, below WRITE button) */
    if (hasWriteResult) {
      uint8_t iconX = TFT::WIDTH/4*3 - 8;
      uint8_t iconY = Y_START+LINE_H*lineNr + 2;
      if (writeSuccess) { drawCheckMark(iconX, iconY); }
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
      /* UP & DOWN: navigate between fields or change nibble value */
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        if (hasSelected) {
          if (selection == 0) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.hPos++; if (addrNibbles.hPos >= 8) { addrNibbles.hPos = 0; } }
            else { addrNibbles.hPos--; if (addrNibbles.hPos < 0) { addrNibbles.hPos = 7; } }
            addrNibbleHText[0] = nibbleToHexChar(addrNibbles.hPos);
            global_addrNibbles.hPos = addrNibbles.hPos;
            hasWriteResult = false;
          }
          if (selection == 1) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.lPos++; if (addrNibbles.lPos >= 16) { addrNibbles.lPos = 0; } }
            else { addrNibbles.lPos--; if (addrNibbles.lPos < 0) { addrNibbles.lPos = 15; } }
            addrNibbleLText[0] = nibbleToHexChar(addrNibbles.lPos);
            global_addrNibbles.lPos = addrNibbles.lPos;
            hasWriteResult = false;
          }
          if (selection == 2) {
            if (buttonEvent.id == BUTTON_UP) { cmdNibbles.hPos++; if (cmdNibbles.hPos >= 16) { cmdNibbles.hPos = 0; } }
            else { cmdNibbles.hPos--; if (cmdNibbles.hPos < 0) { cmdNibbles.hPos = 15; } }
            cmdNibbleHText[0] = nibbleToHexChar(cmdNibbles.hPos);
            hasWriteResult = false;
          }
          if (selection == 3) {
            if (buttonEvent.id == BUTTON_UP) { cmdNibbles.lPos++; if (cmdNibbles.lPos >= 16) { cmdNibbles.lPos = 0; } }
            else { cmdNibbles.lPos--; if (cmdNibbles.lPos < 0) { cmdNibbles.lPos = 15; } }
            cmdNibbleLText[0] = nibbleToHexChar(cmdNibbles.lPos);
            hasWriteResult = false;
          }
        } else {
          if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
          else { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; } }
        }
      }
      /* MIDDLE: enter/exit edit mode, write, or back */
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 4) {
          /* WRITE: clear previous result */
          hasWriteResult = false;
        }
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 5) { break; } // BACK
        else if (selection == 4) {
          /* WRITE: write command */
          uint8_t addr7bit = nibblesToByte(addrNibbles);
          uint8_t cmdByte = nibblesToByte(cmdNibbles);
          esp_err_t ret = i2c_writeOnly(addr7bit, &cmdByte, 1);
          writeSuccess = (ret == ESP_OK);
          hasWriteResult = true;
          ESP_LOGI(TAG, "write addr=0x%02X cmd=0x%02X -> %s", addr7bit, cmdByte, writeSuccess ? "OK" : "FAIL");
          printWriteByte(addr7bit, cmdByte, writeSuccess);
        } else {
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection != 4) { break; } // long press = exit (except write button)
      }
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printWriteByte(uint8_t addr7bit, uint8_t cmdByte, bool success) {
  printf("=== I2C DOCTOR - WRITE BYTE ===\n");
  printf("Addr:   0x%02X\n", addr7bit);
  printf("Byte:   0x%02X\n", cmdByte);
  printf("Status: %s\n", success ? "OK" : "FAIL");
  printf("===============================\n");
}
