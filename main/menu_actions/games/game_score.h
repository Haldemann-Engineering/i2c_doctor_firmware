/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#pragma once
#include <stdint.h>

uint8_t  gameScore_getTrivia();
uint16_t gameScore_getSnake();
uint16_t gameScore_getPull();
uint16_t gameScore_getJumpRun();

void gameScore_setTrivia(uint8_t score);
void gameScore_setSnake(uint16_t score);
void gameScore_setPull(uint16_t ms);
void gameScore_setJumpRun(uint16_t sec);
