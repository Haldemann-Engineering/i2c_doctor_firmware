/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"
#include "ota_update.h"

/* Defines */
//...

/* Structures */
//...

/* Function prototypes */
//...

/* Global variables */
static const char *TAG = "ABOUT";

/* Global functions */
void handleAbout(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleAbout()");

  drawActionScreenTitle("ABOUT");

  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);
  uint8_t X_START = 15;
  uint8_t Y_START = 36;
  uint8_t LINE_H = 28;
  uint8_t X_START_STATUS = 120-1;
  uint8_t lineNr = 0;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Name :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText("I2C Doctor", X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();    

  lineNr = 1;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Product ID :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText(PRODUCT_ID, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Hardware :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.stroke(COLOR_CURSOR);
  char hwVersion[9];
  snprintf(hwVersion, 9, "V%s", HW_VERSION);
  HAL::tft.drawText(hwVersion, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 3;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Firmware :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText("V" FW_VERSION, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 4;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("More infos at :", X_START, Y_START+LINE_H*lineNr);
  
  lineNr = 5;
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText(PRODUCT_URL, (TFT::WIDTH - HAL::tft.textWidth(PRODUCT_URL))/2, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  HAL::tft.pop();

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  buttonEvent_t buttonEvent;
  bool selection = false;
  bool hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(selection, "BACK", "UPDATE FW");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        selection = !selection;
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }

  /* when BACK selected -> return */
  if (!selection) { return; }

  /* Update Firmware: start WiFi AP and HTTP server */
  ota_start_ap();
  /* Screen 1: WiFi QR code */
  drawActionScreenTitle("UPDATE  FIRMWARE");
  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("1. Scan to connect:", (TFT::WIDTH - HAL::tft.textWidth("1. Scan to connect:"))/2, 30);
  const char *wifiQrStr = (strlen(AP_PASSWORD) >= 8) ? "WIFI:T:WPA;S:" AP_SSID ";P:" AP_PASSWORD ";;" : "WIFI:T:nopass;S:" AP_SSID ";;";
  HAL::tft.drawQrCode((char*)wifiQrStr, 48, 55, 5, false);
  HAL::tft.pop();
  xQueueReset(buttonEventQueue);
  selection = true;
  hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(selection, "BACK", "NEXT");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        selection = !selection;
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }
  if (!selection) { ota_stop_ap(); return; }
  /* Screen 2: URL QR code + live progress bar */
  drawActionScreenTitle("UPDATE  FIRMWARE");
  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("2. Open in browser:", (TFT::WIDTH - HAL::tft.textWidth("2. Open in browser:"))/2, 30);
  HAL::tft.drawQrCode((char*)"http://192.168.4.1", 48, 55, 5, false);
  HAL::tft.pop();
  xQueueReset(buttonEventQueue);
  bool otaDone = false;
  while (!otaDone) {
    uint8_t prog = ota_get_progress();
    ota_status_t otaStatus = ota_get_status();
    bool uploading = (otaStatus == OTA_STATUS_IN_PROGRESS || otaStatus == OTA_STATUS_SUCCESS);
    /* Progress bar: only while uploading */
    if (uploading) {
      HAL::tft.fill(color(40, 40, 40));
      HAL::tft.stroke(color(40, 40, 40));
      HAL::tft.drawRectangle(20, 190, 200, 10);
      HAL::tft.fill(COLOR_CURSOR);
      HAL::tft.stroke(COLOR_CURSOR);
      HAL::tft.drawRectangle(20, 190, (int16_t)(prog * 2), 10);
    }
    /* Status text: URL when idle, percentage when uploading, error when failed */
    char statusStr[24];
    uint16_t textColor = COLOR_TEXT;
    if (otaStatus == OTA_STATUS_FAILED) { snprintf(statusStr, sizeof(statusStr), "FAILED"); textColor = COLOR_BAD; }
    else if (otaStatus == OTA_STATUS_SUCCESS) { snprintf(statusStr, sizeof(statusStr), "SUCCESS"); textColor = COLOR_GOOD; }
    else if (otaStatus == OTA_STATUS_VERSION_ERR) { snprintf(statusStr, sizeof(statusStr), "BAD VERSION"); textColor = COLOR_BAD; }
    else if (uploading) { snprintf(statusStr, sizeof(statusStr), "%u%%", prog); }
    else { snprintf(statusStr, sizeof(statusStr), "192.168.4.1"); textColor = COLOR_CURSOR; }
    HAL::tft.fill(color(0, 0, 0));
    HAL::tft.stroke(color(0, 0, 0));
    HAL::tft.drawRectangle(0, 203, 240, 37);
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(textColor);
    HAL::tft.drawText(statusStr, (TFT::WIDTH - HAL::tft.textWidth(statusStr)) / 2, 204);
    /* BACK button: hidden while uploading */
    if (!uploading) { drawSelectionPopUp(false, "BACK", ""); }
    HAL::tft.update();
    /* Button input: only when not uploading */
    if (!uploading) {
      if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(500))) {
        if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
          ota_stop_ap();
          otaDone = true;
        }
      }
    } else {
      HAL::delay(POPUP_DELAY);
    }
  }
}
