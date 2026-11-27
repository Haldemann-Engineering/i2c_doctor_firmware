/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "games.h"

bool showPausePopup(QueueHandle_t buttonEventQueue, bool ignoreFirstRelease) {
    buttonEvent_t ev;
    bool selection = true;
    bool hasSelected = false;
    /* Draw paused overlay */
    HAL::tft.push(true);
    HAL::tft.textFont(FONT_TITLE);
    const char* pausedStr = "PAUSED";
    int16_t pausedX = (TFT::WIDTH - HAL::tft.textWidth(pausedStr)) / 2;
    int16_t pausedY = 110;
    HAL::tft.stroke(COLOR_BLACK);
    HAL::tft.drawText(pausedStr, pausedX-1, pausedY-1);
    HAL::tft.drawText(pausedStr, pausedX+1, pausedY-1);
    HAL::tft.drawText(pausedStr, pausedX-1, pausedY+1);
    HAL::tft.drawText(pausedStr, pausedX+1, pausedY+1);
    HAL::tft.stroke(COLOR_ORANGE);
    HAL::tft.drawText(pausedStr, pausedX, pausedY);
    HAL::tft.pop();
    xQueueReset(buttonEventQueue);
    while (!hasSelected) {
        drawSelectionPopUp(selection, "BACK", "CONTINUE");
        HAL::tft.update();
        if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(POPUP_DELAY))) {
            if (ev.type == BUTTON_EVENT_PRESSED && (ev.id == BUTTON_UP || ev.id == BUTTON_DOWN)) {
                selection = !selection;
            }
            if (ev.type == BUTTON_EVENT_RELEASED && ev.id == BUTTON_MIDDLE) {
                if (!ignoreFirstRelease) { hasSelected = true; }
                ignoreFirstRelease = false;
            }
        }
    }
    return selection;
}

void showGameOverScreen(QueueHandle_t buttonEventQueue, const char *title, uint16_t titleColor, const char *scoreStr, const char *bestStr, bool newRecord) {
    char s1[28];
    char s2[28];
    uint8_t Y_TITLE = 40;
    uint8_t Y_SCORE = 100;
    uint8_t Y_BEST  = 130;
    snprintf(s1, sizeof(s1), "Score :  %s", scoreStr);
    snprintf(s2, sizeof(s2), "Best :   %s", bestStr);
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.stroke(titleColor);
    HAL::tft.textFont(FONT_TITLE_BIG);
    HAL::tft.drawText(title, (TFT::WIDTH - HAL::tft.textWidth(title)) / 2, Y_TITLE);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.drawText(s1, (TFT::WIDTH - HAL::tft.textWidth(s1)) / 2, Y_SCORE);
    HAL::tft.drawText(s2, (TFT::WIDTH - HAL::tft.textWidth(s2)) / 2, Y_BEST);
    if (newRecord) {
        const char *rec = "NEW RECORD!";
        HAL::tft.stroke(COLOR_GOOD);
        HAL::tft.textFont(FONT_TITLE);
        HAL::tft.drawText(rec, (TFT::WIDTH - HAL::tft.textWidth(rec)) / 2, 165);
    }
    HAL::tft.update();
    HAL::tft.pop();
    HAL::delay(1000); // min show game over screen time
    showExitPopup(buttonEventQueue);
}

void showExitPopup(QueueHandle_t buttonEventQueue) {
    buttonEvent_t ev;
    xQueueReset(buttonEventQueue);
    while (1) {
        drawSelectionPopUp(false, "BACK", "");
        HAL::tft.update();
        if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(POPUP_DELAY))) {
            if (ev.type == BUTTON_EVENT_RELEASED && ev.id == BUTTON_MIDDLE) {
                break;
            }
        }
    }
}
