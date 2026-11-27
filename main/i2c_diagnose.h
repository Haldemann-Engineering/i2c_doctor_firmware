/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef I2C_DIAGNOSE_H
#define I2C_DIAGNOSE_H

#include "globals.h"

#define VDD_USR_MISSING 0.5 // in V
#define VDD_USR_MIN 2.5 // in V
#define VDD_USR_MAX 5.5 // in V
#define V_MIN_PRESENT_VDD_PERCENT 0.1f // V present when >= VDD * X
#define R_OKAY_MIN 200 // in ohm
#define R_OKAY_MAX 50000 // in ohm
#define I_WARN_STD_MODE 0.002f // in A
#define I_MAX_STD_MODE 0.003f // in A (NXP spec limit for Sm = 3mA)
#define I_WARN_FAST_MODE 0.0025f // in A
#define I_MAX_FAST_MODE 0.003f // in A (NXP spec limit for Fm = 3mA)
#define I_WARN_FAST_MODE_PLUS 0.014f // in A
#define I_MAX_FAST_MODE_PLUS 0.02f // in A (NXP spec limit for Fm+ = 20mA)
#define T_RISE_MAX_STD_MODE 1000.0f // max 100kHz (warn when 700-1000ns)
#define T_RISE_MAX_FAST_MODE 300.0f // max 400kHz
#define T_RISE_MAX_FAST_MODE_PLUS 120.0f // max 1MHz
#define T_RISE_GOOD_10K_MODE 8000.0f // (good when <= 8000ns @ 10kHz, ~0.3*tLOW scaled)
#define T_RISE_WARN_10K_MODE 12000.0f // (warn when <= 12000ns @ 10kHz)
#define T_RISE_GOOD_50K_MODE 2000.0f // (good when <= 2000ns @ 50kHz)
#define T_RISE_WARN_50K_MODE 3000.0f // (warn when <= 3000ns @ 50kHz)
#define T_RISE_GOOD_STD_MODE 800.0f // (good when <= 800ns @ 100kHz)
#define T_RISE_WARN_STD_MODE 1200.0f // (warn when <= 1200ns @ 100kHz)
#define T_RISE_GOOD_200K_MODE 600.0f // (good when <= 600ns @ 200kHz)
#define T_RISE_WARN_200K_MODE 900.0f // (warn when <= 900ns @ 200kHz)
#define T_RISE_GOOD_FAST_MODE 250.0f // (good when <= 250ns @ 400kHz)
#define T_RISE_WARN_FAST_MODE 400.0f // (warn when <= 400ns @ 400kHz)
#define T_RISE_GOOD_FAST_MODE_PLUS 100.0f // (good when <= 100ns @ 1MHz)
#define T_RISE_WARN_FAST_MODE_PLUS 160.0f // (warn when <= 160ns @ 1MHz)
#define SCORE_STEPS 10
#define MAX_RECOVER_PULSES 36

typedef struct {
  bool hasVddUsr;
  bool hasVSda, hasVScl;
  bool hasUsrPuSda, hasUsrPuScl;
  bool hasBoardPuSda, hasBoardPuScl; // can only be true when no external pullups present
  bool hasShort;
  bool hasShortSdaGnd, hasShortSclGnd;
  bool hasShortSdaVdd, hasShortSclVdd;
  bool hasShortSdaScl;
  float vddUsr;
  float vSda, vScl;
  float iSda, iScl;
  float rPuMax, rPuMin, rPuSda, rPuScl;
  float tRiseMax, tRiseSda, tRiseScl;
  uint16_t maxSpeed, maxSpeedSda, maxSpeedScl;
  uint8_t deviceCtr;
  int16_t score;
  char rPuStatus[5]; // "GOOD", "HIGH", "LOW", "BAD"
  char rPuSdaStatus[5];
  char rPuSclStatus[5];
  uint16_t rPuMaxColor, rPuSdaColor, rPuSclColor;
  uint16_t iSdaColor, iSclColor;
  uint16_t tRiseMaxColor, tRiseSdaColor, tRiseSclColor;
  uint16_t maxSpeedColor, maxSpeedSdaColor, maxSpeedSclColor;
  char status[20]; // "PERFECT", "GOOD", "OKAY", "WARNING", "ERROR"
  uint16_t statusColor;
  char issues[200];
  char recmdt[30];
  char recmdt2[30];
  char recmdt3[30];
} i2c_diagnose_results_t;

i2c_diagnose_results_t i2c_diagnose();
i2c_diagnose_results_t i2c_measure(); // lightweight: no shorts detection, no scoring
float readVddUsr();
void readI2cVoltage(float *vSdaPtr, float *vSclPtr);
float measureTRiseWithDeltaC(gpio_num_t pin);
void setStatusLEDs(i2c_diagnose_results_t *r);
void setPuStatusLEDs(i2c_diagnose_results_t *r);
void scoreScan(i2c_diagnose_results_t *r, uint8_t deviceCtr);
int8_t recoverI2CBus();

#endif /* I2C_DIAGNOSE_H */



// I²C Spezifikation:

// Mode max Rise Time:
// Standard -> 1000 ns
// Fast -> 300 ns
// Fast Plus -> 120 ns

// Rise Time Bus Zustand
// @ 100kHz
// GOOD: ≤ 700 ns
// WARN: 700–1000 ns
// BAD:  > 1000 ns
// @ 400kHz
// GOOD: ≤ 210 ns
// WARN: 210–300 ns
// BAD:  > 300 ns
// @ 1MHz
// GOOD: ≤ 84 ns
// WARN: 84–120 ns
// BAD:  > 120 ns

// Der I2C-Standard legt eine maximale Buskapazität (CBUS MAX) von 400 pF für den Standardmodus & Fast-Modus
// und gibt 550 pF für Fast Mode Plus an.
// Typische Buskapazität: C_b = 50…400 pF
// R_pu = t_r / (0.8473 * C_b)
// C_b = t_r / (0.8473 * R_pu)

// | Cbus       | Zustand  |
// | ---------- | -------- |
// | <100 pF    | perfekt  |
// | 100–300 pF | gut      |
// | 300–600 pF | kritisch |

// Typisches Kabel: ~50–100 pF pro Meter zusätzlich
// | Kabeltyp       | pF/m      |
// | -------------- | --------- |
// | Flachband      | 100 pF/m  |
// | Twisted Pair   | 50 pF/m   |
// | PCB Leiterbahn | 1–5 pF/cm |

// | Bus Situation   | typische Kapazität |
// | --------------- | ------------------ |
// | Short board     | 50–100pF           |
// | normales System | 200–400pF          |
// | lange Kabel     | 500–1000pF         |
// | kaputter Bus    | >2nF               |

// Die I²C-Spezifikation gibt einen maximalen Low-Pegel-Strom an:
// - Standard-Mode (100 kHz): min. 3 mA
// - Fast-Mode (400 kHz): min. 3 mA
// - Fast-Mode Plus (1 MHz): min. 20 mA
// Das bedeutet, der Slave muss mindestens diesen Strom “sinken” können