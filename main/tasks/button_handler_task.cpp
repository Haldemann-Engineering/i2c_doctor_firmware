/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "button_handler_task.h"

/* Task defines */
#define BUTTON_HANDLER_STACK_SIZE   (1024*3)
#define BUTTON_HANDLER_PRIORITY     3
#define BUTTON_DEBOUNCE_MS          20
#define BUTTON_LONGPRESS_MS         500
#define BUTTON_REPEAT_MS            200
#define BUTTON_TASK_DELAY           5

/* Structures */
typedef struct {
  uint32_t lastChangeMs;
  uint32_t pressStartMs;
  uint32_t lastRepeatMs;
  bool debounced;
  bool state;
  bool longPressSent;
} buttonState_t;

/* Function prototypes */
static void buttonHandlerTask();
static void handleButton(buttonState_t *btnPtr, bool btnState, buttonId_t id, uint32_t now);
static void sendButtonEvent(buttonId_t id, buttonEventType_t type, uint32_t dt);

/* Global variables */
static const char *TAG = "BUTTON TASK";
static uint32_t buttonRepeatSpeed = BUTTON_REPEAT_MS;
TaskHandle_t buttonHandlerTaskHandle = NULL;
buttonHandlerTaskConfig_t *buttonHandlerTaskConfigPtr = NULL;

/* Global functions */
void initButtonHandlerTask(buttonHandlerTaskConfig_t *configPtr) {
  ESP_LOGI(TAG, "init");
  buttonHandlerTaskConfigPtr = configPtr;
  xTaskCreate(
    (TaskFunction_t)(&buttonHandlerTask),
    "BUTTON_HANDLER_TASK",
    BUTTON_HANDLER_STACK_SIZE,
    NULL,
    BUTTON_HANDLER_PRIORITY,
    &buttonHandlerTaskHandle
  );
  configASSERT(buttonHandlerTaskHandle);
}

void setButtonRepeatSpeed(uint32_t speed) {
  if (speed > 0) { buttonRepeatSpeed = speed; }
  else { buttonRepeatSpeed = BUTTON_REPEAT_MS; }
}

/* Static functions */
static void buttonHandlerTask() {
  ESP_LOGI(TAG, "setup...");
  buttonState_t btnUp = {};
  buttonState_t btnMiddle = {};
  buttonState_t btnDown = {};
  ESP_LOGI(TAG, "loop...");
  for (;;) {
    uint32_t now = HAL::millis();
    handleButton(&btnUp, HAL::readBtnUp(), BUTTON_UP, now);
    handleButton(&btnMiddle, HAL::readBtnMiddle(), BUTTON_MIDDLE, now);
    handleButton(&btnDown, HAL::readBtnDown(), BUTTON_DOWN, now);
    HAL::delay(BUTTON_TASK_DELAY);
    //ESP_LOGW(TAG, "HighWaterMark = %d", uxTaskGetStackHighWaterMark(buttonHandlerTaskHandle));  // 1016 (last measured 09.10.26)
  }
}

static void handleButton(buttonState_t *btnPtr, bool btnState, buttonId_t id, uint32_t now) {
  // raw state changed
  if (btnState != btnPtr->state) {
    btnPtr->state = btnState;
    btnPtr->lastChangeMs = now;
  }
  // debounce
  if ((now - btnPtr->lastChangeMs) >= BUTTON_DEBOUNCE_MS) {
    if (btnPtr->debounced != btnPtr->state) {
      btnPtr->debounced = btnPtr->state;
      if (btnPtr->debounced) {
        btnPtr->pressStartMs = now;
        btnPtr->lastRepeatMs = now;
        btnPtr->longPressSent = false;
        sendButtonEvent(id, BUTTON_EVENT_PRESSED, 0);
      } else {
        sendButtonEvent(id, BUTTON_EVENT_RELEASED, now - btnPtr->pressStartMs);
      }
    }
  }
  // button held
  if (btnPtr->debounced && btnPtr->state) {
    uint32_t heldTime = now - btnPtr->pressStartMs;
    // long press
    if (!btnPtr->longPressSent && heldTime >= BUTTON_LONGPRESS_MS) {
      btnPtr->longPressSent = true;
      sendButtonEvent(id, BUTTON_EVENT_LONG_PRESS, heldTime);
    }
    // repeat
    if (heldTime >= BUTTON_LONGPRESS_MS) {
      if ((now - btnPtr->lastRepeatMs) >= buttonRepeatSpeed) {
        btnPtr->lastRepeatMs = now;
        sendButtonEvent(id, BUTTON_EVENT_REPEAT, heldTime);
      }
    }
  }
}

static void sendButtonEvent(buttonId_t id, buttonEventType_t type, uint32_t dt) {
  buttonEvent_t buttonEvent = {
    .id = id,
    .type = type,
    .dt = dt
  };
  xQueueSend(buttonHandlerTaskConfigPtr->buttonEventQueue, &buttonEvent, 0);
}
