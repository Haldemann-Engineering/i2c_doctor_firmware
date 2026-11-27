/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "i2c_monitor_task.h"

/* Task defines */
#define I2C_MONITOR_TASK_STACK_SIZE (1024*4)
#define I2C_MONITOR_TASK_PRIORITY   1
#define I2C_MONITOR_TASK_DELAY      100

/* Global variables */
static const char *TAG = "I2C_MONITOR";
static TaskHandle_t i2cMonitorTaskHandle = NULL;
SemaphoreHandle_t i2cMonitorSemaphore = NULL;

/* Static functions */
static void i2cMonitorTask() {
  ESP_LOGI(TAG, "loop...");
  for (;;) {
    /* Only monitor as long as no menu action is selected and no fault injection is active
       (i2c_diagnose uses GPIO_T_RISE_SDA/SCL and GPIO_EN_T_RISE which conflict with fault injection ISRs) */
    if (!global_isMenuActionActive) {
      if (global_faultTaskFaultsInjectedCtr == 0) {
        if (xSemaphoreTake(i2cMonitorSemaphore, 0) == pdTRUE) {
          i2c_diagnose_results_t r = i2c_diagnose();
          xSemaphoreGive(i2cMonitorSemaphore);
          setStatusLEDs(&r);
        }
      } else {
        HAL::writeGPIO(GPIO_LED_Y, 1);
      }
    }
    HAL::delay(I2C_MONITOR_TASK_DELAY);
    // ESP_LOGW(TAG, "HighWaterMark = %d", uxTaskGetStackHighWaterMark(i2cMonitorTaskHandle));  // 1652 (last measured 09.10.26)
  }
}

/* Global functions */
void initI2cMonitorTask() {
  ESP_LOGI(TAG, "init");
  i2cMonitorSemaphore = xSemaphoreCreateBinary();
  xSemaphoreGive(i2cMonitorSemaphore); // make available initially
  xTaskCreate(
    (TaskFunction_t)(&i2cMonitorTask),
    "I2C_MONITOR_TASK",
    I2C_MONITOR_TASK_STACK_SIZE,
    NULL,
    I2C_MONITOR_TASK_PRIORITY,
    &i2cMonitorTaskHandle
  );
  configASSERT(i2cMonitorTaskHandle);
}
