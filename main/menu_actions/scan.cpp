/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "i2c_sensor_collection.h"
#include "menu_actions.h"

/* Defines */
#define POPUP_DELAY 100 // in ms

/* Structures */
//...

/* Function prototypes */
static void drawSingleChar(char c, uint16_t x, uint16_t y);
static void printScanResults(uint8_t *foundAddr, uint8_t foundCtr);

/* Global variables */
static const char *TAG = "SCAN";

/* Global functions */
void handleScan(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleScan()");

  drawActionScreenTitle("ADDR.  SCANNER", I2C_SPEED_KHZ);

  uint8_t foundCtr = 0;
  uint8_t foundAddr[128] = {0};
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  HAL::i2cEnable(1);
  HAL::delay(1);
  ESP_LOGI(TAG, "Starting I2C scan...");
  HAL::tft.push();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_TEXT);
  uint8_t X_START = 32;
  uint8_t Y_START = 32;
  uint8_t CHAR_WIDTH = 13;
  uint8_t LINE_HEIGHT = 19;
  char charArray[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
  for (uint8_t i = 0; i < 16; i++) { drawSingleChar(charArray[i], X_START+CHAR_WIDTH*i,Y_START+LINE_HEIGHT*0); }
  printf("I2C scan...\n");
  printf("    00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
  HAL::tft.drawText("00:", 2, Y_START+LINE_HEIGHT*1);
  HAL::tft.drawText("10:", 2, Y_START+LINE_HEIGHT*2);
  HAL::tft.drawText("20:", 2, Y_START+LINE_HEIGHT*3);
  HAL::tft.drawText("30:", 2, Y_START+LINE_HEIGHT*4);
  HAL::tft.drawText("40:", 2, Y_START+LINE_HEIGHT*5);
  HAL::tft.drawText("50:", 2, Y_START+LINE_HEIGHT*6);
  HAL::tft.drawText("60:", 2, Y_START+LINE_HEIGHT*7);
  HAL::tft.drawText("70:", 2, Y_START+LINE_HEIGHT*8);
  for (uint8_t row = 0; row <= 0x70; row += 16) {
    printf("%02X: ", row);
    for (uint8_t col = 0; col < 16; col++) {
      uint8_t addr = row + col;
      if (addr < 0x03 || addr > 0x77) {
        printf("   "); // reserved addresses
        continue;
      } else {
        if (i2c_probe(addr) == ESP_OK) {
          printf("%02X ", addr);
          HAL::tft.stroke(COLOR_TEXT);
          drawSingleChar('X', X_START+CHAR_WIDTH*col,Y_START+LINE_HEIGHT*(row/16+1));
          foundAddr[foundCtr] = addr;
          foundCtr++;
        } else {
          printf("-- ");
          HAL::tft.stroke(COLOR_TEXT_WEAK);
          drawSingleChar('-', X_START+CHAR_WIDTH*col+2,Y_START+LINE_HEIGHT*(row/16+1));
        }
        HAL::tft.update();
      }
    }
    printf("\n");
  }
  ESP_LOGI(TAG, "I2C scan finished!");
  HAL::i2cEnable(0);
  printScanResults(foundAddr, foundCtr);
  /* Set global address to first found device */
  if (foundCtr > 0) {
    global_addrNibbles = byteToNibbles(foundAddr[0]);
  }
  HAL::delay(1);
  HAL::tft.update();
  HAL::tft.pop();

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  buttonEvent_t buttonEvent;
  bool hasDetails = (foundCtr > 0);
  bool selection = hasDetails;
  bool hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(selection, "BACK", hasDetails ? "DETAILS" : "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (hasDetails && buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        selection = !selection;
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }
  /* when BACK selected -> return */
  if (!selection) { return; }

  /* Scan details ------------------------------ */
  HAL::tft.push();

  X_START = 15;
  Y_START = 36;
  uint8_t LINE_H = 40;
  uint8_t X_START_STATUS = 80;
  const uint8_t MAX_SENSORS_PER_PAGE = 4;

  ///* add all devices (only for debugging) */
  //for (uint8_t n = 0; n < 128; n++) {foundAddr[foundCtr++] = n;}

  printf("=== I2C DOCTOR - SCAN DETAILS ===\n");
  char addrStr[7] = {0}; // "0x00 :"
  uint8_t numberOfPages = foundCtr/MAX_SENSORS_PER_PAGE+(foundCtr%MAX_SENSORS_PER_PAGE == 0 ? 0 : 1);
  for (uint8_t page = 0; page < numberOfPages; page++) {
    drawActionScreenTitle("SCAN  DETAILS");
    /* pages loop */
    uint8_t numberOfSensorsOnThisPage = (page == numberOfPages-1 && foundCtr%MAX_SENSORS_PER_PAGE != 0) ? foundCtr%MAX_SENSORS_PER_PAGE : MAX_SENSORS_PER_PAGE;
    for (uint8_t j = 0; j < numberOfSensorsOnThisPage; j++) {
      // found sensors loop...
      uint8_t addr = foundAddr[MAX_SENSORS_PER_PAGE*page+j];
      if (addr == 0) continue;
      snprintf(addrStr, 5, "0x%02X", addr);
      HAL::tft.textFont(FONT_TEXT_BIG);
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText(addrStr, X_START, Y_START+LINE_H*j+2);
      /* try to find known sensors with this addr */
      uint8_t addrMatchCtr = 0;
      const uint8_t MAX_ADDR_MATCH_CTR = 4;
      i2c_sensor_t *addrMatchSensorPtrs[MAX_ADDR_MATCH_CTR];
      bool isUniqueMatch = false;
      i2c_sensor_t *uniqueMatchSensorPtr;
      HAL::i2cEnable(1);
      HAL::delay(1);
      for (int i = 0; i2c_sensors[i].name != NULL && !isUniqueMatch; i++) {
        // i2c sensors collection loop...
        for (int j = 0; j < 8; j++) {
          // possible addresses loop...
          if (i2c_sensors[i].i2c_addrs[j] == addr) {
            /* we have an addr match */
            ESP_LOGW(TAG, "0x%02X: Found %s (idReg: 0x%02X)", addr, i2c_sensors[i].name, i2c_sensors[i].dev_id_reg);
            /* try to identfy with devId (if a mask was defined) */
            if (i2c_sensors[i].dev_id_mask != 0x00) {
              uint8_t devId = 0;
              esp_err_t ret = i2c_read(addr, i2c_sensors[i].dev_id_reg, 1, &devId, 1);
              if (ret == ESP_OK && (devId & i2c_sensors[i].dev_id_mask) == i2c_sensors[i].dev_id_val) {
                /* we have an uniq sensor match */
                ESP_LOGW(TAG, "Identified %s as unique match", i2c_sensors[i].name);
                isUniqueMatch = true;
                uniqueMatchSensorPtr = &i2c_sensors[i];
                break;
              }
            } else {
              /* only add sensor to the match list if it has no dev_id_mask (otherwise it should have been identified) */
              if (addrMatchCtr < MAX_ADDR_MATCH_CTR) { addrMatchSensorPtrs[addrMatchCtr] = &i2c_sensors[i]; }
              addrMatchCtr++;
            }
          }
        }
      }
      /* UART: print sensor identification */
      if (isUniqueMatch) { printf("  0x%02X -> %s [%s]\n", addr, uniqueMatchSensorPtr->name, uniqueMatchSensorPtr->type); }
      else if (addrMatchCtr > 0) { printf("  0x%02X -> %s? (addr match only)\n", addr, addrMatchSensorPtrs[0]->name); }
      else { printf("  0x%02X -> Unknown\n", addr); }
      /* display match */
      HAL::tft.textFont(FONT_TEXT);
      uint8_t y = Y_START+LINE_H*j;
      if (isUniqueMatch) {
        char sensorStr[50] = {0};
        snprintf(sensorStr, 50, "%s", uniqueMatchSensorPtr->name);
        HAL::tft.stroke(COLOR_GOOD);
        HAL::tft.drawText(sensorStr, X_START_STATUS, y);
        HAL::tft.drawText(uniqueMatchSensorPtr->type, X_START_STATUS, y+16);
      } else if (addrMatchCtr) {
        HAL::tft.stroke(COLOR_WARN);
        char sensorStr[50] = {0};
        if (addrMatchCtr >= 2) { snprintf(sensorStr, 50, "%s, %s", addrMatchSensorPtrs[0]->name, addrMatchSensorPtrs[1]->name); }
        else { snprintf(sensorStr, 50, "%s", addrMatchSensorPtrs[0]->name); }
        HAL::tft.drawText(sensorStr, X_START_STATUS, y);
        if (addrMatchCtr >= 4) { snprintf(sensorStr, 50, "%s, %s", addrMatchSensorPtrs[2]->name, addrMatchSensorPtrs[3]->name); }
        else if (addrMatchCtr >= 3) { snprintf(sensorStr, 50, "%s", addrMatchSensorPtrs[2]->name); }
        if (addrMatchCtr >= 3) HAL::tft.drawText(sensorStr, X_START_STATUS, y+16);
      } else {
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText("Unknown device", X_START_STATUS, y);
      }
    }
    HAL::tft.update();
    HAL::i2cEnable(0);
    HAL::delay(1);
    if (page == numberOfPages-1) { printf("=================================\n"); }
    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    bool hasNextPage = (page != numberOfPages-1);
    hasSelected = false;
    selection = hasNextPage;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", (hasNextPage ? "NEXT" : ""));
      HAL::tft.update();
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
        ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
        if (hasNextPage && buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
          selection = !selection;
        }
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          hasSelected = true;
        }
      }
    }
    /* when BACK selected -> return */
    if (!selection) { return; }
  }
}

/* Static functions */
static void drawSingleChar(char c, uint16_t x, uint16_t y) {
  char str[2] = {c, 0};
  HAL::tft.drawText(str, x, y);
}

static void printScanResults(uint8_t *foundAddr, uint8_t foundCtr) {
  printf("=== I2C DOCTOR - SCAN ===\n");
  printf("Found: %u device(s)\n", foundCtr);
  for (uint8_t i = 0; i < foundCtr; i++) { printf("  0x%02X (%u)\n", foundAddr[i], foundAddr[i]); }
  printf("=========================\n");
}
