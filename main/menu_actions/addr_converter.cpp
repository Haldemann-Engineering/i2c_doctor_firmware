/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"

/* Defines */
#define NUMBER_OF_SELECTIONS  3

/* Structures */
//...

/* Function prototypes */
//...

/* Global variables */
static const char *TAG = "ADDR_CONVERTER";

/* Global functions */
void handleAddrConverter(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleAddrConverter()");

  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  char nibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char nibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};

  // convert addr loop
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while(1) {

    drawActionScreenTitle("ADDR  CONVERTER");

    uint8_t X_START = 15;
    uint8_t X_START_2 = X_START+15;
    uint8_t Y_START = 36;
    uint8_t LINE_H = 28;
    uint8_t lineNr = 1;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("7-bit :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    uint8_t x = X_START+HAL::tft.textWidth("7-bit :  ");
    uint8_t y = Y_START+LINE_H*lineNr-8;
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText("0x", x, y);
    uint8_t nibbleHx = X_START+HAL::tft.textWidth("7-bit :  0x");
    uint8_t nibbleLx = X_START+HAL::tft.textWidth("7-bit :  0xC");
    uint8_t nibbleHw = HAL::tft.textWidth(nibbleHText);
    uint8_t nibbleLw = HAL::tft.textWidth(nibbleLText);
    HAL::tft.stroke(COLOR_INPUT);
    HAL::tft.drawText(nibbleHText, nibbleHx, y);
    HAL::tft.drawText(nibbleLText, nibbleLx, y);
    if (hasSelected) {
      if (selection == 0) {
        HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
        HAL::tft.drawText(nibbleHText, nibbleHx, y);
      }
      if (selection == 1) {
        HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
        HAL::tft.drawText(nibbleLText, nibbleLx, y);
      }
    } else {
      if (toggle && selection == 0) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(nibbleHx-1, y+24+2, nibbleHx+nibbleHw+1, y+24+2);
        HAL::tft.drawLine(nibbleHx-1, y+24+2+1, nibbleHx+nibbleHw+1, y+24+2+1);
      }
      if (toggle && selection == 1) {
        HAL::tft.stroke(COLOR_CURSOR);
        HAL::tft.drawLine(nibbleLx-1, y+24+2, nibbleLx+nibbleLw+1, y+24+2);
        HAL::tft.drawLine(nibbleLx-1, y+24+2+1, nibbleLx+nibbleLw+1, y+24+2+1);
      }
    }
    toggle = !toggle;
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("8-bit", X_START, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Write :", X_START_2, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    HAL::tft.stroke(COLOR_CURSOR);
    uint8_t byteWrite = (nibblesToByte(addrNibbles) << 1) & ~0x01;
    char byteWriteStr[5] = {0};
    snprintf(byteWriteStr, 5, "0x%02X", byteWrite);
    HAL::tft.drawText(byteWriteStr, X_START_2+HAL::tft.textWidth("Write :  "), Y_START+LINE_H*lineNr-8);
    //HAL::tft.update();

    lineNr = 4;
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Read :", X_START_2, Y_START+LINE_H*lineNr);
    HAL::tft.textFont(FONT_TEXT_BIG);
    HAL::tft.stroke(COLOR_CURSOR);
    uint8_t byteRead = (nibblesToByte(addrNibbles) << 1) | 0x01;
    char byteReadStr[5] = {0};
    snprintf(byteReadStr, 5, "0x%02X", byteRead);
    HAL::tft.drawText(byteReadStr, X_START_2+HAL::tft.textWidth("Write :  "), Y_START+LINE_H*lineNr-8);
    //HAL::tft.update();

    uint8_t POP_UP_X = 16;
    uint8_t POP_UP_Y = 240-32;
    HAL::tft.fill(0,0,0);
    HAL::tft.noStroke();
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_MENU);
    HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
    uint8_t POP_UP_W = HAL::tft.textWidth("BACK");
    if (toggle && selection == 2) {
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+POP_UP_W+1, POP_UP_Y+16+2);
      HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+POP_UP_W+1, POP_UP_Y+16+2+1);
    }  

    HAL::tft.pop();

    HAL::tft.update();

    /* button handling */
    buttonEvent_t buttonEvent;
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      // UP & DOWN
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        if (hasSelected) {
          // nibbleH
          if (selection == 0) {
            if (buttonEvent.id == BUTTON_UP) {
              addrNibbles.hPos++;
              if (addrNibbles.hPos >= 8) { addrNibbles.hPos = 0; }
            }
            else if (buttonEvent.id == BUTTON_DOWN) {
              addrNibbles.hPos--;
              if (addrNibbles.hPos < 0) { addrNibbles.hPos = 7; }
            }
            nibbleHText[0] = nibbleToHexChar(addrNibbles.hPos);
            global_addrNibbles.hPos = addrNibbles.hPos;
          }
          // nibbleL
          if (selection == 1) {
            if (buttonEvent.id == BUTTON_UP) {
              addrNibbles.lPos++;
              if (addrNibbles.lPos >= 16) { addrNibbles.lPos = 0; }
            }
            else if (buttonEvent.id == BUTTON_DOWN) {
              addrNibbles.lPos--;
              if (addrNibbles.lPos < 0) { addrNibbles.lPos = 15; }
            }
            nibbleLText[0] = nibbleToHexChar(addrNibbles.lPos);
            global_addrNibbles.lPos = addrNibbles.lPos;
          }
        } else {
          if (buttonEvent.id == BUTTON_DOWN) {
            selection++;
            if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; }
          }
          else if (buttonEvent.id == BUTTON_UP) {
            selection--;
            if (selection < 0) { selection = NUMBER_OF_SELECTIONS-1; }
          }
        }
      }
      // MIDDLE
      if ((buttonEvent.type == BUTTON_EVENT_RELEASED || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 2) { return; } // BACK
        else {
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        return; // BACK
      }
    }
  }

}

/* Static functions */
//...