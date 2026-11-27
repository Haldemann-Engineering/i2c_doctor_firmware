/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include <math.h>
#include "i2c_diagnose.h"
#include "menu_actions.h"

/* Defines */
#define MIN_LOOP_DELAY 50 // in ms
#define C_WARN 300 // in pF
#define C_ERROR 400 // in pF
#define T_RISE_DEADBAND_NS 5.0f // ignore rise time changes smaller than this
// #define CABLE_PF_PER_M  50
// #define INITIAL_PF_LENGTH_OFFSET 50

/* Structures */
//...

/* Function prototypes */
static float i2c_bus_capacitance_pf(float rise_time_ns, float pullup_ohm);
static void printPullupsStats(const i2c_diagnose_results_t *r, float capSda, float capScl);
// static float i2c_estimate_length_m(float c_pf, float cable_pf_per_m);

/* Global variables */
static const char *TAG = "PULLUPS";

/* Global functions */
void handlePullups(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handlePullups()");

  // analyze pullups loop
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  uint32_t lastPrintTime = 0;
  float d_tRiseSda = -1.0f;
  float d_tRiseScl = -1.0f;
  while(1) {
    i2c_diagnose_results_t results = i2c_measure();
    /* Dead-band filter: only update displayed rise time when change exceeds threshold */
    if (results.tRiseSda > 0) {
      if (d_tRiseSda < 0 || fabsf(results.tRiseSda - d_tRiseSda) > T_RISE_DEADBAND_NS) { d_tRiseSda = results.tRiseSda; }
      results.tRiseSda = d_tRiseSda;
    }
    if (results.tRiseScl > 0) {
      if (d_tRiseScl < 0 || fabsf(results.tRiseScl - d_tRiseScl) > T_RISE_DEADBAND_NS) { d_tRiseScl = results.tRiseScl; }
      results.tRiseScl = d_tRiseScl;
    }

    drawActionScreenTitle("LIVE  PULLUPS", I2C_SPEED_KHZ);
    
    uint8_t X_START = 15;
    uint8_t Y_START = 36;
    uint8_t LINE_H = 28;
    uint8_t X_START_STATUS = 120-1-4;
    uint8_t X_START_STATUS2 = 120-1+64;
    uint8_t lineNr = 0;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.drawText("SDA", X_START_STATUS+4, Y_START+LINE_H*lineNr);
    HAL::tft.drawText("SCL", X_START_STATUS2+4, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("VOLTAGE :", X_START, Y_START+LINE_H*lineNr);
    if (results.hasVSda) { HAL::tft.stroke(COLOR_GOOD); }
    else { HAL::tft.stroke(COLOR_BAD); }
    char vSdaStr[6] = {0}; // "3.33V"
    snprintf(vSdaStr, 6, "%.2fV", results.vSda);
    HAL::tft.drawText(vSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    if (results.hasVScl) { HAL::tft.stroke(COLOR_GOOD); }
    else { HAL::tft.stroke(COLOR_BAD); }
    char vSclStr[8] = {0}; // "3.33V"
    snprintf(vSclStr, 8, "%.2fV", results.vScl);
    HAL::tft.drawText(vSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("RESIST :", X_START, Y_START+LINE_H*lineNr);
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
    HAL::tft.drawText("CURRENT :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.iSdaColor);
    char currentSdaStr[8] = {0}; // "1.25mA"
    snprintf(currentSdaStr, 8, "%.2fmA", results.iSda*1000.0);
    HAL::tft.drawText(currentSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.iSclColor);
    char currentSclStr[8] = {0}; // "1.25mA"
    snprintf(currentSclStr, 8, "%.2fmA", results.iScl*1000.0);
    HAL::tft.drawText(currentSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 4;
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

    lineNr = 5;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("CAPACIT. :", X_START, Y_START+LINE_H*lineNr);
    //TODO: default board capacity herausfinden und abziehen (via calibration?)
    float capSda = i2c_bus_capacitance_pf(results.tRiseSda, results.rPuSda);
    float capScl = i2c_bus_capacitance_pf(results.tRiseScl, results.rPuScl);
    uint16_t capColor = COLOR_CURSOR;
    if (capSda > C_ERROR) { capColor = COLOR_BAD; }
    else if (capSda > C_WARN || capSda < 1.0f) { capColor = COLOR_WARN; }
    HAL::tft.stroke(capColor);
    char capSdaStr[8] = {0}; // "~1000pF"
    if (capSda >= 1000) {
      snprintf(capSdaStr, 8, "~%.1fnF", capSda/1000.0f);
    } else {
      snprintf(capSdaStr, 8, "~%dpF", (int)(capSda));
    }
    HAL::tft.drawText(capSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    if (capScl > C_ERROR) { capColor = COLOR_BAD; }
    else if (capScl > C_WARN || capScl < 1.0f) { capColor = COLOR_WARN; }
    HAL::tft.stroke(capColor);
    char capSclStr[8] = {0}; // "~1000pF"
    if (capScl >= 1000) {
      snprintf(capSclStr, 8, "~%.1fnF", capScl/1000.0f);
    } else {
      snprintf(capSclStr, 8, "~%dpF", (int)(capScl));
    }
    HAL::tft.drawText(capSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    // lineNr = 5;
    // HAL::tft.stroke(COLOR_TEXT);
    // HAL::tft.drawText("CABLE LEN. :", X_START, Y_START+LINE_H*lineNr);
    // float lenSda = i2c_estimate_length_m(capSda, CABLE_PF_PER_M);
    // float lenScl = i2c_estimate_length_m(capScl, CABLE_PF_PER_M);
    // HAL::tft.stroke(COLOR_CURSOR);
    // char lenSdaStr[8] = {0}; // "~0.5m" "~44cm"
    // if (lenSda >= 0.1) { snprintf(lenSdaStr, 8, "~%.1fm", lenSda); }
    // else { snprintf(lenSdaStr, 8, "~%dcm", (int)(lenSda*100)); }
    // HAL::tft.drawText(lenSdaStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    // char lenSclStr[8] = {0}; // "~0.5m" "~44cm"
    // if (lenScl >= 0.1) { snprintf(lenSclStr, 8, "~%.1fm", lenScl); }
    // else { snprintf(lenSclStr, 8, "~%dcm", (int)(lenScl*100)); }
    // HAL::tft.drawText(lenSclStr, X_START_STATUS2, Y_START+LINE_H*lineNr);
    // //HAL::tft.update();

    lineNr = 6;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawLine(X_START_STATUS-8, Y_START+LINE_H*lineNr-4, TFT::WIDTH, Y_START+LINE_H*lineNr-4);
    HAL::tft.stroke(results.rPuSdaColor);
    HAL::tft.drawText(results.rPuSdaStatus, X_START_STATUS, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(results.rPuSclColor);
    HAL::tft.drawText(results.rPuSclStatus, X_START_STATUS2, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    HAL::tft.pop();
    /* UART: print once per second */
    if (HAL::millis() - lastPrintTime >= 1000) {
      printPullupsStats(&results, capSda, capScl);
      lastPrintTime = HAL::millis();
    }
    /* PopUp */
    buttonEvent_t buttonEvent;
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        return;
      }
    }

    HAL::delay(MIN_LOOP_DELAY);
  }
}

/* Static functions */
static void printPullupsStats(const i2c_diagnose_results_t *r, float capSda, float capScl) {
  printf("=== I2C DOCTOR - PULLUPS ===\n");
  printf("V_SDA:       %.2fV    V_SCL:       %.2fV\n", r->vSda, r->vScl);
  printf("R_SDA:       %.2fk    R_SCL:       %.2fk\n", r->rPuSda/1000.0f, r->rPuScl/1000.0f);
  printf("I_SDA:       %.2fmA   I_SCL:       %.2fmA\n", r->iSda*1000.0f, r->iScl*1000.0f);
  printf("T_RISE_SDA:  %.0fns    T_RISE_SCL:  %.0fns\n", r->tRiseSda, r->tRiseScl);
  printf("C_SDA:       ~%dpF   C_SCL:       ~%dpF\n", (int)capSda, (int)capScl);
  printf("STATUS_SDA:  %-6s   STATUS_SCL:  %s\n", r->rPuSdaStatus, r->rPuSclStatus);
  printf("============================\n");
}

static float i2c_bus_capacitance_pf(float rise_time_ns, float pullup_ohm) {
  if (rise_time_ns <= 0 || pullup_ohm <= 0) return 0;
  float tr = rise_time_ns * 1e-9f;
  float C_pf = ((tr / (0.8473f * pullup_ohm)) * 1e12f);
  return C_pf;
}

// static float i2c_estimate_length_m(float C_pf, float cable_pf_per_m) {
//   if (C_pf <= 0) return 0;
//   C_pf -= INITIAL_PF_LENGTH_OFFSET;
//   if (C_pf < 0) C_pf = 0;
//   return (C_pf / cable_pf_per_m); // length
// }
