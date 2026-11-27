/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  8 // addrH, addrL, regH, regL, dataH, dataL, WRITE, BACK

/* Structures */
//...

/* Function prototypes */
static void printWriteRegister(uint8_t addr7bit, uint8_t reg, uint8_t data, bool success);

/* Global variables */
static const char *TAG = "WRITE_DATA";
static nibbles_t regNibbles = {};
static nibbles_t dataNibbles = {};

/* Global functions */
void handleWriteRegister(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleWriteRegister()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  char regNibbleHText[2] = {nibbleToHexChar(regNibbles.hPos), 0};
  char regNibbleLText[2] = {nibbleToHexChar(regNibbles.lPos), 0};
  char dataNibbleHText[2] = {nibbleToHexChar(dataNibbles.hPos), 0};
  char dataNibbleLText[2] = {nibbleToHexChar(dataNibbles.lPos), 0};
  bool writeSuccess = false;
  bool hasWriteResult = false;
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while (1) {
    drawActionScreenTitle("WRITE  REGISTER", I2C_SPEED_KHZ);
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
    /* Cmd row */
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
    /* Data row */
    lineNr = 3;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Data :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    uint8_t y_data = Y_START+LINE_H*lineNr-8;
    uint8_t dataNibbleHx = X_START+HAL::tft.textWidth("Addr :  0x");
    uint8_t dataNibbleLx = X_START+HAL::tft.textWidth("Addr :  0xC");
    uint8_t dataNibbleHw = HAL::tft.textWidth(dataNibbleHText);
    uint8_t dataNibbleLw = HAL::tft.textWidth(dataNibbleLText);
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Addr :  "), y_data);
    HAL::tft.drawText(dataNibbleHText, dataNibbleHx, y_data);
    HAL::tft.drawText(dataNibbleLText, dataNibbleLx, y_data);
    if (hasSelected) {
      if (selection == 4) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(dataNibbleHText, dataNibbleHx, y_data); }
      if (selection == 5) { HAL::tft.stroke(toggle ? COLOR_CURSOR : 0); HAL::tft.drawText(dataNibbleLText, dataNibbleLx, y_data); }
    } else {
      if (toggle && selection == 4) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(dataNibbleHx-1, y_data+24+2, dataNibbleHx+dataNibbleHw+1, y_data+24+2);
        HAL::tft.drawLine(dataNibbleHx-1, y_data+24+2+1, dataNibbleHx+dataNibbleHw+1, y_data+24+2+1);
      }
      if (toggle && selection == 5) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(dataNibbleLx-1, y_data+24+2, dataNibbleLx+dataNibbleLw+1, y_data+24+2);
        HAL::tft.drawLine(dataNibbleLx-1, y_data+24+2+1, dataNibbleLx+dataNibbleLw+1, y_data+24+2+1);
      }
    }
    /* WRITE button (centered, below data row) */
    lineNr = 5; // -LINE_H/2
    HAL::tft.textFont(FONT_MENU);
    uint8_t writeTextW = HAL::tft.textWidth("WRITE");
    uint8_t writeBtnW = writeTextW + 16;
    uint8_t writeBtnH = 24;
    uint8_t writeBtnX = TFT::WIDTH/2 - writeBtnW/2;
    uint8_t writeBtnY = Y_START+LINE_H*lineNr-LINE_H/2 - 2;
    uint8_t writeTextX = TFT::WIDTH/2 - writeTextW/2;
    uint8_t writeTextY = Y_START+LINE_H*lineNr-LINE_H/2;
    uint16_t writeBorderColor = (selection == 6) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
    HAL::tft.fill(0, 0, 0);
    HAL::tft.stroke(writeBorderColor);
    HAL::tft.drawRectangle(writeBtnX, writeBtnY, writeBtnW, writeBtnH);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("WRITE", writeTextX, writeTextY);
    /* Result icon (right of WRITE button, same height) */
    if (hasWriteResult) {
      uint8_t iconX = TFT::WIDTH/4*3 - 8;
      uint8_t iconY = Y_START+LINE_H*lineNr-LINE_H/2 + 2;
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
    if (toggle && selection == 7) {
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
            if (buttonEvent.id == BUTTON_UP) { regNibbles.hPos++; if (regNibbles.hPos >= 16) { regNibbles.hPos = 0; } }
            else { regNibbles.hPos--; if (regNibbles.hPos < 0) { regNibbles.hPos = 15; } }
            regNibbleHText[0] = nibbleToHexChar(regNibbles.hPos);
            hasWriteResult = false;
          }
          if (selection == 3) {
            if (buttonEvent.id == BUTTON_UP) { regNibbles.lPos++; if (regNibbles.lPos >= 16) { regNibbles.lPos = 0; } }
            else { regNibbles.lPos--; if (regNibbles.lPos < 0) { regNibbles.lPos = 15; } }
            regNibbleLText[0] = nibbleToHexChar(regNibbles.lPos);
            hasWriteResult = false;
          }
          if (selection == 4) {
            if (buttonEvent.id == BUTTON_UP) { dataNibbles.hPos++; if (dataNibbles.hPos >= 16) { dataNibbles.hPos = 0; } }
            else { dataNibbles.hPos--; if (dataNibbles.hPos < 0) { dataNibbles.hPos = 15; } }
            dataNibbleHText[0] = nibbleToHexChar(dataNibbles.hPos);
            hasWriteResult = false;
          }
          if (selection == 5) {
            if (buttonEvent.id == BUTTON_UP) { dataNibbles.lPos++; if (dataNibbles.lPos >= 16) { dataNibbles.lPos = 0; } }
            else { dataNibbles.lPos--; if (dataNibbles.lPos < 0) { dataNibbles.lPos = 15; } }
            dataNibbleLText[0] = nibbleToHexChar(dataNibbles.lPos);
            hasWriteResult = false;
          }
        } else {
          if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
          else { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; } }
        }
      }
      /* MIDDLE: enter/exit edit mode, write, or back */
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 6) { hasWriteResult = false; } // clear result on press
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 7) { break; } // BACK
        else if (selection == 6) {
          /* WRITE: write addr + reg + data */
          uint8_t addr7bit = nibblesToByte(addrNibbles);
          uint8_t payload[2] = {nibblesToByte(regNibbles), nibblesToByte(dataNibbles)};
          esp_err_t ret = i2c_writeOnly(addr7bit, payload, 2);
          writeSuccess = (ret == ESP_OK);
          hasWriteResult = true;
          ESP_LOGI(TAG, "write addr=0x%02X reg=0x%02X data=0x%02X -> %s", addr7bit, payload[0], payload[1], writeSuccess ? "OK" : "FAIL");
          printWriteRegister(addr7bit, payload[0], payload[1], writeSuccess);
        } else {
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection != 6) { break; } // long press = exit (except write button)
      }
    }
  }
  HAL::i2cEnable(0);
}

/* Static functions */
static void printWriteRegister(uint8_t addr7bit, uint8_t reg, uint8_t data, bool success) {
  printf("=== I2C DOCTOR - WRITE REGISTER ===\n");
  printf("Addr:   0x%02X\n", addr7bit);
  printf("Reg:    0x%02X\n", reg);
  printf("Data:   0x%02X\n", data);
  printf("Status: %s\n", success ? "OK" : "FAIL");
  printf("====================================\n");
}
