/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef OTA_UPDATE_H
#define OTA_UPDATE_H

#include "globals.h"

typedef enum {
    OTA_STATUS_IDLE        = 0,
    OTA_STATUS_IN_PROGRESS = 1,
    OTA_STATUS_SUCCESS     = 2,
    OTA_STATUS_FAILED      = 3,
    OTA_STATUS_VERSION_ERR = 4,
} ota_status_t;

void         ota_start_ap();
void         ota_stop_ap();
uint8_t      ota_get_progress();
ota_status_t ota_get_status();

#endif /* OTA_UPDATE_H */
