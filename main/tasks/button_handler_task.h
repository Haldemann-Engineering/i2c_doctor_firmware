/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef BUTTON_HANDLER_TASK_H
#define BUTTON_HANDLER_TASK_H

#include "globals.h"

typedef struct {
  QueueHandle_t buttonEventQueue;
} buttonHandlerTaskConfig_t;

void initButtonHandlerTask(buttonHandlerTaskConfig_t *configPtr);
void setButtonRepeatSpeed(uint32_t speed);

#endif /* BUTTON_HANDLER_TASK_H */
