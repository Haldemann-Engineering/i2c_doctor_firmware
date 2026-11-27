/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef VERSIONS_H
#define VERSIONS_H

#include <stdint.h> // uint8_t

/* Version defines & makros */
#define FW_VERSION_MAJOR 1
#define FW_VERSION_MINOR 2 //blup: keep updated!
#define FW_VERSION_PATCH 0

const char* getHwVersionStr();

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

#define FW_VERSION STR(FW_VERSION_MAJOR) "." STR(FW_VERSION_MINOR) "." STR(FW_VERSION_PATCH)
#define HW_VERSION getHwVersionStr()

extern uint8_t HW_VERSION_MAJOR;
extern uint8_t HW_VERSION_MINOR;

#define CHECK_MIN_FW_VERSION(reqMajor, reqMinor, reqPatch) \
    ((FW_VERSION_MAJOR > (reqMajor)) || \
    ((FW_VERSION_MAJOR == (reqMajor)) && (FW_VERSION_MINOR > (reqMinor))) || \
    ((FW_VERSION_MAJOR == (reqMajor)) && (FW_VERSION_MINOR == (reqMinor)) && (FW_VERSION_PATCH >= (reqPatch))))

inline bool CHECK_MIN_HW_VERSION(uint8_t reqMajor, uint8_t reqMinor) {
    return (
        (HW_VERSION_MAJOR > (reqMajor)) ||
        ((HW_VERSION_MAJOR == (reqMajor)) && (HW_VERSION_MINOR >= (reqMinor)))
    );
}

#endif /* VERSIONS_H */
