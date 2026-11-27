/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#pragma once

#include "../menu_actions.h"
#include "esp_random.h"
#include "game_score.h"
#include "globals.h"

bool showPausePopup(QueueHandle_t buttonEventQueue, bool ignoreFirstRelease = false);
void showExitPopup(QueueHandle_t buttonEventQueue);
void showGameOverScreen(QueueHandle_t buttonEventQueue, const char *title, uint16_t titleColor, const char *scoreStr, const char *bestStr, bool newRecord = false);
