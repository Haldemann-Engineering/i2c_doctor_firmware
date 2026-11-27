/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "game_score.h"
#include "esp_err.h"
#include "nvm.h"

#define NS "games"

uint8_t gameScore_getTrivia() {
    uint8_t v = 0;
    nvm_open(NS, false);
    nvm_getUInt8("triviaBest", &v);
    nvm_close();
    return v;
}

uint16_t gameScore_getSnake() {
    uint16_t v = 0;
    nvm_open(NS, false);
    nvm_getUInt16("snakeBest", &v);
    nvm_close();
    return v;
}

uint16_t gameScore_getPull() {
    uint16_t v = 0;
    nvm_open(NS, false);
    nvm_getUInt16("pullBest", &v);
    nvm_close();
    return (v == 0) ? 9999 : v;
}

void gameScore_setTrivia(uint8_t score) {
    nvm_open(NS, true);
    nvm_setUInt8("triviaBest", score);
    nvm_commit();
    nvm_close();
}

void gameScore_setSnake(uint16_t score) {
    nvm_open(NS, true);
    nvm_setUInt16("snakeBest", score);
    nvm_commit();
    nvm_close();
}

void gameScore_setPull(uint16_t ms) {
    nvm_open(NS, true);
    nvm_setUInt16("pullBest", ms);
    nvm_commit();
    nvm_close();
}

uint16_t gameScore_getJumpRun() {
    uint16_t v = 0;
    nvm_open(NS, false);
    nvm_getUInt16("jumpBest", &v);
    nvm_close();
    return v;
}

void gameScore_setJumpRun(uint16_t sec) {
    nvm_open(NS, true);
    nvm_setUInt16("jumpBest", sec);
    nvm_commit();
    nvm_close();
}
