/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c_diagnose.h"

/* Defines */
#define R_I2C 100.0f // series resistor to SDA/SCL_USR
#define R_T_RISE 100.0f // series resistor to T_RISE_SDA/SCL
#define R1_ADC 10000.0f // 10k
#define R2_ADC 10000.0f // 10k
#define C_ADC 0.0000001f // 100nF
#define EN_ADC_DELAY (5000.0f*(R1_ADC+R2_ADC)*C_ADC) // in ms (Vadc @ 5tau = 5*R*C)
#define DIV_FACTOR_ADC_V_I2C 2.0f // 1/(R2/(R1+R2)) = 1/(10k/20k) = 2
#define DIV_FACTOR_ADC_VDD_USR 2.0f // 1/(R2/(R1+R2)) = 1/(100k/200k) = 2
#define R_PU_HYSTERESIS 500 // in ohm
#define IO_EXP_C1_DATA     0x02  // 100 pF (IO1)
#define IO_EXP_C2_DATA     0x04  // 470 pF (IO2)
#define DELTA_C1_PF        100.0f
#define DELTA_C2_PF        470.0f
#define DELTA_C_MIN_NS     100.0f
#define E12_COUNT 25
static const uint16_t E12_TABLE[E12_COUNT] = {
  220, 270, 330, 390, 470, 560, 680, 820,
  1000, 1200, 1500, 1800, 2200, 2700, 3300, 3900, 4700, 5600, 6800, 8200,
  10000, 12000, 15000, 18000, 22000
};

/* Structures */
typedef struct {
  float measured;
  float expected;
} caliPoint_t;

typedef struct {
  float tGood;
  float tWarn;
} tRiseThresholds_t;

typedef struct {
  float iWarn;
  float iMax;
} iThresholds_t;

/* Function prototypes */
static void fmtE12(char *buf, size_t len, uint16_t val, bool up);
static uint16_t snapE12Down(float r);
static uint16_t snapE12Up(float r);
static void initDefaultResults(i2c_diagnose_results_t *r);
static void readI2cVoltageAndPullups(i2c_diagnose_results_t *r);
static float calibrateVAdcSda(float vddUsr, float vAdcSda);
static float calibrateVAdcScl(float vddUsr, float vAdcScl);
static float linearInterpolation(float measured, caliPoint_t *table, int count);
static void readI2cRiseTime(i2c_diagnose_results_t *r);
static float calibrateTRiseSda(float tRiseSda, float rPuSda);
static float calibrateTRiseScl(float tRiseScl, float rPuScl);
static float calibrateTRiseDeltaCSda(float tRiseDeltaC);
static float calibrateTRiseDeltaCScl(float tRiseDeltaC);
static void calcI2CMaxSpeed(i2c_diagnose_results_t *r, uint16_t targetSpeed);
static uint16_t calcMaxSpeedKHz(float tRise_ns);
static const tRiseThresholds_t *getTRiseThresholds(uint16_t targetSpeed);
static const iThresholds_t *getIThresholds(uint16_t targetSpeed);
static bool checkVdd(i2c_diagnose_results_t *r);
static void detectExternalPullups(i2c_diagnose_results_t *r);
static bool checkShortsGndVdd(i2c_diagnose_results_t *r);
static bool checkShortSdaScl(i2c_diagnose_results_t *r);
static const char *puRecmdt2(uint16_t targetSpeed);
static bool checkPullupVoltages(i2c_diagnose_results_t *r, uint16_t targetSpeed);
static void scoreOneTRise(float tRise, float tGood, float tWarn, const char *lineName, uint16_t *colorOut, i2c_diagnose_results_t *r);
static void scoreRiseTime(i2c_diagnose_results_t *r, uint16_t targetSpeed);
static uint16_t evalTRiseColor(float tRise, float tRiseGood, float tRiseWarn);
static uint16_t evalCurrentColor(float current, float iWarn, float iMax);
static void scoreCurrent(i2c_diagnose_results_t *r, uint16_t targetSpeed);
static void finalizeStatus(i2c_diagnose_results_t *r);
static void finalizePuStatus(i2c_diagnose_results_t *r);

/* Global variables */
static const char *TAG = "I2C_DIAGNOSE";

/* Global functions */
i2c_diagnose_results_t i2c_diagnose() {
  ESP_LOGI(TAG, "--- i2c_diagnose() ---");
  i2c_diagnose_results_t results = {};
  initDefaultResults(&results);
  /* Check HW */
  if (!checkVdd(&results)) {            setStatusLEDs(&results); return results; } // early return
  detectExternalPullups(&results);
  if (global_faultTaskFaultsInjectedCtr == 0) { // only check for shorts when no faults injected (due to using the same GPIOs)
    if (checkShortsGndVdd(&results)) {  setStatusLEDs(&results); return results; } // early return
    if (checkShortSdaScl(&results)) {   setStatusLEDs(&results); return results; } // early return
  }
  uint16_t targetSpeed = Memory::readTargetSpeed();
  if (checkPullupVoltages(&results, targetSpeed)) {  setStatusLEDs(&results); return results; } // early return
  readI2cRiseTime(&results);
  ESP_LOGI(TAG, "tRiseSda = %.2f ns, tRiseScl = %.2f ns", results.tRiseSda, results.tRiseScl);
  calcI2CMaxSpeed(&results, targetSpeed);
  /* Calculate max sink current */
  results.iSda = results.vddUsr / results.rPuSda;
  results.iScl = results.vddUsr / results.rPuScl;
  /* Score results */
  scoreCurrent(&results, targetSpeed);
  scoreRiseTime(&results, targetSpeed);
  finalizeStatus(&results);
  finalizePuStatus(&results);
  setStatusLEDs(&results);
  return results;
}

i2c_diagnose_results_t i2c_measure() {
  ESP_LOGI(TAG, "--- i2c_measure() ---");
  i2c_diagnose_results_t results = {};
  initDefaultResults(&results);
  /* Need valid VDD to calculate pullup resistance (avoids division by zero) */
  results.vddUsr = readVddUsr();
  results.hasVddUsr = (results.vddUsr >= VDD_USR_MIN && results.vddUsr <= VDD_USR_MAX);
  if (!results.hasVddUsr) { setPuStatusLEDs(&results); return results; } // early return
  /* Measure voltages and pullup resistances */
  detectExternalPullups(&results); // required to subtract 100Ω series resistors (when external pullups)
  readI2cVoltageAndPullups(&results);
  /* Measure rise times */
  readI2cRiseTime(&results);
  /* Calculate max sink current */
  if (results.hasVSda) { results.iSda = results.vddUsr / results.rPuSda; }
  if (results.hasVScl) { results.iScl = results.vddUsr / results.rPuScl; }
  /* Set colors based on target speed thresholds etc. */
  uint16_t targetSpeed = Memory::readTargetSpeed();
  const tRiseThresholds_t *trTh = getTRiseThresholds(targetSpeed);
  const iThresholds_t     *iTh  = getIThresholds(targetSpeed);
  if (results.hasVSda) {
    /* Set rPuSdaColor to GOOD when rPu in range */
    if (results.rPuSda >= R_OKAY_MIN && results.rPuSda <= R_OKAY_MAX) { results.rPuSdaColor = COLOR_GOOD; }
    /* Override rPuSdaColor when riseTime or current is bad */
    results.tRiseSdaColor = evalTRiseColor(results.tRiseSda, trTh->tGood, trTh->tWarn);
    if (results.rPuSdaColor != COLOR_BAD) { results.rPuSdaColor = results.tRiseSdaColor; }
    results.iSdaColor = evalCurrentColor(results.iSda, iTh->iWarn, iTh->iMax);
    if (results.tRiseSdaColor == COLOR_GOOD && results.iSdaColor == COLOR_WARN) { results.rPuSdaColor = COLOR_WARN; }
    if (results.iSdaColor == COLOR_BAD) { results.rPuSdaColor = COLOR_BAD; }
  }
  if (results.hasVScl) {
    /* Set rPuSclColor to GOOD when rPu in range */
    if (results.rPuScl >= R_OKAY_MIN && results.rPuScl <= R_OKAY_MAX) { results.rPuSclColor = COLOR_GOOD; }
    /* Override rPuSclColor when riseTime or current is bad */
    results.tRiseSclColor = evalTRiseColor(results.tRiseScl, trTh->tGood, trTh->tWarn);
    if (results.rPuSclColor != COLOR_BAD) { results.rPuSclColor = results.tRiseSclColor; }
    results.iSclColor = evalCurrentColor(results.iScl, iTh->iWarn, iTh->iMax);
    if (results.tRiseSclColor == COLOR_GOOD && results.iSclColor == COLOR_WARN) { results.rPuSclColor = COLOR_WARN; }
    if (results.iSclColor == COLOR_BAD) { results.rPuSclColor = COLOR_BAD; }
  }
  finalizePuStatus(&results);
  setPuStatusLEDs(&results);
  return results;
}

float readVddUsr() {
  float vddUsr = HAL::measureGPIOVoltage(GPIO_ADC_VDD_USR, 100);
  return vddUsr * DIV_FACTOR_ADC_VDD_USR;
}

void readI2cVoltage(float *vSdaPtr, float *vSclPtr) {
  HAL::adcEnable(1);
  HAL::delay(EN_ADC_DELAY);
  float vAdcSda = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100);
  float vAdcScl = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100);
  HAL::adcEnable(0);
  if (vSdaPtr != NULL) { *vSdaPtr = vAdcSda * DIV_FACTOR_ADC_V_I2C; }
  if (vSclPtr != NULL) { *vSclPtr = vAdcScl * DIV_FACTOR_ADC_V_I2C; }
}

void setStatusLEDs(i2c_diagnose_results_t *r) {
  HAL::writeGPIO(GPIO_LED_R, (r->statusColor == COLOR_BAD));
  HAL::writeGPIO(GPIO_LED_Y, (r->statusColor == COLOR_WARN));
}

void setPuStatusLEDs(i2c_diagnose_results_t *r) {
  HAL::writeGPIO(GPIO_LED_R, (r->rPuSdaColor == COLOR_BAD || r->rPuSclColor == COLOR_BAD));
  HAL::writeGPIO(GPIO_LED_Y, (r->rPuSdaColor == COLOR_WARN || r->rPuSclColor == COLOR_WARN));
}

void scoreScan(i2c_diagnose_results_t *r, uint8_t deviceCtr) {
  r->deviceCtr = deviceCtr;
  if (r->deviceCtr > 0) {
    r->score += SCORE_STEPS; // any device(s) found
    if (r->score >= 100) { // only change status from "GOOD" to "PERFECT"
      r->score = 100;
      strncpy(r->status, "PERFECT", sizeof(r->status));
      r->statusColor = COLOR_GOOD;
    }
  } else {
    strncat(r->issues, "No devices found; ", sizeof(r->issues)-strlen(r->issues)-1);
    if (strlen(r->recmdt) == 0) {
      strncpy(r->recmdt, "Connect a device", sizeof(r->recmdt));
      strncpy(r->recmdt2, "( or check its pins )", sizeof(r->recmdt2));
    }
  }
}

int8_t recoverI2CBus() {
  int8_t releasedAtPulse = -1;
  HAL::initGPIO(GPIO_I2C_SDA, HAL::INPUT_OUTPUT_OD);
  HAL::initGPIO(GPIO_I2C_SCL, HAL::OUTPUT_OD);
  HAL::writeGPIO(GPIO_I2C_SDA, 1);
  HAL::writeGPIO(GPIO_I2C_SCL, 1);
  esp_rom_delay_us(5);
  /* Generate 9 to MAX clock pulses */
  for(uint8_t pulse = 1; pulse <= MAX_RECOVER_PULSES; pulse++) {
    HAL::writeGPIO(GPIO_I2C_SCL, 0);
    esp_rom_delay_us(5); // ~100 kHz
    HAL::writeGPIO(GPIO_I2C_SCL, 1);
    esp_rom_delay_us(5);
    if (releasedAtPulse == -1 && HAL::readGPIO(GPIO_I2C_SDA)) {
      releasedAtPulse = (int8_t)(pulse);
    }
    if (pulse >= 9 && releasedAtPulse != -1) { break; }
  }
  // send STOP
  HAL::writeGPIO(GPIO_I2C_SCL, 0); // pull low again to prevent pseudo START bit
  esp_rom_delay_us(5);
  HAL::writeGPIO(GPIO_I2C_SDA, 0);
  esp_rom_delay_us(5);
  HAL::writeGPIO(GPIO_I2C_SCL, 1);
  esp_rom_delay_us(5);
  HAL::writeGPIO(GPIO_I2C_SDA, 1);
  HAL::delay(10);
  HAL::initGPIO(GPIO_I2C_SDA, HAL::INPUT);
  HAL::initGPIO(GPIO_I2C_SCL, HAL::INPUT);
  return releasedAtPulse;
}

/* Static functions */
static void initDefaultResults(i2c_diagnose_results_t *r) {
  r->iSdaColor        = COLOR_GOOD; // default GOOD to not show "HIGH" in PULLUPS when no voltage
  r->iSclColor        = COLOR_GOOD; // default GOOD to not show "HIGH" in PULLUPS when no voltage
  r->rPuMaxColor      = COLOR_BAD;
  r->rPuSdaColor      = COLOR_BAD;
  r->rPuSclColor      = COLOR_BAD;
  r->tRiseMaxColor    = COLOR_BAD;
  r->tRiseSdaColor    = COLOR_BAD;
  r->tRiseSclColor    = COLOR_BAD;
  r->maxSpeedColor    = COLOR_BAD;
  r->maxSpeedSdaColor = COLOR_BAD;
  r->maxSpeedSclColor = COLOR_BAD;
  r->statusColor      = COLOR_BAD;
  r->score = 0;
  strncpy(r->rPuStatus, "?", sizeof(r->rPuStatus));
  strncpy(r->rPuSdaStatus, "?", sizeof(r->rPuSdaStatus));
  strncpy(r->rPuSclStatus, "?", sizeof(r->rPuSclStatus));
}

static const tRiseThresholds_t* getTRiseThresholds(uint16_t targetSpeed) {
  static const tRiseThresholds_t thresholds[] = {
    { T_RISE_GOOD_10K_MODE,       T_RISE_WARN_10K_MODE       }, // 10kHz
    { T_RISE_GOOD_50K_MODE,       T_RISE_WARN_50K_MODE       }, // 50kHz
    { T_RISE_GOOD_STD_MODE,       T_RISE_WARN_STD_MODE       }, // 100kHz
    { T_RISE_GOOD_200K_MODE,      T_RISE_WARN_200K_MODE      }, // 200kHz
    { T_RISE_GOOD_FAST_MODE,      T_RISE_WARN_FAST_MODE      }, // 400kHz
    { T_RISE_GOOD_FAST_MODE_PLUS, T_RISE_WARN_FAST_MODE_PLUS }, // 1MHz
  };
  uint8_t idx = 2;
  if (targetSpeed >= 1000) { idx = 5; }
  else if (targetSpeed >= 400) { idx = 4; }
  else if (targetSpeed >= 200) { idx = 3; }
  else if (targetSpeed >= 100) { idx = 2; }
  else if (targetSpeed >= 50) { idx = 1; }
  else { idx = 0; }
  return &thresholds[idx];
}

static const iThresholds_t* getIThresholds(uint16_t targetSpeed) {
  static const iThresholds_t thresholds[] = {
    { I_WARN_STD_MODE,       I_MAX_STD_MODE       }, // 100kHz
    { I_WARN_FAST_MODE,      I_MAX_FAST_MODE      }, // 400kHz
    { I_WARN_FAST_MODE_PLUS, I_MAX_FAST_MODE_PLUS }, // 1MHz
  };
  uint8_t idx = 0;
  if (targetSpeed >= 1000) { idx = 2; }
  else if (targetSpeed >= 400) { idx = 1; }
  return &thresholds[idx];
}

/* Returns false if VDD is invalid (caller should early-return) */
static bool checkVdd(i2c_diagnose_results_t *r) {
  r->vddUsr = readVddUsr();
  ESP_LOGI(TAG, "vddUsr = %.2f V", r->vddUsr);
  r->hasVddUsr = (r->vddUsr >= VDD_USR_MIN && r->vddUsr <= VDD_USR_MAX);
  if (r->vddUsr < VDD_USR_MISSING) {
    strncpy(r->status, "VDD missing",      sizeof(r->status));
    strncpy(r->issues, "VDD missing; ",    sizeof(r->issues));
    strncpy(r->recmdt, "Add or enable VDD", sizeof(r->recmdt));
    strncpy(r->recmdt2, "( 3 - 5V )",   sizeof(r->recmdt2));
    return false;
  } else if (r->vddUsr < VDD_USR_MIN) {
    strncpy(r->status, "VDD too low",   sizeof(r->status));
    strncpy(r->issues, "VDD too low; ", sizeof(r->issues));
    strncpy(r->recmdt, "Increase VDD",  sizeof(r->recmdt));
    strncpy(r->recmdt2, "( >= 3V )",  sizeof(r->recmdt2));
    return false;
  } else if (r->vddUsr > VDD_USR_MAX) {
    strncpy(r->status, "VDD too high",   sizeof(r->status));
    strncpy(r->issues, "VDD too high; ", sizeof(r->issues));
    strncpy(r->recmdt, "Reduce VDD",     sizeof(r->recmdt));
    strncpy(r->recmdt2, "( <= 5V )",    sizeof(r->recmdt2));
    return false;
  }
  r->score += SCORE_STEPS; // VDD_USR present
  return true;
}

static void detectExternalPullups(i2c_diagnose_results_t *r) {
  /* Disable board pullups and check if external ones hold the lines HIGH */
  HAL::writeGPIO(GPIO_EN_PULLUPS, 0);
  float vSda = 0, vScl = 0;
  readI2cVoltage(&vSda, &vScl);
  float vMinPresent = V_MIN_PRESENT_VDD_PERCENT * r->vddUsr;
  r->hasUsrPuSda = (vSda >= vMinPresent);
  r->hasUsrPuScl = (vScl >= vMinPresent);
  if      (!r->hasUsrPuSda && !r->hasUsrPuScl) { ESP_LOGW(TAG, "No external user pullup on SDA and SCL"); }
  else if (!r->hasUsrPuSda) { ESP_LOGW(TAG, "No external user pullup on SDA"); }
  else if (!r->hasUsrPuScl) { ESP_LOGW(TAG, "No external user pullup on SCL"); }
  else { ESP_LOGI(TAG, "External user pullups found"); }
  HAL::writeGPIO(GPIO_EN_PULLUPS, 1); // re-enable board pullups
  HAL::delay(1);
  /* If no external pullups, check if board pullups are sufficient */
  r->hasBoardPuSda = false;
  r->hasBoardPuScl = false;
  if (!r->hasUsrPuSda || !r->hasUsrPuScl) {
    readI2cVoltage(&vSda, &vScl);
    r->hasBoardPuSda = (vSda >= vMinPresent);
    r->hasBoardPuScl = (vScl >= vMinPresent);
    if      (!r->hasBoardPuSda && !r->hasBoardPuScl) { ESP_LOGW(TAG, "Also no board pullup on SDA and SCL"); }
    else if (!r->hasBoardPuSda) { ESP_LOGW(TAG, "Also no board pullup on SDA"); }
    else if (!r->hasBoardPuScl) { ESP_LOGW(TAG, "Also no board pullup on SCL"); }
    else { ESP_LOGI(TAG, "Board pullups found"); }
    HAL::delay(1);
  }
}

/* Returns true if a GND or VDD short was detected (caller should early-return) */
static bool checkShortsGndVdd(i2c_diagnose_results_t *r) {
  r->hasShort = false;
  r->hasShortSdaGnd = false;
  r->hasShortSclGnd = false;
  r->hasShortSdaVdd = false;
  r->hasShortSclVdd = false;
  /* Get idle voltage for SDA and SCL */
  float vSdaIdle = 0, vSclIdle = 0;
  readI2cVoltage(&vSdaIdle, &vSclIdle);
  /* Setup for active measurement */
  HAL::tRiseEnable(1);
  HAL::initGPIO(GPIO_T_RISE_SDA, HAL::OUTPUT);
  HAL::initGPIO(GPIO_T_RISE_SCL, HAL::OUTPUT);
  gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
  gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
  /* Short to GND: apply 100Ω pullup, check for low voltage */
  HAL::writeGPIO(GPIO_T_RISE_SDA, 1);
  HAL::writeGPIO(GPIO_T_RISE_SCL, 1);
  float vSda = 0, vScl = 0;
  readI2cVoltage(&vSda, &vScl);
  float vddHalf = r->vddUsr * 0.5f;
  float vSdaDelta = vSdaIdle - vSda;
  float vSclDelta = vSclIdle - vScl;
  // measured delta percents @ 0.5...10k ohm -> idle: 23.1...-0.3% & shortGnd: -85...-240% => short when < -25%
  if (vSda < vddHalf && vSdaDelta < (vSdaIdle * -0.25f)) {
    r->hasShort = true;
    r->hasShortSdaGnd = true;
    ESP_LOGE(TAG, "SDA-GND short");
  }
  if (vScl < vddHalf && vSclDelta < (vSclIdle * -0.25f)) {
    r->hasShort = true;
    r->hasShortSclGnd = true;
    ESP_LOGE(TAG, "SCL-GND short");
  }
  /* Short to VDD: apply 100Ω pulldown, check for high voltage */
  HAL::writeGPIO(GPIO_T_RISE_SDA, 0);
  HAL::writeGPIO(GPIO_T_RISE_SCL, 0);
  readI2cVoltage(&vSda, &vScl);
  vSdaDelta = vSdaIdle - vSda;
  vSclDelta = vSclIdle - vScl;
  // measured delta percents @ 0.5...10k ohm -> idle: 70...92% & shortVdd: 18...21% => short when < 45%
  if (vSda >= vddHalf && vSdaIdle > VDD_USR_MISSING && vSdaDelta < (vSdaIdle * 0.45f)) {
    r->hasShort = true;
    r->hasShortSdaVdd = true;
    ESP_LOGE(TAG, "SDA-VDD short");
  }
  if (vScl >= vddHalf && vSclIdle > VDD_USR_MISSING && vSclDelta < (vSclIdle * 0.45f)) {
    r->hasShort = true;
    r->hasShortSclVdd = true;
    ESP_LOGE(TAG, "SCL-VDD short");
  }
  gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_DEFAULT);
  gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_DEFAULT);
  HAL::initGPIO(GPIO_T_RISE_SDA, HAL::INPUT);
  HAL::initGPIO(GPIO_T_RISE_SCL, HAL::INPUT);
  HAL::tRiseEnable(0);
  HAL::delay(1);
  if (!r->hasShort) {
    r->score += SCORE_STEPS; // NO SHORT TO GND or VDD
    return false;
  }
  r->statusColor = COLOR_BAD;
  if (r->hasShortSdaGnd) {
    strncpy(r->status, "SDA held LOW", sizeof(r->status));
    strncpy(r->issues, "SDA held LOW; ", sizeof(r->issues));
    strncpy(r->recmdt,  "Fix SDA-GND short", sizeof(r->recmdt));
    strncpy(r->recmdt2, "or un-stuck slave", sizeof(r->recmdt2));
    strncpy(r->recmdt3, "( try bus recovery )", sizeof(r->recmdt3));
  } else if (r->hasShortSclGnd) {
    strncpy(r->status, "SCL held LOW", sizeof(r->status));
    strncpy(r->issues, "SCL held LOW; ", sizeof(r->issues));
    strncpy(r->recmdt,  "Fix SCL-GND short", sizeof(r->recmdt));
    strncpy(r->recmdt2, "or clock stretch", sizeof(r->recmdt2));
    strncpy(r->recmdt3, "( reset I2C slave )", sizeof(r->recmdt3));
  } else if (r->hasShortSdaVdd) {
    strncpy(r->status, "SDA held HIGH", sizeof(r->status));
    strncpy(r->issues, "SDA held HIGH; ", sizeof(r->issues));
    strncpy(r->recmdt,  "Fix SDA-VDD short", sizeof(r->recmdt));
    strncpy(r->recmdt2, "or check pin config", sizeof(r->recmdt2));
    strncpy(r->recmdt3, "( use OPEN_DRAIN )", sizeof(r->recmdt3));
  } else if (r->hasShortSclVdd) {
    strncpy(r->status, "SCL held HIGH", sizeof(r->status));
    strncpy(r->issues, "SCL held HIGH; ", sizeof(r->issues));
    strncpy(r->recmdt,  "Fix SCL-VDD short", sizeof(r->recmdt));
    strncpy(r->recmdt2, "or check pin config", sizeof(r->recmdt2));
    strncpy(r->recmdt3, "( use OPEN_DRAIN )", sizeof(r->recmdt3));
  }
  return true;
}

/* Returns true if a SDA-SCL short was detected (caller should early-return) */
static bool checkShortSdaScl(i2c_diagnose_results_t *r) {
  r->hasShortSdaScl = false;
  /* Enable temporary pullups if neither external nor board ones are present */
  bool hasPuSda = (r->hasUsrPuSda || r->hasBoardPuSda);
  bool hasPuScl = (r->hasUsrPuScl || r->hasBoardPuScl);
  if (!hasPuSda || !hasPuScl) {
    HAL::tRiseEnable(1);
    if (!hasPuSda) {
      HAL::initGPIO(GPIO_T_RISE_SDA, HAL::OUTPUT);
      gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
      HAL::writeGPIO(GPIO_T_RISE_SDA, 1);
    }
    if (!hasPuScl) {
      HAL::initGPIO(GPIO_T_RISE_SCL, HAL::OUTPUT);
      gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
      HAL::writeGPIO(GPIO_T_RISE_SCL, 1);
    }
    HAL::delay(1);
  }
  /* Get idle voltage for SDA and SCL */
  float vSdaIdle = 0, vSclIdle = 0;
  readI2cVoltage(&vSdaIdle, &vSclIdle);
  /* Pull SDA LOW, check if SCL follows (would indicate short) */
  HAL::i2cEnable(1);
  HAL::initGPIO(GPIO_I2C_SDA, HAL::OUTPUT); // no gpio_set_drive_capability() here, as it must be able to drive the 100ohm
  HAL::writeGPIO(GPIO_I2C_SDA, 0);
  float vScl = 0;
  readI2cVoltage(NULL, &vScl);
  /* Calc delta (SCL should stay near vSclIdle if there's no short) */
  float vSclDelta = vSclIdle - vScl;
  bool sclPulledDown = (vSclDelta > (0.25f * vSclIdle));
  HAL::delay(1);
  /* Pull SCL LOW, check if SDA follows (would indicate short) */
  HAL::initGPIO(GPIO_I2C_SDA, HAL::INPUT);
  HAL::initGPIO(GPIO_I2C_SCL, HAL::OUTPUT); // no gpio_set_drive_capability() here, as it must be able to drive the 100ohm
  HAL::writeGPIO(GPIO_I2C_SCL, 0);
  float vSda = 0;
  readI2cVoltage(&vSda, NULL);
  /* Calc delta (SDA should stay near vSdaIdle if there's no short) */
  float vSdaDelta = vSdaIdle - vSda;
  bool sdaPulledDown = (vSdaDelta > (0.25f * vSdaIdle));
  HAL::delay(1);
  /* Cleanup */
  HAL::initGPIO(GPIO_I2C_SCL, HAL::INPUT);
  HAL::i2cEnable(0);
  if (!hasPuSda || !hasPuScl) {
    if (!hasPuSda) {
      HAL::writeGPIO(GPIO_T_RISE_SDA, 0);
      gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_DEFAULT);
      HAL::initGPIO(GPIO_T_RISE_SDA, HAL::INPUT);
    }
    if (!hasPuScl) {
      HAL::writeGPIO(GPIO_T_RISE_SCL, 0);
      gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_DEFAULT);
      HAL::initGPIO(GPIO_T_RISE_SCL, HAL::INPUT);
    }
    HAL::tRiseEnable(0);
    HAL::delay(1);
  }
  /* Evaluation */
  if (sclPulledDown || sdaPulledDown) {
    r->hasShort = true;
    r->hasShortSdaScl = true;
    ESP_LOGE(TAG, "SDA-SCL short");
    r->statusColor = COLOR_BAD;
    strncpy(r->status, "SDA-SCL short",    sizeof(r->status));
    strncpy(r->issues, "SDA-SCL short; ",  sizeof(r->issues));
    strncpy(r->recmdt, "Fix SDA-SCL short", sizeof(r->recmdt));
  } else {
    r->hasShortSdaScl = false;
    r->score += SCORE_STEPS; // NO SDA-SCL SHORT
  }
  return r->hasShortSdaScl;
}

static const char *puRecmdt2(uint16_t targetSpeed) {
  if (targetSpeed >= 1000) { return "( around ~1.0k )"; }
  if (targetSpeed >= 400)  { return "( around ~2.2k )"; }
  if (targetSpeed >= 200)  { return "( around ~3.3k )"; }
  if (targetSpeed >= 100)  { return "( around ~4.7k )"; }
  if (targetSpeed >= 50)   { return "( around ~6.8k )"; }
  return "( around ~10k )";
}

/* Returns true if we should early-return (missing or out-of-range pullups) */
static bool checkPullupVoltages(i2c_diagnose_results_t *r, uint16_t targetSpeed) {
  readI2cVoltageAndPullups(r);
  ESP_LOGI(TAG, "vSda = %.2f V, vScl = %.2f V", r->vSda, r->vScl);
  ESP_LOGI(TAG, "rPuSda = %.2f, rPuScl = %.2f", r->rPuSda, r->rPuScl);
  r->rPuMax = (r->rPuSda > r->rPuScl) ? r->rPuSda : r->rPuScl;
  r->rPuMin = (r->rPuSda < r->rPuScl) ? r->rPuSda : r->rPuScl;
  /* Missing pullups */
  if (!r->hasVSda || !r->hasVScl) {
    r->statusColor = COLOR_BAD;
    r->rPuMaxColor = COLOR_BAD;
    if (!r->hasVSda && !r->hasVScl) {
      strncpy(r->status, "No pullups",       sizeof(r->status));
      strncpy(r->issues, "No pullups; ",     sizeof(r->issues));
      strncpy(r->recmdt, "Add some pullups", sizeof(r->recmdt));
      strncpy(r->recmdt2, puRecmdt2(targetSpeed), sizeof(r->recmdt2));
    } else if (!r->hasVSda) {
      r->score += SCORE_STEPS; // one pullup present
      strncpy(r->status, "No SDA pullup",   sizeof(r->status));
      strncpy(r->issues, "No SDA pullup; ", sizeof(r->issues));
      strncpy(r->recmdt, "Add SDA pullup",  sizeof(r->recmdt));
      strncpy(r->recmdt2, puRecmdt2(targetSpeed), sizeof(r->recmdt2));
    } else {
      r->score += SCORE_STEPS; // one pullup present
      strncpy(r->status, "No SCL pullup",   sizeof(r->status));
      strncpy(r->issues, "No SCL pullup; ", sizeof(r->issues));
      strncpy(r->recmdt, "Add SCL pullup",  sizeof(r->recmdt));
      strncpy(r->recmdt2, puRecmdt2(targetSpeed), sizeof(r->recmdt2));
    }
    return true;
  }
  /* Out-of-range pullups */
  bool isOorSda = (r->rPuSda < R_OKAY_MIN || r->rPuSda > R_OKAY_MAX);
  bool isOorScl = (r->rPuScl < R_OKAY_MIN || r->rPuScl > R_OKAY_MAX);
  if (isOorSda || isOorScl) {
    r->statusColor = COLOR_BAD;
    r->rPuMaxColor = COLOR_BAD;
    if (isOorSda && isOorScl) {
      strncpy(r->status, "Bad pullups", sizeof(r->status));
      strncat(r->issues, "Pullups OOR; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Use valid pullups", sizeof(r->recmdt));
    } else if (isOorSda) {
      r->score += SCORE_STEPS; // one pullup present
      strncpy(r->status, "Bad SDA pullup", sizeof(r->status));
      strncat(r->issues, "SDA pullup OOR; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Replace SDA pullup", sizeof(r->recmdt));
    } else {
      r->score += SCORE_STEPS; // one pullup present
      strncpy(r->status, "Bad SCL pullup", sizeof(r->status));
      strncat(r->issues, "SCL pullup OOR; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Replace SCL pullup", sizeof(r->recmdt));
    }
    strncpy(r->recmdt2, puRecmdt2(targetSpeed), sizeof(r->recmdt2));
    return true;
  }
  r->score += 2 * SCORE_STEPS; // both pullups present and both in range
  r->rPuSdaColor = COLOR_GOOD;
  r->rPuSclColor = COLOR_GOOD;
  /* Warn when SDA and SCL pullups differ significantly */
  if (r->rPuSda - R_PU_HYSTERESIS > r->rPuScl || r->rPuSda + R_PU_HYSTERESIS < r->rPuScl) {
    strncat(r->issues, "R_SDA  !=  R_SCL; ", sizeof(r->issues) - strlen(r->issues) - 1);
    strncpy(r->recmdt, "Use same pullups",   sizeof(r->recmdt));
    strncpy(r->recmdt2, "R_SDA  =  R_SCL", sizeof(r->recmdt2));
    strncpy(r->recmdt3, puRecmdt2(targetSpeed), sizeof(r->recmdt3));
    r->score -= SCORE_STEPS/2; // R_SDA != R_SCL
  }
  return false;
}

static void fmtE12(char *buf, size_t len, uint16_t val, bool up) {
  const char *dir = up ? ">=" : "<=";
  if (val >= 10000) { snprintf(buf, len, "Try  %s  %uk", dir, val / 1000); }
  else if (val >= 1000) { snprintf(buf, len, "Try  %s  %.1fk", dir, val / 1000.0f); }
  else { snprintf(buf, len, "Try  %s  %uR", dir, val); }
}

static uint16_t snapE12Down(float r) {
  uint16_t result = E12_TABLE[0];
  for (uint8_t i = 0; i < E12_COUNT; i++) {
    if ((float)E12_TABLE[i] <= r) { result = E12_TABLE[i]; }
  }
  return result;
}

static uint16_t snapE12Up(float r) {
  uint16_t result = E12_TABLE[E12_COUNT - 1];
  for (uint8_t i = 0; i < E12_COUNT; i++) {
    if ((float)E12_TABLE[i] >= r) { result = E12_TABLE[i]; break; }
  }
  return result;
}

static void scoreOneTRise(float tRise, float tGood, float tWarn, const char *lineName, uint16_t *colorOut, i2c_diagnose_results_t *r) {
  char buf[32];
  if (tRise <= tGood) {
    r->score += 2 * SCORE_STEPS; // one tRise GOOD
    *colorOut = COLOR_GOOD;
  } else if (tRise <= tWarn) {
    r->score += SCORE_STEPS; // one tRise WARN
    *colorOut = COLOR_WARN;
    snprintf(buf, sizeof(buf), "%s rise time slow; ", lineName);
    strncat(r->issues, buf, sizeof(r->issues) - strlen(r->issues) - 1);
  } else {
    *colorOut = COLOR_BAD;
    snprintf(buf, sizeof(buf), "%s rise time bad; ", lineName);
    strncat(r->issues, buf, sizeof(r->issues) - strlen(r->issues) - 1);
  }
}

static void scoreRiseTime(i2c_diagnose_results_t *r, uint16_t targetSpeed) {
  const tRiseThresholds_t *th = getTRiseThresholds(targetSpeed);
  /* Score SDA and SCL individually */
  scoreOneTRise(r->tRiseSda, th->tGood, th->tWarn, "SDA", &r->tRiseSdaColor, r);
  scoreOneTRise(r->tRiseScl, th->tGood, th->tWarn, "SCL", &r->tRiseSclColor, r);
  /* Choose combined recmdt when both lines have the same issue (only if not already set by scoreCurrent) */
  if ((r->tRiseSdaColor != COLOR_GOOD || r->tRiseSclColor != COLOR_GOOD) && strlen(r->recmdt) == 0) {
    bool bothSame = (r->tRiseSdaColor == r->tRiseSclColor);
    if (bothSame) {
      strncpy(r->recmdt, "Reduce pullups", sizeof(r->recmdt));
    } else if (r->tRiseSdaColor != COLOR_GOOD) {
      strncpy(r->recmdt, "Reduce SDA pullup", sizeof(r->recmdt));
    } else { // r->tRiseSclColor != COLOR_GOOD
      strncpy(r->recmdt, "Reduce SCL pullup", sizeof(r->recmdt));
    }
    /* try to calc a specific recmdt E12 value */
    float tRise_w = 0.0f, rPu_w = 0.0f;
    if (bothSame) { tRise_w = r->tRiseMax; rPu_w = (r->tRiseSda >= r->tRiseScl) ? r->rPuSda : r->rPuScl; }
    else if (r->tRiseSdaColor != COLOR_GOOD) { tRise_w = r->tRiseSda; rPu_w = r->rPuSda; }
    else { tRise_w = r->tRiseScl; rPu_w = r->rPuScl; }
    float R_rec_t = (tRise_w > 0 && rPu_w > 0) ? (rPu_w * th->tGood / tRise_w) : 0.0f;
    if (R_rec_t > 0) { fmtE12(r->recmdt2, sizeof(r->recmdt2), snapE12Down(R_rec_t), false); }
    else { strncpy(r->recmdt2, "Try  <=  4.7k", sizeof(r->recmdt2)); }
    strncpy(r->recmdt3, "( or add parallel )", sizeof(r->recmdt3));
  }
  /* Overall tRiseMaxColor and rPuMaxColor/Status based on the worst line (tRiseMax) */
  r->tRiseMaxColor = COLOR_BAD;
  r->rPuMaxColor = COLOR_BAD;
  strncpy(r->rPuStatus, "BAD", sizeof(r->rPuStatus));
  if (r->tRiseMax <= th->tGood) {
    r->tRiseMaxColor = COLOR_GOOD;
    r->rPuMaxColor   = COLOR_GOOD;
    strncpy(r->rPuStatus, "GOOD", sizeof(r->rPuStatus));
  } else if (r->tRiseMax <= th->tWarn) {
    r->tRiseMaxColor = COLOR_WARN;
    r->rPuMaxColor   = COLOR_WARN;
    strncpy(r->rPuStatus, "HIGH", sizeof(r->rPuStatus));
  }
  /* Override rPuMaxColor/Status when current is too high (pullup too strong) */
  if (r->iSdaColor == COLOR_BAD || r->iSclColor == COLOR_BAD) {
    r->rPuMaxColor = COLOR_BAD;
    strncpy(r->rPuStatus, "LOW", sizeof(r->rPuStatus));
  }
  // else if ((r->iSdaColor == COLOR_WARN || r->iSclColor == COLOR_WARN) && r->rPuMaxColor == COLOR_GOOD) {
  //   r->rPuMaxColor = COLOR_WARN;
  //   strncpy(r->rPuStatus, "LOW", sizeof(r->rPuStatus));
  // }
}

static uint16_t evalTRiseColor(float tRise, float tRiseGood, float tRiseWarn) {
  uint16_t color = COLOR_BAD;
  if (tRise <= tRiseGood) { color = COLOR_GOOD; }
  else if (tRise <= tRiseWarn) { color = COLOR_WARN; }
  return color;
}

static uint16_t evalCurrentColor(float current, float iWarn, float iMax) {
  uint16_t color = COLOR_GOOD;
  if (current >= iMax || current <= -iMax) { color = COLOR_BAD; }
  else if (current >= iWarn || current <= -iWarn) { color = COLOR_WARN; }
  return color;
}

static void scoreCurrent(i2c_diagnose_results_t *r, uint16_t targetSpeed) {
  const iThresholds_t *th = getIThresholds(targetSpeed);
  r->iSdaColor = evalCurrentColor(r->iSda, th->iWarn, th->iMax);
  r->iSclColor = evalCurrentColor(r->iScl, th->iWarn, th->iMax);
  bool sdaBad  = (r->iSdaColor == COLOR_BAD);
  bool sclBad  = (r->iSclColor == COLOR_BAD);
  bool sdaWarn = (r->iSdaColor == COLOR_WARN);
  bool sclWarn = (r->iSclColor == COLOR_WARN);
  /* BAD: current exceeds maximum */
  if (sdaBad || sclBad) {
    if (sdaBad && sclBad) {
      r->rPuSdaColor = COLOR_BAD;
      r->rPuSclColor = COLOR_BAD;
      strncat(r->issues, "Bus current too high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Increase pullups", sizeof(r->recmdt));
      r->score -= 3 * SCORE_STEPS; // both currents too high
    }
    else if (sdaBad) {
      r->rPuSdaColor = COLOR_BAD;
      strncat(r->issues, "SDA current too high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Increase SDA pullup", sizeof(r->recmdt));
      r->score -= 2 * SCORE_STEPS; // SDA current too high
    }
    else { // sclBad
      r->rPuSclColor = COLOR_BAD;
      strncat(r->issues, "SCL current too high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      strncpy(r->recmdt, "Increase SCL pullup", sizeof(r->recmdt));
      r->score -= 2 * SCORE_STEPS; // SCL current too high
    }
    /* try to calc a specific recmdt E12 value */
    float R_rec_i = (r->vddUsr > 0) ? (r->vddUsr / th->iWarn) : 0.0f;
    if (R_rec_i > 0) { fmtE12(r->recmdt2, sizeof(r->recmdt2), snapE12Up(R_rec_i), true); }
    else { strncpy(r->recmdt2, "Try  >=  4.7k", sizeof(r->recmdt2)); }
    strncpy(r->recmdt3, "( or remove parallel )", sizeof(r->recmdt3));
  }
  /* WARN: current above recommended limit */
  if (sdaWarn || sclWarn) {
    if (sdaWarn && sclWarn) {
      r->rPuSdaColor = COLOR_WARN;
      r->rPuSclColor = COLOR_WARN;
      strncat(r->issues, "Bus current high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      if (strlen(r->recmdt) == 0) { strncpy(r->recmdt, "Increase pullups", sizeof(r->recmdt)); }
      r->score -= SCORE_STEPS; // both current high
    }
    else if (sdaWarn) {
      r->rPuSdaColor = COLOR_WARN;
      strncat(r->issues, "SDA current high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      if (strlen(r->recmdt) == 0) { strncpy(r->recmdt, "Increase SDA pullup", sizeof(r->recmdt)); }
      r->score -= SCORE_STEPS/2; // SDA current high
    }
    else { // sclWarn
      r->rPuSclColor = COLOR_WARN;
      strncat(r->issues, "SCL current high; ", sizeof(r->issues) - strlen(r->issues) - 1);
      if (strlen(r->recmdt) == 0) { strncpy(r->recmdt, "Increase SCL pullup", sizeof(r->recmdt)); }
      r->score -= SCORE_STEPS/2; // SCL current high
    }
    if (strlen(r->recmdt2) == 0) {
      /* try to calc a specific recmdt E12 value */
      float R_rec_i = (r->vddUsr > 0) ? (r->vddUsr / th->iWarn) : 0.0f;
      if (R_rec_i > 0) { fmtE12(r->recmdt2, sizeof(r->recmdt2), snapE12Up(R_rec_i), true); }
      else { strncpy(r->recmdt2, "Try  >=  4.7k", sizeof(r->recmdt2)); }
      strncpy(r->recmdt3, "( or remove parallel )", sizeof(r->recmdt3));
    }
  }
}



static void finalizeStatus(i2c_diagnose_results_t *r) {
  if (r->score < 0) { r->score = 0; }
  r->statusColor = COLOR_GOOD;
  if      (r->score >= 100) { strncpy(r->status, "PERFECT", sizeof(r->status)); r->score = 100; }
  else if (r->score >= 90)  { strncpy(r->status, "GOOD",    sizeof(r->status)); }
  else if (r->score >= 80)  { strncpy(r->status, "OKAY",    sizeof(r->status)); }
  else if (r->score >= 50)  { r->statusColor = COLOR_WARN; strncpy(r->status, "WARNING", sizeof(r->status)); }
  else                      { r->statusColor = COLOR_BAD;  strncpy(r->status, "ERROR",   sizeof(r->status)); }
  ESP_LOGI(TAG, "score = %d, status = %s, issues = %s", r->score, r->status, r->issues);
}

static void finalizePuStatus(i2c_diagnose_results_t *r) {
  // SDA
  if      (r->rPuSdaColor == COLOR_GOOD) { strncpy(r->rPuSdaStatus, "GOOD", sizeof(r->rPuSdaStatus)); }
  else if (r->rPuSdaColor == COLOR_WARN) {
    if (r->tRiseSdaColor == COLOR_GOOD) { strncpy(r->rPuSdaStatus, "LOW", sizeof(r->rPuSdaStatus)); }
    else { strncpy(r->rPuSdaStatus, "HIGH", sizeof(r->rPuSdaStatus)); }
  }
  else {
    if (r->iSdaColor == COLOR_BAD) { strncpy(r->rPuSdaStatus, "LOW", sizeof(r->rPuSdaStatus)); }
    else if (r->tRiseSdaColor == COLOR_BAD) { strncpy(r->rPuSdaStatus, "HIGH", sizeof(r->rPuSdaStatus)); }
    else { strncpy(r->rPuSdaStatus, "BAD",  sizeof(r->rPuSdaStatus)); }
  }
  // SCL
  if      (r->rPuSclColor == COLOR_GOOD) { strncpy(r->rPuSclStatus, "GOOD", sizeof(r->rPuSclStatus)); }
  else if (r->rPuSclColor == COLOR_WARN) {
    if (r->tRiseSclColor == COLOR_GOOD) { strncpy(r->rPuSclStatus, "LOW", sizeof(r->rPuSclStatus)); }
    else { strncpy(r->rPuSclStatus, "HIGH", sizeof(r->rPuSclStatus)); }
  }
  else {
    if (r->iSclColor == COLOR_BAD) { strncpy(r->rPuSclStatus, "LOW", sizeof(r->rPuSclStatus)); }
    else if (r->tRiseSclColor == COLOR_BAD) { strncpy(r->rPuSclStatus, "HIGH", sizeof(r->rPuSclStatus)); }
    else { strncpy(r->rPuSclStatus, "BAD",  sizeof(r->rPuSclStatus)); }
  }
  // Pullup status (color) logic:
  // t,i=status
  // g,g=g    (g)
  // w,g=high (y)
  // w,w=high (y)
  // b,g=high (r)
  // b,w=high (r)
  // g,w=low  (y)
  // g,b=low  (r)
  // w,b=low  (r)
  // b,b=low  (r)
}

static void readI2cVoltageAndPullups(i2c_diagnose_results_t *r) {
  HAL::adcEnable(1);
  HAL::delay(EN_ADC_DELAY);
  float vAdcSda = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100);
  float vAdcScl = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100);
  HAL::adcEnable(0);
  float vAdcSdaCalibrated = calibrateVAdcSda(r->vddUsr, vAdcSda);
  if (vAdcSdaCalibrated > 0) { vAdcSda = vAdcSdaCalibrated; }
  float vAdcSclCalibrated = calibrateVAdcScl(r->vddUsr, vAdcScl);
  if (vAdcSclCalibrated > 0) { vAdcScl = vAdcSclCalibrated; }
  r->rPuSda = (r->vddUsr * R2_ADC - vAdcSda * (R1_ADC + R2_ADC)) / vAdcSda;
  r->rPuScl = (r->vddUsr * R2_ADC - vAdcScl * (R1_ADC + R2_ADC)) / vAdcScl;
  // /* Subtract 100Ω series resistor when external (user) pullups are present */
  // if (r->hasUsrPuSda) { r->rPuSda -= R_I2C; }
  // if (r->hasUsrPuScl) { r->rPuScl -= R_I2C; }
  // => it seems to be more accurate when not subtracted
  /* Set vSda & vScl to vddUsr if present */
  float vMinPresent = V_MIN_PRESENT_VDD_PERCENT * r->vddUsr;
  r->vSda    = ((vAdcSda * DIV_FACTOR_ADC_V_I2C >= vMinPresent) ? r->vddUsr : 0.0f);
  r->vScl    = ((vAdcScl * DIV_FACTOR_ADC_V_I2C >= vMinPresent) ? r->vddUsr : 0.0f);
  r->hasVSda = (r->vSda >= VDD_USR_MIN && r->vSda <= VDD_USR_MAX);
  r->hasVScl = (r->vScl >= VDD_USR_MIN && r->vScl <= VDD_USR_MAX);
}

static float calibrateVAdcSda(float vddUsr, float vAdcSda) {
  caliPoint_t caliTableSda[] = {
    { .measured = Memory::readVAdcSda_1k()  * vddUsr, .expected = vddUsr * R2_ADC / (1000.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcSda_2k2() * vddUsr, .expected = vddUsr * R2_ADC / (2200.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcSda_4k7() * vddUsr, .expected = vddUsr * R2_ADC / (4700.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcSda_10k() * vddUsr, .expected = vddUsr * R2_ADC / (10000.0f + R1_ADC + R2_ADC) },
  };
  return linearInterpolation(vAdcSda, caliTableSda, 4);
}

static float calibrateVAdcScl(float vddUsr, float vAdcScl) {
  caliPoint_t caliTableScl[] = {
    { .measured = Memory::readVAdcScl_1k()  * vddUsr, .expected = vddUsr * R2_ADC / (1000.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcScl_2k2() * vddUsr, .expected = vddUsr * R2_ADC / (2200.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcScl_4k7() * vddUsr, .expected = vddUsr * R2_ADC / (4700.0f  + R1_ADC + R2_ADC) },
    { .measured = Memory::readVAdcScl_10k() * vddUsr, .expected = vddUsr * R2_ADC / (10000.0f + R1_ADC + R2_ADC) },
  };
  return linearInterpolation(vAdcScl, caliTableScl, 4);
}

static float linearInterpolation(float measured, caliPoint_t *table, int count) {
  if (table[0].measured == 0) { return 0; } // no calibration data
  float result = measured;
  if (measured <= table[count-1].measured) {
    /* below lowest point: extrapolate */
    float m1 = table[count-2].measured, m2 = table[count-1].measured;
    float r1 = table[count-2].expected, r2 = table[count-1].expected;
    float t = (measured - m2) / (m1 - m2);
    result = r2 + t * (r1 - r2);
  } else if (measured >= table[0].measured) {
    /* above highest point: extrapolate */
    float m1 = table[0].measured, m2 = table[1].measured;
    float r1 = table[0].expected, r2 = table[1].expected;
    float t = (measured - m2) / (m1 - m2);
    result = r2 + t * (r1 - r2);
  } else {
    /* normal interpolation */
    for (int i = 0; i < count - 1; i++) {
      float m1 = table[i].measured, m2 = table[i+1].measured;
      if (measured <= m1 && measured >= m2) {
        float r1 = table[i].expected, r2 = table[i+1].expected;
        float t = (measured - m2) / (m1 - m2);
        result = r2 + t * (r1 - r2);
        break;
      }
    }
  }
  return result;
}

/* Switches in two known capacitances via IO expander and measures tRise twice.
   R = Δt / (2.2 * ΔC);  tRise_actual = tRise_C1 - 2.2 * R * C1
   Cancels the constant HAL measurement overhead in the delta. Returns -1 on failure. */
float measureTRiseWithDeltaC(gpio_num_t pin) {
  uint8_t savedData = HAL::readIOExpOutputRegister();
  if (savedData != 0x00) { return -1.0f; } // fault injection (long cable) active — C already switched in
  /* Measure with C1 = 100 pF */
  HAL::writeIOExp(IO_EXP_C1_DATA);
  HAL::delay(1);
  float tRise_C1 = HAL::measureGPIORiseTime(pin);
  /* Measure with C2 = 470 pF */
  HAL::writeIOExp(IO_EXP_C2_DATA);
  HAL::delay(1);
  float tRise_C2 = HAL::measureGPIORiseTime(pin);
  /* Restore IO expander state */
  HAL::writeIOExp(savedData);
  /* tRise[ns] = 2.2 * R[Ω] * C[pF] * 1e-3 → R[Ω] = Δt[ns] * 1000 / (2.2 * ΔC[pF]) */
  float delta_tRise = tRise_C2 - tRise_C1;
  if (delta_tRise < DELTA_C_MIN_NS) { return -1.0f; }
  float R = delta_tRise * 1000.0f / (2.2f * (DELTA_C2_PF - DELTA_C1_PF));
  float tRise_actual = tRise_C1 - 2.2f * R * DELTA_C1_PF * 0.001f;
  if (tRise_actual <= 0.0f) { return -1.0f; }
  return tRise_actual;
}

static float calibrateTRiseDeltaCSda(float tRiseDeltaC) {
  float m10k = Memory::readDeltaCSda_10k();
  if (m10k == 0) { return 0; }
  float m4k7 = Memory::readDeltaCSda_4k7();
  float m2k2 = Memory::readDeltaCSda_2k2();
  float m1k  = Memory::readDeltaCSda_1k();
  caliPoint_t table[] = {
    { .measured = m10k, .expected = 1000 },
    { .measured = m4k7, .expected = 470  },
    { .measured = m2k2, .expected = 220  },
    { .measured = m1k,  .expected = 110  },
  };
  return linearInterpolation(tRiseDeltaC, table, 4);
}

static float calibrateTRiseDeltaCScl(float tRiseDeltaC) {
  float m10k = Memory::readDeltaCScl_10k();
  if (m10k == 0) { return 0; }
  float m4k7 = Memory::readDeltaCScl_4k7();
  float m2k2 = Memory::readDeltaCScl_2k2();
  float m1k  = Memory::readDeltaCScl_1k();
  caliPoint_t table[] = {
    { .measured = m10k, .expected = 1000 },
    { .measured = m4k7, .expected = 470  },
    { .measured = m2k2, .expected = 220  },
    { .measured = m1k,  .expected = 110  },
  };
  return linearInterpolation(tRiseDeltaC, table, 4);
}

static void readI2cRiseTime(i2c_diagnose_results_t *r) {
  HAL::tRiseEnable(1);
  HAL::delay(1);
  /* SDA: try calibrated delta-C, fall back to raw + calibration */
  float tRiseSda = -1.0f;
  float dcSda = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SDA);
  ESP_LOGW(TAG, "tRiseSda (deltaC raw) = %.2f ns", dcSda);
  if (dcSda > 0) {
    float dcSdaCal = calibrateTRiseDeltaCSda(dcSda);
    ESP_LOGW(TAG, "tRiseSda (deltaC cal) = %.2f ns", dcSdaCal);
    if (dcSdaCal > 0) { tRiseSda = dcSdaCal; }
  }
  if (tRiseSda <= 0) {
    tRiseSda = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
    ESP_LOGW(TAG, "tRiseSda (raw) = %.2f ns", tRiseSda);
    float tRiseSdaCalibrated = calibrateTRiseSda(tRiseSda, r->rPuSda);
    ESP_LOGW(TAG, "tRiseSda (cal) = %.2f ns", tRiseSdaCalibrated);
    if (tRiseSdaCalibrated > 0) { tRiseSda = tRiseSdaCalibrated; }
  }
  r->tRiseSda = tRiseSda;
  /* SCL: try calibrated delta-C, fall back to raw + calibration */
  HAL::delay(1);
  float tRiseScl = -1.0f;
  float dcScl = measureTRiseWithDeltaC((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGW(TAG, "tRiseScl (deltaC raw) = %.2f ns", dcScl);
  if (dcScl > 0) {
    float dcSclCal = calibrateTRiseDeltaCScl(dcScl);
    ESP_LOGW(TAG, "tRiseScl (deltaC cal) = %.2f ns", dcSclCal);
    if (dcSclCal > 0) { tRiseScl = dcSclCal; }
  }
  if (tRiseScl <= 0) {
    tRiseScl = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
    ESP_LOGW(TAG, "tRiseScl (raw) = %.2f ns", tRiseScl);
    float tRiseSclCalibrated = calibrateTRiseScl(tRiseScl, r->rPuScl);
    ESP_LOGW(TAG, "tRiseScl (cal) = %.2f ns", tRiseSclCalibrated);
    if (tRiseSclCalibrated > 0) { tRiseScl = tRiseSclCalibrated; }
  }
  r->tRiseScl = tRiseScl;
  r->tRiseMax = (r->tRiseSda > r->tRiseScl) ? r->tRiseSda : r->tRiseScl;
  HAL::tRiseEnable(0);
  HAL::delay(1);
}

/* Uses R measurement to compute a continuous tRise input for linearInterpolation,
   bypassing the 75ns HAL quantization. Least-squares fit tRise_measured = k*R + offset
   accounts for the constant HAL measurement overhead. Falls back to raw tRiseSda
   when rPuSda is unavailable or fewer than 2 calibration points exist. */
static float calibrateTRiseSda(float tRiseSda, float rPuSda) {
  float m10k = Memory::readTRiseSda_10k();
  float m4k7 = Memory::readTRiseSda_4k7();
  float m2k2 = Memory::readTRiseSda_2k2();
  float m1k  = Memory::readTRiseSda_1k();
  caliPoint_t caliTableSda[] = { // tRise_expected measured with KO
    { .measured = m10k, .expected = 1000 },
    { .measured = m4k7, .expected = 470  },
    { .measured = m2k2, .expected = 220  },
    { .measured = m1k,  .expected = 110  },
  };
  if (m10k == 0) { return 0; }
  float tRise_input = tRiseSda;
  if (rPuSda > 0) {
    float R[] = { 10000.0f, 4700.0f, 2200.0f, 1000.0f };
    float M[] = { m10k, m4k7, m2k2, m1k };
    float sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;
    uint8_t n = 0;
    for (uint8_t i = 0; i < 4; i++) {
      if (M[i] == 0) { continue; }
      sumX += R[i]; sumY += M[i]; sumXY += R[i] * M[i]; sumX2 += R[i] * R[i]; n++;
    }
    if (n >= 2) {
      float denom     = n * sumX2 - sumX * sumX;
      float k         = (n * sumXY - sumX * sumY) / denom;
      float offset    = (sumY - k * sumX) / n;
      float predicted = k * rPuSda + offset;
      /* Use R-based prediction only when HAL is saturated (near m1k floor).
         When extra capacitance increases tRise above the saturation floor,
         the raw HAL measurement is more accurate than the fixed-C prediction. */
      bool halSaturated = (m1k > 0 && tRiseSda <= m1k * 1.1f);
      if (halSaturated && predicted < tRiseSda) { tRise_input = predicted; }
    }
  }
  return linearInterpolation(tRise_input, caliTableSda, 4);
}

static float calibrateTRiseScl(float tRiseScl, float rPuScl) {
  float m10k = Memory::readTRiseScl_10k();
  float m4k7 = Memory::readTRiseScl_4k7();
  float m2k2 = Memory::readTRiseScl_2k2();
  float m1k  = Memory::readTRiseScl_1k();
  caliPoint_t caliTableScl[] = { // tRise_expected measured with KO
    { .measured = m10k, .expected = 1000 },
    { .measured = m4k7, .expected = 470  },
    { .measured = m2k2, .expected = 220  },
    { .measured = m1k,  .expected = 110  },
  };
  if (m10k == 0) { return 0; }
  float tRise_input = tRiseScl;
  if (rPuScl > 0) {
    float R[] = { 10000.0f, 4700.0f, 2200.0f, 1000.0f };
    float M[] = { m10k, m4k7, m2k2, m1k };
    float sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;
    uint8_t n = 0;
    for (uint8_t i = 0; i < 4; i++) {
      if (M[i] == 0) { continue; }
      sumX += R[i]; sumY += M[i]; sumXY += R[i] * M[i]; sumX2 += R[i] * R[i]; n++;
    }
    if (n >= 2) {
      float denom     = n * sumX2 - sumX * sumX;
      float k         = (n * sumXY - sumX * sumY) / denom;
      float offset    = (sumY - k * sumX) / n;
      float predicted = k * rPuScl + offset;
      /* Use R-based prediction only when HAL is saturated (near m1k floor).
         When extra capacitance increases tRise above the saturation floor,
         the raw HAL measurement is more accurate than the fixed-C prediction. */
      bool halSaturated = (m1k > 0 && tRiseScl <= m1k * 1.1f);
      if (halSaturated && predicted < tRiseScl) { tRise_input = predicted; }
    }
  }
  return linearInterpolation(tRise_input, caliTableScl, 4);
}

static void calcI2CMaxSpeed(i2c_diagnose_results_t *r, uint16_t targetSpeed) {
  /* Determine maxSpeed (nearest standard I2C speed at or below calculated max) */
  r->maxSpeedColor = COLOR_BAD;
  r->maxSpeed = calcMaxSpeedKHz(r->tRiseMax);
  r->maxSpeedSda = calcMaxSpeedKHz(r->tRiseSda);
  r->maxSpeedScl = calcMaxSpeedKHz(r->tRiseScl);
  /* Clamp max speed */
  if      (r->maxSpeed >= 5000) { r->maxSpeed = 5000; }
  else if (r->maxSpeed >= 3400) { r->maxSpeed = 3400; }
  else if (r->maxSpeed >= 1000) { r->maxSpeed = 1000; }
  else if (r->maxSpeed >= 400)  { r->maxSpeed = 400; }
  else if (r->maxSpeed >= 200)  { r->maxSpeed = 200; }
  else if (r->maxSpeed >= 100)  { r->maxSpeed = 100; }
  else if (r->maxSpeed >= 50)  { r->maxSpeed = 50; }
  else if (r->maxSpeed >= 10)  { r->maxSpeed = 10; }
  /* Set max speed colors */
  if      (r->maxSpeed >= targetSpeed) { r->maxSpeedColor = COLOR_GOOD; }
  else if (r->maxSpeed >= 100)         { r->maxSpeedColor = COLOR_WARN; }
  if (r->maxSpeedSda >= targetSpeed) { r->maxSpeedSdaColor = COLOR_GOOD; }
  else if (r->maxSpeedSda >= 100)    { r->maxSpeedSdaColor = COLOR_WARN; }
  if (r->maxSpeedScl >= targetSpeed) { r->maxSpeedSclColor = COLOR_GOOD; }
  else if (r->maxSpeedScl >= 100)    { r->maxSpeedSclColor = COLOR_WARN; }
}

// t_rise sollte <= ~12% der Periodendauer sein
// (12% ist so gewählt, dass T_RISE_MAX_FAST_MODE und _PLUS eingehalten werden)
static uint16_t calcMaxSpeedKHz(float tRise_ns) {
  if (tRise_ns <= 0) { return 0; }
  float tRise_s = tRise_ns * 1e-9f;
  float f_max = 0.12f / tRise_s; // Hz
  return (uint16_t)(f_max / 1000.0f); // kHz
}
