/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  4  // addrH, addrL, READ, BACK
#define BYTES_PER_ROW         8
#define ROWS_PER_PAGE         9
#define BYTES_PER_PAGE        (BYTES_PER_ROW * ROWS_PER_PAGE)
#define TOTAL_PAGES           4  // ceil(256 / 72) = 4
#define X_LABEL               8
#define X_DATA                42
#define CELL_W                24

/* Structures */
//...

/* Function prototypes */
static void printRegDump(uint8_t addr7bit, uint8_t *regDump, bool *regSuccess);

/* Global variables */
static const char *TAG = "REG_DUMP";

/* Global functions */
void handleRegDump(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleRegDump()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  bool showDump = false;
  uint8_t regDump[256] = {0};
  bool regSuccess[256] = {false};
  uint8_t dumpPage = 0;
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  uint8_t POP_UP_X = 16;
  uint8_t POP_UP_Y = TFT::HEIGHT-32;
  while (1) {
    if (!showDump) {
      /* Input screen */
      drawActionScreenTitle("REGISTER  DUMP", I2C_SPEED_KHZ);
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
      /* READ button (centered) */
      lineNr = 4;
      HAL::tft.textFont(FONT_MENU);
      uint8_t readTextW = HAL::tft.textWidth("READ");
      uint8_t readBtnW = readTextW + 16;
      uint8_t readBtnH = 24;
      uint8_t readBtnX = TFT::WIDTH/2 - readBtnW/2;
      uint8_t readBtnY = Y_START+LINE_H*lineNr - 2;
      uint8_t readTextX = TFT::WIDTH/2 - readTextW/2;
      uint8_t readTextY = Y_START+LINE_H*lineNr;
      uint16_t readBorderColor = (selection == 2) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
      HAL::tft.fill(0, 0, 0);
      HAL::tft.stroke(readBorderColor);
      HAL::tft.drawRectangle(readBtnX, readBtnY, readBtnW, readBtnH);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("READ", readTextX, readTextY);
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
      /* Button handling (input screen) */
      buttonEvent_t buttonEvent;
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        /* UP & DOWN: navigate or change nibble */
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
        /* MIDDLE */
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          if (selection == 3) { break; } // BACK
          else if (selection == 2) {
            /* Probe first to avoid long timeout when no device at this address */
            uint8_t addr7bit = nibblesToByte(addrNibbles);
            drawActionScreenTitle("REGISTER  DUMP", I2C_SPEED_KHZ);
            HAL::tft.textFont(FONT_MENU);
            esp_err_t probeRet = i2c_probe(addr7bit);
            /* First probe after bus enable may fail due to internal driver bus-recovery — retry once */
            if (probeRet != ESP_OK) { HAL::delay(10); probeRet = i2c_probe(addr7bit); }
            if (probeRet != ESP_OK) {
              HAL::tft.stroke(COLOR_BAD);
              char errStr[30] = {0};
              snprintf(errStr, 30, "No device found at 0x%02X", addr7bit);
              HAL::tft.drawText(errStr, 15, 120);
              HAL::tft.pop();
              HAL::tft.update();
              HAL::delay(2000);
            } else {
              /* READ: read all 256 registers and show dump */
              HAL::tft.stroke(COLOR_TEXT);
              HAL::tft.drawText("Reading 0x00-0xFF...", 15, 120);
              HAL::tft.pop();
              HAL::tft.update();
              esp_log_level_set("i2c.master", ESP_LOG_NONE); // suppress: "i2c.master: I2C bus is still busy but software timeout detected"
              for (int reg = 0; reg < 256; reg++) {
                esp_err_t ret = i2c_read(addr7bit, reg, 1, &regDump[reg], 1);
                regSuccess[reg] = (ret == ESP_OK);
                HAL::delay(2);
              }
              esp_log_level_set("i2c.master", ESP_LOG_ERROR);
              ESP_LOGI(TAG, "reg dump addr=0x%02X done", addr7bit);
              printRegDump(addr7bit, regDump, regSuccess);
              dumpPage = 0;
              showDump = true;
            }
          } else {
            hasSelected = !hasSelected;
            if (!hasSelected) { selection++; } // auto jump to next selection
          }
        }
        if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
          if (selection != 2) { break; } // long press = exit (except read button)
        }
      }
    } else {
      /* Dump view */
      drawActionScreenTitle("REGISTER  DUMP");
      HAL::tft.textFont(FONT_TEXT);
      uint8_t Y_START = 38;
      uint8_t LINE_H = 18;
      for (uint8_t row = 0; row < ROWS_PER_PAGE; row++) {
        uint16_t startReg = dumpPage * BYTES_PER_PAGE + row * BYTES_PER_ROW;
        if (startReg >= 256) { break; }
        /* Row label */
        char label[4] = {0};
        snprintf(label, 4, "%02X:", (uint8_t)startReg);
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText(label, X_LABEL, Y_START+LINE_H*row);
        /* Bytes */
        for (uint8_t col = 0; col < BYTES_PER_ROW; col++) {
          uint16_t reg = startReg + col;
          if (reg >= 256) { break; }
          char hexStr[3] = {0};
          if (regSuccess[reg]) {
            snprintf(hexStr, 3, "%02X", regDump[reg]);
            HAL::tft.stroke(COLOR_CURSOR);
          } else {
            snprintf(hexStr, 3, "--");
            HAL::tft.stroke(COLOR_TEXT_WEAK);
          }
          HAL::tft.drawText(hexStr, X_DATA+col*CELL_W, Y_START+LINE_H*row);
        }
      }
      /* Page indicator bottom right */
      char pageStr[6] = {0};
      snprintf(pageStr, 6, "%u/%d", dumpPage+1, TOTAL_PAGES);
      HAL::tft.textFont(FONT_MENU);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(pageStr, TFT::WIDTH-36, TFT::HEIGHT-32);
      /* BACK bottom left */
      HAL::tft.fill(0, 0, 0);
      HAL::tft.noStroke();
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
      uint8_t backW = HAL::tft.textWidth("BACK");
      if (toggle) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+backW+1, POP_UP_Y+16+2);
        HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+backW+1, POP_UP_Y+16+2+1);
      }
      toggle = !toggle;
      HAL::tft.pop();
      HAL::tft.update();
      /* Button handling (dump view) */
      buttonEvent_t buttonEvent;
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_DOWN) {
          if (dumpPage < TOTAL_PAGES-1) { dumpPage++; }
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_UP) {
          if (dumpPage > 0) { dumpPage--; }
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          showDump = false; // back to input screen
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
static void printRegDump(uint8_t addr7bit, uint8_t *regDump, bool *regSuccess) {
  printf("=== I2C DOCTOR - REGISTER DUMP ===\n");
  printf("Addr: 0x%02X\n", addr7bit);
  printf("     00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
  for (int row = 0; row < 16; row++) {
    printf("%02X:  ", row * 16);
    for (int col = 0; col < 16; col++) {
      int reg = row * 16 + col;
      if (regSuccess[reg]) { printf("%02X ", regDump[reg]); }
      else { printf("-- "); }
    }
    printf("\n");
  }
  printf("==================================\n");
}
