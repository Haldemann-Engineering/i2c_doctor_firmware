/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes ----------------------------------------------------------------- */
#include "globals.h"
#include "hw_test.h"
#include "menu_actions/menu_actions.h" // handleCalibration()
#include "tasks/button_handler_task.h"
#include "tasks/i2c_monitor_task.h"
#include "tasks/menu_handler_task.h"

#include "haleng_icon_128x128.h"
//#include "haleng_icon_256x256.h"

/* Defines ------------------------------------------------------------------ */
#define SHOW_HALENG_ICON_DELAY 2000

/* Typedefs ----------------------------------------------------------------- */
//...

/* App function prototypes -------------------------------------------------- */
static void drawStartupScreen();

/* Global variables --------------------------------------------------------- */
static const char *TAG = "MAIN";

/* main() ------------------------------------------------------------------- */
extern "C" void app_main() {
  printf("============================================================\n");
  printf(DEVICE_TYPE_NAME " - " DEVICE_SUBTYPE_NAME "\n");
  printf("============================================================\n");
  printf("HARDWARE_ID: %s\n", HARDWARE_ID);
  printf("PRODUCT_ID:  %s\n", PRODUCT_ID);
  printf("HW_VERSION:  %u.X\n", HW_VERSION_MAJOR);
  printf("FW_VERSION:  %s\n", FW_VERSION);
  printf("IDF_VERSION: %s\n", esp_get_idf_version());
  printf("============================================================\n");
  ESP_LOGI(TAG, "Minimum free heap size: %" PRIu32 " bytes", esp_get_minimum_free_heap_size());

  /* Handle unwanted resets */
  bool unwantedReset = false;
  esp_reset_reason_t resetReason = esp_reset_reason();
  if (resetReason == ESP_RST_PANIC ||     // Software reset due to exception/panic.
      resetReason == ESP_RST_INT_WDT ||   // Reset (software or hardware) due to interrupt watchdog.
      resetReason == ESP_RST_TASK_WDT ||  // Reset due to task watchdog.
      resetReason == ESP_RST_WDT) {       // Reset due to other watchdogs.
    ESP_LOGE(TAG, "Discovered unwanted reset reason!");
    unwantedReset = true;
  }

  /* Print wakeup cause */
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  if (cause == ESP_SLEEP_WAKEUP_TIMER) {
    ESP_LOGI(TAG, "Wake-up cause: RTC timer");
  } else if (cause == ESP_SLEEP_WAKEUP_UNDEFINED) {
    ESP_LOGI(TAG, "Wake-up cause: Power-on reset");
  } else {
    ESP_LOGI(TAG, "Wake-up cause code: %d", cause);
  }

  ESP_LOGI(TAG, "setup...");

  /* Application inits */
  Memory::init();
  HAL::init(Memory::readRotation());
  HAL::setTftBacklight(Memory::readBrightness());
  printf("Detected HW_VERSION = V%u.%u\n", HW_VERSION_MAJOR, HW_VERSION_MINOR);

  /* Hardware Test */
  if (!Memory::readHwTestPassed()) {
    handleHwTest(resetReason);
    HAL::restart();
  }

  /* Is first calibration? */
  bool firstCali = !Memory::readFirstCalibration();

  /* Show HALENG icon */
  if (!unwantedReset && !firstCali) { drawStartupScreen(); }

  /* Init button event queue & task */
  QueueHandle_t buttonEventQueue;
  buttonEventQueue = xQueueCreate(10, sizeof(buttonEvent_t));
  static buttonHandlerTaskConfig_t buttonHandlerTaskConfig = {
    .buttonEventQueue = buttonEventQueue
  };
  initButtonHandlerTask(&buttonHandlerTaskConfig);

  /* Handle first Calibration (after button task) */
  if (firstCali) {
    handleCalibration(buttonEventQueue, true);
  }

  /* Init other tasks */
  static menuHandlerTaskConfig_t menuHandlerTaskConfig = {
    .buttonEventQueue = buttonEventQueue
  };
  initMenuHandlerTask(&menuHandlerTaskConfig);
  initI2cMonitorTask();

  /* main_task loop... */
  ESP_LOGI(TAG, "loop...");
  for (;;) {
    HAL::delay(portMAX_DELAY); // nothing to do here
    //TODO: some task monitoring here?
  }
  HAL::restart(); // should never be reached
}

/* Static functions */
static void drawStartupScreen() {
  const uint8_t Y_START = 4;
  HAL::tft.push(true);
  HAL::tft.clear();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.drawText("V" FW_VERSION, (TFT::WIDTH - HAL::tft.textWidth("V" FW_VERSION))/2, Y_START+4);
  HAL::tft.textFont(FONT_TITLE_BIG);
  uint8_t titleWidth = HAL::tft.textWidth("I C Doctor");
  HAL::tft.drawText("I C Doctor", (TFT::WIDTH - titleWidth)/2, Y_START+16+8);
  HAL::tft.textFont(FONT_TEXT);
  HAL::tft.drawText("2", 54, Y_START+16+8);
  HAL::tft.drawLine(TFT::WIDTH/2-titleWidth/2-2, Y_START+16+8+32+2, TFT::WIDTH/2+titleWidth/2+2, Y_START+16+8+32+2);
  HAL::tft.drawBitImage((uint8_t*)haleng_icon_128x128, 112/2, Y_START+32+2+8+16+16, 128, 128);
  HAL::tft.textFont(FONT_TEXT);
  // HAL::tft.drawText("made by HALENG", (TFT::WIDTH - HAL::tft.textWidth("made by HALENG"))/2, TFT::HEIGHT-48);
  HAL::tft.stroke(COLOR_CURSOR);
  HAL::tft.drawText(PRODUCT_URL, (TFT::WIDTH - HAL::tft.textWidth(PRODUCT_URL))/2, TFT::HEIGHT-48+20);
  HAL::tft.update();
  HAL::tft.pop();
  HAL::delay(SHOW_HALENG_ICON_DELAY);
}
