/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef MENU_HANDLER_TASK_H
#define MENU_HANDLER_TASK_H

#include "globals.h"

typedef struct {
  QueueHandle_t buttonEventQueue;
} menuHandlerTaskConfig_t;

void initMenuHandlerTask(menuHandlerTaskConfig_t *configPtr);

#endif /* MENU_HANDLER_TASK_H */
