/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "games.h"

#define ROUNDS         3
#define SDA_HIGH_Y     70
#define SDA_LOW_Y      170
#define FALL_FRAMES    10
#define FALL_FRAME_MS  10
#define RISE_FRAMES    5
#define RISE_FRAME_MS  10

static void drawSdaLine(int16_t sdaY) {
    HAL::tft.drawLine(32, sdaY, 238, sdaY);
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.textFont(FONT_TEXT_SMALL);
    HAL::tft.drawText("SDA", 16, sdaY - 8);
}

static void showFalseStart(QueueHandle_t buttonEventQueue) {
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.stroke(COLOR_BAD);
    HAL::tft.textFont(FONT_TITLE);
    HAL::tft.drawText("False start!", (TFT::WIDTH - HAL::tft.textWidth("False start!")) / 2, 110);
    HAL::tft.update();
    HAL::tft.pop();
    xQueueReset(buttonEventQueue);
    vTaskDelay(pdMS_TO_TICKS(1200));
    xQueueReset(buttonEventQueue);
}

void handleGamePullItUp(QueueHandle_t buttonEventQueue) {
    uint32_t times[ROUNDS];
    uint32_t best;
    uint16_t record;
    bool newRecord;
    char buf1[24];
    char buf2[24];
    char buf3[24];
    char bufBest[24];
    char bufRecord[24];
    char roundBuf[16];
    char timeBuf[24];
    buttonEvent_t ev;
    xQueueReset(buttonEventQueue);
    /* Play 3 rounds */
    for (uint8_t round = 0; round < ROUNDS; round++) {
        bool roundDone = false;
        while (!roundDone) {
            uint32_t waitMs = 2000 + (esp_random() % 3001);
            uint32_t deadline = HAL::millis() + waitMs;
            bool falseStart = false;
            bool doExit = false;
            /* Wait for idle period */
            snprintf(roundBuf, sizeof(roundBuf), "Round  %u / %u", (unsigned)(round + 1), (unsigned)ROUNDS);
            while (HAL::millis() < deadline && !falseStart && !doExit) {
                /* Show idle bus */
                HAL::tft.push(true);
                HAL::tft.clear();
                HAL::tft.stroke(COLOR_TEXT_WEAK);
                HAL::tft.textFont(FONT_TEXT_SMALL);
                HAL::tft.drawText(roundBuf, (TFT::WIDTH - HAL::tft.textWidth(roundBuf)) / 2, 20);
                HAL::tft.drawText("Bus idle...", (TFT::WIDTH - HAL::tft.textWidth("Bus idle...")) / 2, 40);
                HAL::tft.stroke(COLOR_GOOD);
                drawSdaLine(SDA_HIGH_Y);
                HAL::tft.update();
                HAL::tft.pop();
                if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(30)) == pdTRUE) {
                    if (ev.type == BUTTON_EVENT_PRESSED && ev.id == BUTTON_UP) {
                        falseStart = true;
                    } else if (ev.type == BUTTON_EVENT_RELEASED && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_DOWN)) {
                        uint32_t pauseTime = HAL::millis();
                        if (!showPausePopup(buttonEventQueue)) { doExit = true; }
                        deadline += HAL::millis() - pauseTime;
                    } else if (ev.type == BUTTON_EVENT_LONG_PRESS && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_DOWN)) {
                        uint32_t pauseTime = HAL::millis();
                        if (!showPausePopup(buttonEventQueue, true)) { doExit = true; }
                        deadline += HAL::millis() - pauseTime;
                    }
                }
            }
            if (doExit) { return; }
            if (falseStart) {
                showFalseStart(buttonEventQueue);
                continue;
            }
            /* Animate SDA falling HIGH -> LOW */
            for (uint8_t frame = 0; frame < FALL_FRAMES && !falseStart && !doExit; frame++) {
                int16_t sdaY = SDA_HIGH_Y + (int16_t)((SDA_LOW_Y - SDA_HIGH_Y) * frame / FALL_FRAMES);
                bool atBottom = (frame == FALL_FRAMES - 1);
                HAL::tft.push(true);
                HAL::tft.clear();
                HAL::tft.stroke(COLOR_TEXT_WEAK);
                HAL::tft.textFont(FONT_TEXT_SMALL);
                HAL::tft.drawText(roundBuf, (TFT::WIDTH - HAL::tft.textWidth(roundBuf)) / 2, 20);
                HAL::tft.stroke(atBottom ? COLOR_BAD : COLOR_WARN);
                drawSdaLine(sdaY);
                HAL::tft.update();
                HAL::tft.pop();
                if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(FALL_FRAME_MS)) == pdTRUE) {
                    if (ev.type == BUTTON_EVENT_PRESSED && ev.id == BUTTON_UP) {
                        falseStart = true;
                    } else if (ev.type == BUTTON_EVENT_RELEASED && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_DOWN)) {
                        if (!showPausePopup(buttonEventQueue)) { doExit = true; }
                    } else if (ev.type == BUTTON_EVENT_LONG_PRESS && (ev.id == BUTTON_MIDDLE || ev.id == BUTTON_DOWN)) {
                        if (!showPausePopup(buttonEventQueue, true)) { doExit = true; }
                    }
                }
            }
            if (doExit) { return; }
            if (falseStart) {
                showFalseStart(buttonEventQueue);
                continue;
            }
            /* SDA is LOW — show reaction prompt and start timer */
            HAL::tft.push(true);
            HAL::tft.clear();
            HAL::tft.stroke(COLOR_TEXT_WEAK);
            HAL::tft.textFont(FONT_TEXT_SMALL);
            HAL::tft.drawText(roundBuf, (TFT::WIDTH - HAL::tft.textWidth(roundBuf)) / 2, 20);
            HAL::tft.stroke(COLOR_BAD);
            drawSdaLine(SDA_LOW_Y);
            HAL::tft.stroke(COLOR_TEXT);
            HAL::tft.textFont(FONT_TITLE);
            HAL::tft.drawText("PULL IT UP!", (TFT::WIDTH - HAL::tft.textWidth("PULL IT UP!")) / 2, 190);
            HAL::tft.stroke(COLOR_TEXT_WEAK);
            HAL::tft.textFont(FONT_TEXT_SMALL);
            HAL::tft.drawText("PRESS UP", (TFT::WIDTH - HAL::tft.textWidth("PRESS UP")) / 2, 220);
            HAL::tft.update();
            HAL::tft.pop();
            uint32_t startMs = HAL::millis();
            /* Wait for reaction */
            bool reacted = false;
            while (!reacted) {
                if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(30)) == pdTRUE) {
                    if (ev.type == BUTTON_EVENT_PRESSED && ev.id == BUTTON_UP) {
                        reacted = true;
                    }
                }
            }
            uint32_t reactionMs = HAL::millis() - startMs;
            times[round] = reactionMs;
            /* Animate SDA rising LOW -> HIGH */
            for (uint8_t frame = 0; frame < RISE_FRAMES; frame++) {
                int16_t sdaY = SDA_LOW_Y - (int16_t)((SDA_LOW_Y - SDA_HIGH_Y) * frame / RISE_FRAMES);
                HAL::tft.push(true);
                HAL::tft.clear();
                HAL::tft.stroke(COLOR_TEXT_WEAK);
                HAL::tft.textFont(FONT_TEXT_SMALL);
                HAL::tft.drawText(roundBuf, (TFT::WIDTH - HAL::tft.textWidth(roundBuf)) / 2, 20);
                HAL::tft.stroke(COLOR_GOOD);
                drawSdaLine(sdaY);
                HAL::tft.update();
                HAL::tft.pop();
                vTaskDelay(pdMS_TO_TICKS(RISE_FRAME_MS));
            }
            /* Show reaction time for 1500 ms */
            snprintf(timeBuf, sizeof(timeBuf), "%u ms", (unsigned)reactionMs);
            HAL::tft.push(true);
            HAL::tft.clear();
            HAL::tft.stroke(COLOR_TEXT_WEAK);
            HAL::tft.textFont(FONT_TEXT_SMALL);
            HAL::tft.drawText(roundBuf, (TFT::WIDTH - HAL::tft.textWidth(roundBuf)) / 2, 20);
            HAL::tft.stroke(COLOR_GOOD);
            drawSdaLine(SDA_HIGH_Y);
            HAL::tft.stroke(COLOR_TEXT);
            HAL::tft.textFont(FONT_TITLE);
            HAL::tft.drawText(timeBuf, (TFT::WIDTH - HAL::tft.textWidth(timeBuf)) / 2, 120);
            HAL::tft.update();
            HAL::tft.pop();
            vTaskDelay(pdMS_TO_TICKS(1500));
            roundDone = true;
        }
    }
    /* Compute best */
    best = times[0];
    for (uint8_t i = 1; i < ROUNDS; i++) {
        if (times[i] < best) { best = times[i]; }
    }
    /* Update NVM record if better */
    record = gameScore_getPull();
    newRecord = (best < (uint32_t)record);
    if (newRecord) {
        gameScore_setPull((uint16_t)best);
        record = (uint16_t)best;
    }
    /* Game Over screen */
    uint8_t Y_TITLE  = 20;
    uint8_t Y_R1     = 70;
    uint8_t Y_R2     = 95;
    uint8_t Y_R3     = 120;
    uint8_t Y_BEST   = 155;
    uint8_t Y_RECORD = 180;
    snprintf(buf1, sizeof(buf1), "R1 :  %u ms", (unsigned)times[0]);
    snprintf(buf2, sizeof(buf2), "R2 :  %u ms", (unsigned)times[1]);
    snprintf(buf3, sizeof(buf3), "R3 :  %u ms", (unsigned)times[2]);
    snprintf(bufBest, sizeof(bufBest), "Record :   %u ms", (unsigned)record);
    if (newRecord) { snprintf(bufRecord, sizeof(bufRecord), "NEW RECORD!"); }
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_TITLE_BIG);
    HAL::tft.drawText("Pull-it-up!", (TFT::WIDTH - HAL::tft.textWidth("Pull-it-up!")) / 2, Y_TITLE);
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(times[0] == best ? COLOR_GOOD : COLOR_TEXT);
    HAL::tft.drawText(buf1, (TFT::WIDTH - HAL::tft.textWidth(buf1)) / 2, Y_R1);
    HAL::tft.stroke(times[1] == best ? COLOR_GOOD : COLOR_TEXT);
    HAL::tft.drawText(buf2, (TFT::WIDTH - HAL::tft.textWidth(buf2)) / 2, Y_R2);
    HAL::tft.stroke(times[2] == best ? COLOR_GOOD : COLOR_TEXT);
    HAL::tft.drawText(buf3, (TFT::WIDTH - HAL::tft.textWidth(buf3)) / 2, Y_R3);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText(bufBest, (TFT::WIDTH - HAL::tft.textWidth(bufBest)) / 2, Y_BEST);
    if (newRecord) {
        HAL::tft.stroke(COLOR_GOOD);
        HAL::tft.textFont(FONT_TITLE);
        HAL::tft.drawText(bufRecord, (TFT::WIDTH - HAL::tft.textWidth(bufRecord)) / 2, Y_RECORD);
    }
    HAL::tft.update();
    HAL::tft.pop();
    showExitPopup(buttonEventQueue);
}
