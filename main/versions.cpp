/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include <stdio.h> // snprintf
#include "versions.h"

/* Global variables */
uint8_t HW_VERSION_MAJOR = 1;
uint8_t HW_VERSION_MINOR = 0;

/* Global functions */
const char* getHwVersionStr() {
    static char hwVersionBuf[8] = "0.0";
    snprintf(hwVersionBuf, sizeof(hwVersionBuf), "%u.%u", HW_VERSION_MAJOR, HW_VERSION_MINOR);
    return hwVersionBuf;
}
