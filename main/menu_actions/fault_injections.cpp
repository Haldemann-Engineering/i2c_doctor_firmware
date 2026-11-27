/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "soc/gpio_struct.h"
#include "menu_actions.h"

/* Defines */
#define FAULT_INJECTION_TASK_STACK_SIZE (1024*4)
#define FAULT_INJECTION_TASK_PRIORITY   4
#define HW_LIMIT_OFFSET_US 8  // in us (time required from ISR to delay in TASK)
#define NOTIFY_BIT_CLOCK_STRETCH (1UL << 0)
#define NOTIFY_BIT_SDA_HOLD      (1UL << 1)
#define NOTIFY_BIT_SDA_SPIKE     (1UL << 2)
#define NOTIFY_WAIT_TIMEOUT 50 // in ms (to prevent hang ups)
/* Structures */
//...

/* Function prototypes */
static void initFaultInjectionTask();
static void deinitFaultInjectionTask();
static void faultInjectionTask();
static void pullLow(uint32_t pinMask);
static void releaseLine(uint32_t pinMask);
static void sclAnyEdgeISR(void* arg);
static void sdaAnyEdgeISR(void* arg);
static void printFaultInjectionStatus();

/* Global variables */
static const char *TAG = "FAULT_INJECT";
static TaskHandle_t faultInjectionTaskHandle = NULL;
static volatile uint8_t faultTaskFaultsCtr = 0;
static volatile bool faultActive = false;
volatile int32_t noiseInterval_us = 0;
volatile int16_t sdaHoldDur = 0;
volatile int16_t clockStretchDur = 0;
static volatile int16_t longCableVal = 0;
static volatile uint8_t ackBitCtr = 0;
static const uint32_t sdaFaultMask = (1UL << (GPIO_T_RISE_SDA - 32));
static const uint32_t sclFaultMask = (1UL << (GPIO_T_RISE_SCL - 32));
bool deleteFaultInjectionTaskFlag = false;

/* Global functions */
void handleLongCable(int16_t actionValue, bool print) {
  ESP_LOGI(TAG, "handleLongCable(%d)", actionValue);
  /* set IOs */
  uint8_t data = 0x00;
  switch(actionValue) {
    case 47: data = 0x01; break;    // IO0 = HIGH (the rest is LOW)
    case 100: data = 0x02; break;   // IO1 = HIGH (the rest is LOW)
    case 147: data = 0x03; break;   // IO0&1 = HIGH (the rest is LOW)
    case 470: data = 0x04; break;   // IO2 = HIGH (the rest is LOW)
    case 1000: data = 0x08; break;  // IO3 = HIGH (the rest is LOW)
  }
  HAL::writeIOExp(data);
  longCableVal = actionValue;
  if (print) { printFaultInjectionStatus(); }
}

void handleNoise(int16_t actionValue, bool print) {
  ESP_LOGI(TAG, "handleNoise(%d)", actionValue);
  if (actionValue > 0) {
    initFaultInjectionTask();
    if (noiseInterval_us == 0) { faultTaskFaultsCtr += 1; }
    noiseInterval_us = 1000000 / actionValue; // Hz → ms
  } else {
    if (noiseInterval_us != 0) { faultTaskFaultsCtr -= 1; }
    noiseInterval_us = 0;
    deinitFaultInjectionTask();
  }
  syncFaultInjectionGPIOs();
  ESP_LOGW(TAG, "faultTaskFaultsCtr = %u");
  if (print) { printFaultInjectionStatus(); }
}

void handleSdaHold(int16_t actionValue, bool print) {
  ESP_LOGI(TAG, "handleSdaHold(%d)", actionValue);
  if (actionValue > 0) {
    initFaultInjectionTask();
    if (sdaHoldDur == 0) {
      faultTaskFaultsCtr += 1;
    }
  } else {
    if (sdaHoldDur != 0) {
      faultTaskFaultsCtr -= 1;
      ackBitCtr = 0;
    }
    deinitFaultInjectionTask();
  }
  sdaHoldDur = actionValue;
  syncFaultInjectionGPIOs();
  ESP_LOGW(TAG, "faultTaskFaultsCtr = %u");
  if (print) { printFaultInjectionStatus(); }
}

void handleManualSdaHold(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleManualSdaHold()");
  if (faultTaskFaultsCtr > 0) {
    /* disable interrupts */
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SDA);
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SCL);
  }
  static const uint8_t X_START  = 15;
  static const uint8_t X_START_STATUS  = 90;
  static const uint8_t Y_START  = 36;
  static const uint8_t LINE_H   = 28;
  bool sdaLow = false;
  bool done = false;
  /* Draw static screen content */
  drawActionScreenTitle("MANUAL  SDA  HOLD");
  uint8_t lineNr = 1;
  HAL::tft.push();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.drawText("SDA :", X_START, Y_START+LINE_H*lineNr);
  lineNr = 4;
  HAL::tft.stroke(COLOR_WARN);
  HAL::tft.drawText("MIDDLE = SDA LOW", X_START, Y_START+LINE_H*lineNr);
  lineNr = 5;
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText("UP/DOWN = BACK", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.pop();
  /* Helper to redraw only the SDA state value */
  auto drawSdaState = [&](bool low) {
    lineNr = 1;
    uint8_t y = Y_START+LINE_H*lineNr-8;
    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT_BIG);
    HAL::tft.stroke(0, 0, 0);
    HAL::tft.drawText("HIGH", X_START_STATUS, y); // erase previous
    HAL::tft.drawText("LOW ", X_START_STATUS, y);
    HAL::tft.stroke(low ? COLOR_BAD : COLOR_GOOD);
    HAL::tft.drawText(low ? "LOW" : "HIGH", X_START_STATUS, y);
    HAL::tft.pop();
    HAL::tft.update();
  };
  drawSdaState(sdaLow);
  HAL::writeGPIO(GPIO_LED_R, 0);
  xQueueReset(buttonEventQueue);
  buttonEvent_t buttonEvent;
  while (!done) {
    if (xQueueReceive(buttonEventQueue, &buttonEvent, portMAX_DELAY)) {
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        /* Pull SDA low */
        HAL::tRiseEnable(1);
        pullLow(sdaFaultMask);
        HAL::writeGPIO(GPIO_LED_R, 1);
        sdaLow = true;
        drawSdaState(sdaLow);
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        /* Release SDA */
        HAL::writeGPIO(GPIO_LED_R, 0);
        releaseLine(sdaFaultMask);
        HAL::tRiseEnable(0);
        sdaLow = false;
        drawSdaState(sdaLow);
      }
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        done = true;
      }
    }
  }
  /* Exit: make sure SDA is released */
  releaseLine(sdaFaultMask);
  syncFaultInjectionGPIOs();
}

void handleManualClockStretch(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleManualClockStretch()");
  if (faultTaskFaultsCtr > 0) {
    /* disable interrupts */
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SDA);
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SCL);
  }
  static const uint8_t X_START        = 15;
  static const uint8_t X_START_STATUS = 90;
  static const uint8_t Y_START        = 36;
  static const uint8_t LINE_H         = 28;
  bool sclLow = false;
  bool done = false;
  /* Draw static screen content */
  drawActionScreenTitle("MANUAL  CLK  STRETCH");
  uint8_t lineNr = 1;
  HAL::tft.push();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.drawText("SCL :", X_START, Y_START+LINE_H*lineNr);
  lineNr = 4;
  HAL::tft.stroke(COLOR_WARN);
  HAL::tft.drawText("MIDDLE = SCL LOW", X_START, Y_START+LINE_H*lineNr);
  lineNr = 5;
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText("UP/DOWN = BACK", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.pop();
  /* Helper to redraw only the SCL state value */
  auto drawSclState = [&](bool low) {
    lineNr = 1;
    uint8_t y = Y_START+LINE_H*lineNr-8;
    HAL::tft.push();
    HAL::tft.textFont(FONT_TEXT_BIG);
    HAL::tft.stroke(0, 0, 0);
    HAL::tft.drawText("HIGH", X_START_STATUS, y);
    HAL::tft.drawText("LOW ", X_START_STATUS, y);
    HAL::tft.stroke(low ? COLOR_BAD : COLOR_GOOD);
    HAL::tft.drawText(low ? "LOW" : "HIGH", X_START_STATUS, y);
    HAL::tft.pop();
    HAL::tft.update();
  };
  drawSclState(sclLow);
  HAL::writeGPIO(GPIO_LED_R, 0);
  xQueueReset(buttonEventQueue);
  buttonEvent_t buttonEvent;
  while (!done) {
    if (xQueueReceive(buttonEventQueue, &buttonEvent, portMAX_DELAY)) {
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && buttonEvent.id == BUTTON_MIDDLE) {
        /* Pull SCL low */
        HAL::tRiseEnable(1);
        pullLow(sclFaultMask);
        HAL::writeGPIO(GPIO_LED_R, 1);
        sclLow = true;
        drawSclState(sclLow);
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        /* Release SCL */
        HAL::writeGPIO(GPIO_LED_R, 0);
        releaseLine(sclFaultMask);
        HAL::tRiseEnable(0);
        sclLow = false;
        drawSclState(sclLow);
      }
      if (buttonEvent.type == BUTTON_EVENT_PRESSED && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        done = true;
      }
    }
  }
  /* Exit: make sure SCL is released */
  releaseLine(sclFaultMask);
  syncFaultInjectionGPIOs();
}

void handleClockStretch(int16_t actionValue, bool print) {
  ESP_LOGI(TAG, "handleClockStretch(%d)", actionValue);
  if (actionValue > 0) {
    initFaultInjectionTask();
    if (clockStretchDur == 0) { faultTaskFaultsCtr += 1; }
  } else {
    if (clockStretchDur != 0) { faultTaskFaultsCtr -= 1; }
    deinitFaultInjectionTask();
  }
  clockStretchDur = actionValue;
  syncFaultInjectionGPIOs();
  ESP_LOGW(TAG, "faultTaskFaultsCtr = %u", faultTaskFaultsCtr);
  if (print) { printFaultInjectionStatus(); }
}

void syncFaultInjectionGPIOs() {
  static bool faultInjectionIrqsEnabled = false;
  if (faultTaskFaultsCtr > 0) {
    HAL::tRiseEnable(1);
    /* re-enable interrupts */
    HAL::enableGPIOInterrupt(GPIO_T_RISE_SCL, sclAnyEdgeISR, HAL::INTR_TYPE_EDGE_ANY);
    if (sdaHoldDur > 0) {
      HAL::enableGPIOInterrupt(GPIO_T_RISE_SDA, sdaAnyEdgeISR, HAL::INTR_TYPE_EDGE_ANY);
    }
    gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
    gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_0); // limit current to ~5-10mA
    faultInjectionIrqsEnabled = true;
    HAL::delay(1);
  } else if (faultInjectionIrqsEnabled) {
    HAL::tRiseEnable(0);
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SDA);
    HAL::disableGPIOInterrupt(GPIO_T_RISE_SCL);
    gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SDA), GPIO_DRIVE_CAP_DEFAULT);
    gpio_set_drive_capability((gpio_num_t)(GPIO_T_RISE_SCL), GPIO_DRIVE_CAP_DEFAULT);
    faultInjectionIrqsEnabled = false;
    HAL::delay(1);
  }
}

/* Static functions */
static void printFaultInjectionStatus() {
  printf("=== I2C DOCTOR - FAULT INJECTIONS ===\n");
  if (longCableVal > 0) { printf("Long Cable:    %dpF\n", longCableVal); }
  else { printf("Long Cable:    OFF\n"); }
  if (noiseInterval_us > 0) { printf("Noise:         %dHz\n", (int16_t)(1000000 / noiseInterval_us)); }
  else { printf("Noise:         OFF\n"); }
  if (sdaHoldDur > 0) { printf("SDA Hold:      %dµs\n", sdaHoldDur); }
  else { printf("SDA Hold:      OFF\n"); }
  if (clockStretchDur > 0) { printf("Clock Stretch: %dµs\n", clockStretchDur); }
  else { printf("Clock Stretch: OFF\n"); }
  printf("=====================================\n");
}

static void initFaultInjectionTask() {
  if (faultInjectionTaskHandle == NULL) {
    xTaskCreate(
      (TaskFunction_t)(&faultInjectionTask),
      "FAULT_INJECTION_TASK_TASK",
      FAULT_INJECTION_TASK_STACK_SIZE,
      NULL,
      FAULT_INJECTION_TASK_PRIORITY,
      &faultInjectionTaskHandle
    );
    configASSERT(faultInjectionTaskHandle);
    deleteFaultInjectionTaskFlag = false;
  }
}

static void deinitFaultInjectionTask() {
  if (faultTaskFaultsCtr == 0 && faultInjectionTaskHandle != NULL) {
    deleteFaultInjectionTaskFlag = true;
    xTaskNotify(faultInjectionTaskHandle, 0, eNoAction); // wake up taks to delete itself instantly
  }
}

static void faultInjectionTask() {
  ESP_LOGI(TAG, "faultInjectionTask()");
  uint32_t notifyBits = 0; // to keep variable on a stable stack position
  TickType_t xTimeout = pdMS_TO_TICKS(NOTIFY_WAIT_TIMEOUT);
  for (;;) {
    /* Wait for SCL edge notification from ISR (clear all bits on entry and exit */
    if (xTaskNotifyWait(UINT32_MAX, UINT32_MAX, &notifyBits, xTimeout) == pdTRUE) {
      /* Clock stretch + SDA hold: both pins pulled low simultaneously in ISR
        → delays share the same start time, release in order of duration */
      if (notifyBits & NOTIFY_BIT_CLOCK_STRETCH) {
        int32_t stretchRem = clockStretchDur - HW_LIMIT_OFFSET_US;
        int32_t holdRem    = sdaHoldDur - HW_LIMIT_OFFSET_US;
        if (notifyBits & NOTIFY_BIT_SDA_HOLD) {
          if (stretchRem <= holdRem) {
            if (stretchRem > 0) { esp_rom_delay_us(stretchRem); }
            releaseLine(sclFaultMask);
            int32_t diff = holdRem - stretchRem;
            if (diff > 0) { esp_rom_delay_us(diff); }
            releaseLine(sdaFaultMask);
          } else {
            if (holdRem > 0) { esp_rom_delay_us(holdRem); }
            releaseLine(sdaFaultMask);
            int32_t diff = stretchRem - holdRem;
            if (diff > 0) { esp_rom_delay_us(diff); }
            releaseLine(sclFaultMask);
          }
        } else {
          if (stretchRem > 0) { esp_rom_delay_us(stretchRem); }
          releaseLine(sclFaultMask);
        }
      } else if (notifyBits & NOTIFY_BIT_SDA_HOLD) {
        int32_t holdRem = sdaHoldDur - HW_LIMIT_OFFSET_US;
        if (holdRem > 0) { esp_rom_delay_us(holdRem); }
        releaseLine(sdaFaultMask);
      }
      /* SDA spike (noise): SDA pulled low at SCL POSEDGE in ISR, natural ~8µs duration */
      if (notifyBits & NOTIFY_BIT_SDA_SPIKE) {
        releaseLine(sdaFaultMask);
      }
    } else {
      /* Timeout fallback -> release lines safely */
      if (faultActive) {
        releaseLine(sclFaultMask);
        releaseLine(sdaFaultMask);
        ESP_LOGE(TAG, "faultActive timeout (%dms)! Lines released", NOTIFY_WAIT_TIMEOUT);
      }
    }
    faultActive = false;
    /* Delete task when requested */
    if (deleteFaultInjectionTaskFlag) {
      faultInjectionTaskHandle = NULL;
      vTaskDelete(NULL);
    }
    // ESP_LOGW(TAG, "HighWaterMark = %d", uxTaskGetStackHighWaterMark(faultInjectionTaskHandle)); // 2240 (last measured 09.10.26)
  }
}

static void IRAM_ATTR pullLow(uint32_t pinMask) {
  GPIO.enable1_w1ts.data = pinMask; // gpio_set_direction(pin, GPIO_MODE_OUTPUT);
  GPIO.out1_w1tc.val = pinMask; // gpio_set_level(pin, 0); // set pin to LOW
}

static void IRAM_ATTR releaseLine(uint32_t pinMask) {
  GPIO.out1_w1ts.val = pinMask; // gpio_set_level(pin, 1); // set pin to HIGH
  GPIO.enable1_w1tc.data = pinMask; // gpio_set_direction(pin, GPIO_MODE_INPUT);
}

static void IRAM_ATTR sclAnyEdgeISR(void* arg) {
  uint32_t gpioIn = GPIO.in1.data; // atomic register snapshot
  if (faultActive) { return; }
  uint32_t notifyBits = 0;
  if (gpioIn & sclFaultMask) {
    /* SCL POSEDGE: SDA spike (noise) — rate-limited by noiseInterval */
    if (noiseInterval_us > 0) {
      static uint32_t lastSpikeTime = 0;
      uint32_t now = HAL::micros();
      if ((now - lastSpikeTime) >= (noiseInterval_us - 10)) { // 10µs tolerance against SCL jitter
        lastSpikeTime = now;
        pullLow(sdaFaultMask);
        notifyBits |= NOTIFY_BIT_SDA_SPIKE;
      }
    }
  } else {
    /* SCL NEGEDGE: clock stretch + SDA hold */
    if (clockStretchDur > 0 || sdaHoldDur > 0) {
      ackBitCtr += 1;
      if (ackBitCtr >= 9) { ackBitCtr = 0; }
    }
    if (clockStretchDur > 0 && ackBitCtr == 0) {
      pullLow(sclFaultMask);
      notifyBits |= NOTIFY_BIT_CLOCK_STRETCH;
    }
    if (sdaHoldDur > 0 && ackBitCtr == 1) {
      pullLow(sdaFaultMask);
      notifyBits |= NOTIFY_BIT_SDA_HOLD;
    }
  }
  if (notifyBits) {
    faultActive = true; // instant locking to block trailing edges
    BaseType_t woken = pdFALSE;
    xTaskNotifyFromISR(faultInjectionTaskHandle, notifyBits, eSetBits, &woken);
    portYIELD_FROM_ISR(woken);
  }
}

static void IRAM_ATTR sdaAnyEdgeISR(void* arg) {
  /* START or STOP condition: SDA changes while SCL is HIGH → reset bit counter */
  if (GPIO.in1.data & sclFaultMask) {
    ackBitCtr = 0;
  }
}
