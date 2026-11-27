/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c.h"
#include "i2c_diagnose.h"
#include "menu_actions.h"

/* Defines */
#define FAKE_DIAGNOSE_DELAY 300 // in ms

/* Structures */
//...

/* Function prototypes */
static void splitIssues(const char *issues, char *issue1, char *issue2, char *issue3, size_t maxLen);
static void printDiagnoseResults(const i2c_diagnose_results_t *r);

/* Global variables */
static const char *TAG = "DIAGNOSE";

/* Global functions */
void handleDiagnose(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleDiagnose()");
  i2c_diagnose_results_t results = i2c_diagnose();
  buttonEvent_t buttonEvent;
  bool selection = false;
  bool hasSelected = false;

  /* Diagnose screen ------------------------------------------ */
  drawActionScreenTitle("DIAGNOSE", Memory::readTargetSpeed());
  printf("I2C diagnose...\n");

  uint8_t X_START = 30;
  uint8_t Y_START = 32;
  uint8_t LINE_H = 30;
  uint8_t X_START_STATUS = 128-1;
  uint8_t lineNr = 0;
  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Checking...", 8, Y_START);
  HAL::tft.update();
  HAL::delay(FAKE_DIAGNOSE_DELAY);

  lineNr = 1;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Voltage", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.update();
  /* check Voltage */
  HAL::delay(FAKE_DIAGNOSE_DELAY);
  if (results.hasVddUsr) {
    drawCheckMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGI(TAG, "Voltage: OK");
    printf("Voltage: OK\n");
  } else {
    drawCrossMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGW(TAG, "Voltage: ERROR");
    printf("Voltage: ERROR\n");
  }
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("No shorts", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.update();
  HAL::delay(FAKE_DIAGNOSE_DELAY);
  if (results.hasVddUsr) {
    if (!results.hasShort) {
      drawCheckMark(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGI(TAG, "No shorts: OK");
      printf("No shorts: OK\n");
    } else {
      drawCrossMark(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGW(TAG, "No shorts: ERROR");
      printf("No shorts: ERROR\n");
    }
  } else {
    drawCrossMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGW(TAG, "No Shorts: ERROR");
    printf("No Shorts: ERROR\n");
  }
  //HAL::tft.update();

  lineNr = 3;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Pullups", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.update();
  /* check Pullups */
  HAL::delay(FAKE_DIAGNOSE_DELAY);
  if (!results.hasShort && results.hasVSda && results.hasVScl) {
    if (results.rPuSdaColor == COLOR_GOOD && results.rPuSclColor == COLOR_GOOD) {
      drawCheckMark(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGI(TAG, "Pullups: OK");
      printf("Pullups: OK\n");
    } else {
      drawHazard(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGW(TAG, "Pullups: WARNING");
      printf("Pullups: WARNING\n");
    }
  } else {
    drawCrossMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGW(TAG, "Pullups: ERROR");
    printf("Pullups: ERROR\n");
  }
  //HAL::tft.update();

  lineNr = 4;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Speed", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.update();
  HAL::delay(FAKE_DIAGNOSE_DELAY);
  if (!results.hasShort && results.hasVSda && results.hasVScl) {
    if (results.tRiseMaxColor == COLOR_GOOD) {
      drawCheckMark(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGI(TAG, "Speed: OK");
      printf("Speed: OK\n");
    } else {
      drawHazard(X_START_STATUS, Y_START+LINE_H*lineNr);
      ESP_LOGW(TAG, "Speed: WARNING");
      printf("Speed: WARNING\n");
    }
  } else {
    drawCrossMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGW(TAG, "Speed: ERROR");
    printf("Speed: ERROR\n");
  }
  //HAL::tft.update();

  lineNr = 5;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Devices", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.update();
  /* Scan devices */
  uint8_t deviceCtr = 0;
  if (!results.hasShort && results.hasVSda && results.hasVScl) {
    uint8_t dots = 0;
    uint8_t firstFoundAddr = 0;
    HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
    HAL::i2cEnable(1);
    HAL::delay(1);
    ESP_LOGI(TAG, "I2C scan...");
    printf("I2C scan...\n");
    printf("    00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
    for (uint8_t row = 0; row <= 0x70; row += 16) { // (takes ~2320ms)
      printf("%02X: ", row);
      for (uint8_t col = 0; col < 16; col++) {
        uint8_t addr = row + col;
        if (addr < 0x03 || addr > 0x77) {
          printf("   "); // reserved addresses
          continue;
        } else {
          if (i2c_probe(addr) == ESP_OK) {
            printf("%02X ", addr);
            deviceCtr++;
            if (!firstFoundAddr) { firstFoundAddr = addr; }
          } else {
            printf("-- ");
          }
        }
      }
      printf("\n");
      if (row > 0 && (row/16)%2 == 0) {
        HAL::tft.drawText(".", X_START+HAL::tft.textWidth("Devices ")+dots*8, Y_START+LINE_H*lineNr);
        HAL::tft.update();
        dots++;
      }
    }
    ESP_LOGI(TAG, "I2C scan finished!");
    HAL::i2cEnable(0);
    /* Set global address to first found device */
    if (firstFoundAddr) {
      global_addrNibbles = byteToNibbles(firstFoundAddr);
    }
    HAL::delay(1);
  } else {
    HAL::delay(FAKE_DIAGNOSE_DELAY); // only make a short delay when not scanning
  }
  scoreScan(&results, deviceCtr); // this is the only way to get score from 90% to 100%

  if (deviceCtr > 0) {
    drawCheckMark(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGI(TAG, "Devices: OK");
  } else {
    drawHazard(X_START_STATUS, Y_START+LINE_H*lineNr);
    ESP_LOGW(TAG, "Devices: WARN");
  }
  HAL::tft.update();

  HAL::tft.pop();

  HAL::delay(FAKE_DIAGNOSE_DELAY*2);

  /* UART export */
  printDiagnoseResults(&results);

  /* Diagnose results ------------------------------ */
  drawActionScreenTitle("DIAGNOSE  RESULTS");

  HAL::tft.push();
  HAL::tft.textFont(FONT_TEXT);
  X_START = 15;
  Y_START = 36;
  LINE_H = 28;
  X_START_STATUS = 120-1;
  lineNr = 0;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("STATUS :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.stroke(results.statusColor);
  HAL::tft.drawText(results.status, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 1;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("DEVICES :", X_START, Y_START+LINE_H*lineNr);
  char deviceCtrStr[4] = {0};
  snprintf(deviceCtrStr, 4, "%u", results.deviceCtr);
  HAL::tft.stroke((results.deviceCtr > 0) ? COLOR_GOOD : COLOR_WARN);
  HAL::tft.drawText(deviceCtrStr, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 2;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("PULLUPS :", X_START, Y_START+LINE_H*lineNr);
  char pullupsStr[20] = {0}; // "GOOD  (~4.7k)"
  float rPu = (strcmp(results.rPuStatus, "LOW") == 0 ? results.rPuMin : results.rPuMax);
  if (rPu >= 1000000.0f) {
    snprintf(pullupsStr, 20, "%s  (~%.1fM)", results.rPuStatus, rPu/1000000.0f);
  } else {
    snprintf(pullupsStr, 20, "%s  (~%.1fk)", results.rPuStatus, rPu/1000.0f);
  }
  HAL::tft.stroke(results.rPuMaxColor);
  HAL::tft.drawText(pullupsStr, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 3;
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText( "RCM SPEED:", X_START, Y_START+LINE_H*lineNr);
  char maxSpeedStr[20] = {0};
  if (results.maxSpeed >= 1000) {
    snprintf(maxSpeedStr, 20, "%.1fMHz", (float)(results.maxSpeed)/1000.0);
  } else {
    snprintf(maxSpeedStr, 20, "%ukHz", results.maxSpeed);
  }
  HAL::tft.stroke(results.maxSpeedColor);
  HAL::tft.drawText(maxSpeedStr, X_START_STATUS, Y_START+LINE_H*lineNr);
  //HAL::tft.update();

  lineNr = 4;
  uint8_t y_offset = 8;
  char scoreStr[9] = {0}; // "-32768 %"
  snprintf(scoreStr, 9, "%d %%", results.score);
  char scoreTextStr[17] = {0}; // "SCORE:  -32768 %"
  snprintf(scoreTextStr, 17, "SCORE:  %d %%", results.score);
  HAL::tft.textFont(FONT_TITLE_BIG);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("SCORE:", (TFT::WIDTH - HAL::tft.textWidth(scoreTextStr))/2, Y_START+LINE_H*lineNr+y_offset);
  HAL::tft.stroke(results.statusColor);
  HAL::tft.drawText(scoreStr, (TFT::WIDTH - HAL::tft.textWidth(scoreTextStr))/2+HAL::tft.textWidth("SCORE:  "), Y_START+LINE_H*lineNr+y_offset);
  HAL::tft.noFill();
  HAL::tft.stroke(COLOR_TEXT);
  /* drawRectangleRounded(...) */
  uint8_t o = 2;
  uint8_t r = 4;
  uint8_t x = (TFT::WIDTH - HAL::tft.textWidth(scoreTextStr))/2-4-o;
  uint8_t y = Y_START+LINE_H*lineNr+y_offset-o;
  uint8_t w = HAL::tft.textWidth(scoreTextStr)+8+2*o;
  uint8_t h = 32+6+2*o;
  HAL::tft.drawLine(x,y+r,x,y+h-r); // left
  HAL::tft.drawLine(x,y+r,x+r,y);
  HAL::tft.drawLine(x+r,y,x+w-r,y); // top
  HAL::tft.drawLine(x+w-r,y,x+w,y+r);
  HAL::tft.drawLine(x+w,y+r,x+w,y+h-r); // right
  HAL::tft.drawLine(x+w,y+h-r,x+w-r,y+h);
  HAL::tft.drawLine(x+r,y+h,x+w-r,y+h); // bottom
  HAL::tft.drawLine(x,y+h-r,x+r,y+h);
  //HAL::tft.update();

  HAL::tft.pop();

  /* Skip details when major issue detected */
  if (!results.hasShort && results.hasVSda && results.hasVScl) {

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "DETAILS");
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

    /* Diagnose details ------------------------------ */
    drawActionScreenTitle("DIAGNOSE  DETAILS");

    HAL::tft.push();

    X_START = 15;
    Y_START = 32;
    LINE_H = 28;
    X_START_STATUS = 120-1-4;
    uint8_t X_START_STATUS2 = 120-1+64;
    lineNr = 0;
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("SDA", X_START_STATUS+4, Y_START+LINE_H*lineNr);
    HAL::tft.drawText("SCL", X_START_STATUS2+4, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("VOLTAGE :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.hasVSda ? COLOR_GOOD : COLOR_BAD);
    char vSdaStr[6] = {0}; // "3.33V"
    snprintf(vSdaStr, 6, "%.2fV", results.vSda);
    HAL::tft.drawText(vSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.hasVScl ? COLOR_GOOD : COLOR_BAD);
    char vSclStr[8] = {0}; // "3.33V"
    snprintf(vSclStr, 8, "%.2fV", results.vScl);
    HAL::tft.drawText(vSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("PULLUPS :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.rPuSdaColor);
    char rPuSdaStr[8] = {0}; // "100.00k"
    if (results.rPuSda >= 1000000.0f) {
      snprintf(rPuSdaStr, 8, "%.2fM", results.rPuSda/1000000.0f);
    } else {
      snprintf(rPuSdaStr, 8, "%.2fk", results.rPuSda/1000.0f);
    }
    HAL::tft.drawText(rPuSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.rPuSclColor);
    char rPuSclStr[8] = {0}; // "100.00k"
    if (results.rPuScl >= 1000000.0f) {
      snprintf(rPuSclStr, 8, "%.2fM", results.rPuScl/1000000.0f);
    } else {
      snprintf(rPuSclStr, 8, "%.2fk", results.rPuScl/1000.0f);
    }
    HAL::tft.drawText(rPuSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("RISE TIME :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.tRiseSdaColor);
    char tRiseSdaStr[8] = {0}; // "~1000ns"
    if (results.tRiseSda >= 1000) {
      snprintf(tRiseSdaStr, 8, "~%.1fus", results.tRiseSda/1000.0f);
    } else {
      snprintf(tRiseSdaStr, 8, "~%dns", (int)(results.tRiseSda));
    }
    HAL::tft.drawText(tRiseSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.tRiseSclColor);
    char tRiseSclStr[8] = {0}; // "~1000ns"
    if (results.tRiseScl >= 1000) {
      snprintf(tRiseSclStr, 8, "~%.1fus", results.tRiseScl/1000.0f);
    } else {
      snprintf(tRiseSclStr, 8, "~%dns", (int)(results.tRiseScl));
    }
    HAL::tft.drawText(tRiseSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 4;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("MAX SPEED:", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.maxSpeedSdaColor);
    char maxSpeedSdaStr[8] = {0}; // "400kHz" "3.6MHz"
    if (results.maxSpeedSda >= 1000) {
      snprintf(maxSpeedSdaStr, 8, "%.1fMHz", (float)(results.maxSpeedSda)/1000.0);
    } else {
      snprintf(maxSpeedSdaStr, 8, "%ukHz", results.maxSpeedSda);
    }
    HAL::tft.drawText(maxSpeedSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.maxSpeedSclColor);
    char maxSpeedSclStr[8] = {0}; // "400kHz" "3.6MHz"
    if (results.maxSpeedScl >= 1000) {
      snprintf(maxSpeedSclStr, 8, "%.1fMHz", (float)(results.maxSpeedScl)/1000.0);
    } else {
      snprintf(maxSpeedSclStr, 8, "%ukHz", results.maxSpeedScl);
    }
    HAL::tft.drawText(maxSpeedSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 5;
    uint8_t X_ISSUE_OFFSET = 20;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("ISSUES :", X_START, Y_START+LINE_H*lineNr);
    if (strlen(results.issues) == 0) {
      HAL::tft.stroke(COLOR_GOOD);
      HAL::tft.drawText("None", X_START_STATUS, Y_START+LINE_H*lineNr);
    } else {
      HAL::tft.stroke(results.statusColor == COLOR_BAD ? COLOR_BAD : COLOR_WARN);
      char issue1[30] = {0};
      char issue2[30] = {0};
      char issue3[30] = {0};
      splitIssues(results.issues, issue1, issue2, issue3, 30);
      HAL::tft.drawText(issue1, X_START_STATUS-X_ISSUE_OFFSET, Y_START+LINE_H*lineNr);
      HAL::tft.drawText(issue2, X_START_STATUS-X_ISSUE_OFFSET, Y_START+LINE_H*lineNr+16);
      // HAL::tft.drawText(issue3, X_START_STATUS-X_ISSUE_OFFSET, Y_START+LINE_H*lineNr+16+16);
    }
    //HAL::tft.update();

    HAL::tft.pop();

  } // Skip details if

  /* Skip recommendations when no recommendation available */
  if (strlen(results.recmdt) > 0) {

    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    selection = true;
    hasSelected = false;
    while (!hasSelected) {
      drawSelectionPopUp(selection, "BACK", "RECMDT");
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

    /* Recommendations -------------------------------------- */
    drawActionScreenTitle("RECOMMENDATION");

    HAL::tft.push();

    Y_START = (strlen(results.recmdt3) > 0 ? 20 : 36);
    LINE_H = 28;
    lineNr = 1;
    HAL::tft.textFont(FONT_TEXT_BIG);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("***", (TFT::WIDTH - HAL::tft.textWidth("***"))/2, Y_START+LINE_H*lineNr);
    lineNr = 2;
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawText(results.recmdt, (TFT::WIDTH - HAL::tft.textWidth(results.recmdt))/2, Y_START+LINE_H*lineNr);
    lineNr = 3;
    if (strlen(results.recmdt2) > 0) {
      HAL::tft.drawText(results.recmdt2, (TFT::WIDTH - HAL::tft.textWidth(results.recmdt2))/2, Y_START+LINE_H*lineNr);
      if (strlen(results.recmdt3) > 0) {
        lineNr = 4;
        HAL::tft.drawText(results.recmdt3, (TFT::WIDTH - HAL::tft.textWidth(results.recmdt3))/2, Y_START+LINE_H*lineNr);
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText("***", (TFT::WIDTH - HAL::tft.textWidth("***"))/2, Y_START+LINE_H*(lineNr+1)+8);
      } else {
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.drawText("***", (TFT::WIDTH - HAL::tft.textWidth("***"))/2, Y_START+LINE_H*(lineNr+1)+8);
      }
    } else {
      HAL::tft.stroke(COLOR_TEXT);
      HAL::tft.drawText("***", (TFT::WIDTH - HAL::tft.textWidth("***"))/2, Y_START+LINE_H*lineNr+8);
    }
    //HAL::tft.update();

    HAL::tft.pop();

  } // Skip recommendations if

  /* PopUp */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  hasSelected = false;
  while (!hasSelected) {
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        hasSelected = true;
      }
    }
  }
}

/* Static functions */
static void printDiagnoseResults(const i2c_diagnose_results_t *r) {
  printf("=== I2C DOCTOR - DIAGNOSE ===\n");
  printf("VDD_USR:     %.2fV\n", r->vddUsr);
  printf("V_SDA:       %.2fV    V_SCL:       %.2fV\n", r->vSda, r->vScl);
  printf("I_SDA:       %.2fmA   I_SCL:       %.2fmA\n", r->iSda*1000.0f, r->iScl*1000.0f);
  printf("R_SDA:       %.2fk    R_SCL:       %.2fk\n", r->rPuSda/1000.0f, r->rPuScl/1000.0f);
  float rPu = (strcmp(r->rPuStatus, "LOW") == 0 ? r->rPuMin : r->rPuMax);
  printf("R_STATUS:    %s  (~%.2fk)\n", r->rPuStatus, rPu/1000.0f);
  printf("T_RISE_SDA:  %.0fns    T_RISE_SCL:  %.0fns\n", r->tRiseSda, r->tRiseScl);
  printf("F_SDA:       %ukHz   F_SCL:       %ukHz\n", r->maxSpeedSda, r->maxSpeedScl);
  printf("MAX_SPEED:   %ukHz\n", r->maxSpeed);
  printf("SHORTS:      %s\n", r->hasShort ? "DETECTED" : "None");
  printf("DEVICES:     %u\n", r->deviceCtr);
  printf("SCORE:       %d%%\n", r->score);
  printf("STATUS:      %s\n", r->status);
  printf("ISSUES:      %s\n", strlen(r->issues) > 0 ? r->issues : "None");
  if (strlen(r->recmdt) > 0) {
    if (strlen(r->recmdt3) > 0) {
      printf("RECMDT:      %s %s %s\n", r->recmdt, r->recmdt2, r->recmdt3);
    } else {
      printf("RECMDT:      %s %s\n", r->recmdt, r->recmdt2);
    }
  }
  printf("=============================\n");
}
static void splitIssues(const char *issues, char *issue1, char *issue2, char *issue3, size_t maxLen) {
  // Suche erstes ';'
  int splitPos1 = -1;
  for(int i = 0; i < maxLen; i++) {
    if(issues[i] == ';') {
      splitPos1 = i + 2; // include ';' and ' '
      break;
    }
  }
  if(splitPos1 == -1) splitPos1 = maxLen;
  int len1 = splitPos1 - 2; // do not copy ';' and ' '
  memcpy(issue1, issues, len1);
  issue1[len1] = '\0';
  // Suche zweites ';'
  int splitPos2 = -1;
  for(int i = splitPos1; i < splitPos1+maxLen; i++) {
    if(issues[i] == ';') {
      splitPos2 = i + 2; // include ';' and ' '
      break;
    }
  }
  if(splitPos2 == -1) splitPos2 = splitPos1+maxLen;
  int len2 = splitPos2 - splitPos1 - 2; // do not copy ';' and ' '
  memcpy(issue2, issues + splitPos1, len2);
  issue2[len2] = '\0';
  // Suche drittes ';'
  int splitPos3 = -1;
  for(int i = splitPos2; i < splitPos2+maxLen; i++) {
    if(issues[i] == ';') {
      splitPos3 = i + 2; // include ';' and ' '
      break;
    }
  }
  if(splitPos3 == -1) splitPos3 = splitPos2+maxLen;
  int len3 = splitPos3 - splitPos2 - 2; // do not copy ';' and ' '
  memcpy(issue3, issues + splitPos2, len3);
  issue3[len3] = '\0';
}
