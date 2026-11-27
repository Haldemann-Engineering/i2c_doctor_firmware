/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "games.h"

#define GRID_W    24
#define GRID_H    24
#define CELL      10
#define MAX_LEN   (GRID_W * GRID_H)

/* Direction: 0=UP 1=RIGHT 2=DOWN 3=LEFT */
static const int8_t DX[4] = {0, 1, 0, -1};
static const int8_t DY[4] = {-1, 0, 1, 0};

struct Snake {
    uint8_t x[MAX_LEN];
    uint8_t y[MAX_LEN];
    uint16_t len;
    uint8_t dir;
};

static void placeFood(uint8_t *fx, uint8_t *fy, const Snake *s) {
    bool onSnake = true;
    uint8_t rx;
    uint8_t ry;
    while (onSnake) {
        rx = (uint8_t)(esp_random() % GRID_W);
        ry = (uint8_t)(esp_random() % GRID_H);
        onSnake = false;
        for (uint16_t i = 0; i < s->len; i++) {
            if (s->x[i] == rx && s->y[i] == ry) {
                onSnake = true;
                break;
            }
        }
    }
    *fx = rx;
    *fy = ry;
}

static void drawSnakeFrame(const Snake *s, uint8_t fx, uint8_t fy, uint16_t score) {
    const int16_t OX = 0;
    const int16_t OY = 0;
    HAL::tft.push(true);
    HAL::tft.clear();
    /* Draw food as red circle */
    HAL::tft.fill(COLOR_RED);
    HAL::tft.noStroke();
    HAL::tft.drawCircle(OX + fx * CELL + CELL / 2, OY + fy * CELL + CELL / 2, CELL / 2 - 1);
    /* Draw body segments (from tail to neck) */
    HAL::tft.fill(COLOR_CURSOR);
    HAL::tft.noStroke();
    for (uint16_t i = 1; i < s->len; i++) {
        HAL::tft.drawRectangle(OX + s->x[i] * CELL + 1, OY + s->y[i] * CELL + 1, CELL - 2, CELL - 2);
    }
    /* Draw head */
    HAL::tft.fill(COLOR_TEXT);
    HAL::tft.noStroke();
    HAL::tft.drawRectangle(OX + s->x[0] * CELL, OY + s->y[0] * CELL, CELL, CELL);
    /* Draw score (top right) */
    char scoreBuf[16];
    snprintf(scoreBuf, sizeof(scoreBuf), "%u", score);
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.textFont(FONT_TEXT_SMALL);
    HAL::tft.drawText(scoreBuf, 240 - HAL::tft.textWidth(scoreBuf) - 4, 4);
    HAL::tft.update();
    HAL::tft.pop();
}

void handleGameSnake(QueueHandle_t buttonEventQueue) {
    Snake s;
    uint8_t fx;
    uint8_t fy;
    uint16_t score;
    uint16_t best;
    uint32_t stepMs;
    uint32_t lastMoveMs;
    uint32_t nowMs;
    bool paused;
    bool alive;
    bool ate;
    bool longClick = false;
    uint8_t newDir;
    uint8_t nx;
    uint8_t ny;
    char s1[24];
    char s2[24];
    buttonEvent_t ev;
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    /* Initialize snake */
    s.len = 3;
    s.dir = 1;
    s.x[0] = 5;
    s.y[0] = 12;
    s.x[1] = 4;
    s.y[1] = 12;
    s.x[2] = 3;
    s.y[2] = 12;
    score = 0;
    stepMs = 150;
    paused = false;
    alive = true;
    placeFood(&fx, &fy, &s);
    lastMoveMs = HAL::millis();
    /* Game loop */
    while (alive) {
        nowMs = HAL::millis();
        /* Process buttons non-blocking */
        if (xQueueReceive(buttonEventQueue, &ev, 0) == pdTRUE) {
            if (ev.type == BUTTON_EVENT_PRESSED) {
                if (ev.id == BUTTON_UP) {
                    if      (s.dir == 0) { s.dir = 1; }
                    else if (s.dir == 1) { s.dir = 0; }
                    else if (s.dir == 2) { s.dir = 1; } // avoid reverse
                    else                 { s.dir = 0; }
                } else if (ev.id == BUTTON_DOWN) {
                    if      (s.dir == 2) { s.dir = 3; }
                    else if (s.dir == 3) { s.dir = 2; }
                    else if (s.dir == 0) { s.dir = 3; } // avoid reverse
                    else                 { s.dir = 2; }
                }
            } else if (ev.type == BUTTON_EVENT_RELEASED && ev.id == BUTTON_MIDDLE) {
                paused = true;
                longClick = false;
            } else if (ev.type == BUTTON_EVENT_LONG_PRESS && ev.id == BUTTON_MIDDLE) {
                paused = true;
                longClick = true;
            }
        }
        if (paused) {
            /* when BACK selected -> return */
            if (!showPausePopup(buttonEventQueue, longClick)) { return; }
            paused = false;
        } else if (nowMs - lastMoveMs >= stepMs) {
            /* Advance game when step time elapsed */
            lastMoveMs = nowMs;
            newDir = s.dir;
            /* Wrap-around: exit one side, enter the opposite */
            nx = (uint8_t)((s.x[0] + DX[newDir] + GRID_W) % GRID_W);
            ny = (uint8_t)((s.y[0] + DY[newDir] + GRID_H) % GRID_H);
            /* Self collision */
            for (uint16_t i = 0; i < s.len; i++) {
                if (s.x[i] == nx && s.y[i] == ny) {
                    alive = false;
                    break;
                }
            }
            if (alive) {
                ate = (nx == fx && ny == fy);
                if (ate) {
                    s.len++;
                    memmove(&s.x[1], &s.x[0], (s.len - 1) * sizeof(s.x[0]));
                    memmove(&s.y[1], &s.y[0], (s.len - 1) * sizeof(s.y[0]));
                    score++;
                    /* Increase speed every 5 items */
                    if ((score % 5) == 0 && stepMs > 60) {
                        stepMs -= 20;
                        if (stepMs < 60) { stepMs = 60; }
                    }
                    placeFood(&fx, &fy, &s);
                } else {
                    memmove(&s.x[1], &s.x[0], (s.len - 1) * sizeof(s.x[0]));
                    memmove(&s.y[1], &s.y[0], (s.len - 1) * sizeof(s.y[0]));
                }
                s.x[0] = nx;
                s.y[0] = ny;
                drawSnakeFrame(&s, fx, fy, score);
            }
        } else {
            drawSnakeFrame(&s, fx, fy, score);
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
    /* Update highscore */
    best = gameScore_getSnake();
    bool newRecord = score > best;
    if (newRecord) { gameScore_setSnake(score); best = score; }
    /* Game Over screen */
    snprintf(s1, sizeof(s1), "%u", score);
    snprintf(s2, sizeof(s2), "%u", best);
    showGameOverScreen(buttonEventQueue, "GAME OVER", COLOR_BAD, s1, s2, newRecord);
}
