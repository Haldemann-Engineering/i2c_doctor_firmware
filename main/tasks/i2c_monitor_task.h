/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef I2C_MONITOR_TASK_H
#define I2C_MONITOR_TASK_H

#include "globals.h"
#include "i2c_diagnose.h"

extern SemaphoreHandle_t i2cMonitorSemaphore;

void initI2cMonitorTask();

#endif /* I2C_MONITOR_TASK_H */
