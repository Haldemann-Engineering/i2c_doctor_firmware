/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "games.h"

#define EXIT_ON_LONG_PRESS_MS 2000

struct TriviaQ {
    const char *q;
    const char *a;
    const char *b;
    const char *c;
    uint8_t correct;
};

static const TriviaQ questions[30] = {
    /* A answers (correct=0) */
    {"Standard Mode speed?",  "100kHz",  "400kHz",  "1000kHz", 0},
    {"7-bit usable addrs?",   "112",     "120",     "128",     0},
    {"General call addr?",    "0x00",    "0x7F",    "0xFF",    0},
    {"SDA/SCL :  open-?",     "drain",   "source",  "collect", 0},
    {"ACK :  SDA pulled?",    "LOW",     "HIGH",    "Float",   0},
    {"Write bit (R/W) = ?",   "0",       "1",       "X",       0},
    {"Clock stretch :  ? LOW", "SCL",    "SDA",     "Both",    0},
    {"10b addr byte1 MSB?",   "11110xx", "11100xx", "11000xx", 0},
    {"Min sink current 100kHz?", "3mA",  "6mA",     "10mA",    0},
    {"Min sink current 400kHz?", "3mA",  "6mA",     "10mA",    0},
    /* B answers (correct=1) */
    {"Fast Mode speed?",      "100kHz",  "400kHz",  "1MHz",    1},
    {"I2C uses ? wires",      "1",       "2",       "3",       1},
    {"START :  SCL state?",   "LOW",     "HIGH",    "Float",   1},
    {"Bus idle state?",       "LOW",     "HIGH",    "Float",   1},
    {"NACK :  SDA state?",    "LOW",     "HIGH",    "Float",   1},
    {"5V & 10k -> I = ?",     "0.3mA",   "0.5mA",   "1.0mA",   1},
    {"Fast Mode Plus speed?", "400kHz",  "1MHz",    "3.4MHz",  1},
    {"10-bit addr bytes?",    "1",       "2",       "3",       1},
    {"STOP :  SCL state?",    "LOW",     "HIGH",    "Float",   1},
    {"Ultra Fast Mode speed?", "1MHz",   "5MHz",    "10MHz",   1},
    /* C answers (correct=2) */
    {"High Speed Mode = ?",   "1.0MHz",  "2.2MHz",  "3.4MHz",  2},
    {"Max 10-bit addrs?",     "512",     "1008",    "1024",    2},
    {"3.3V & 4.7k -> I = ?",  "0.1mA",   "0.4mA",   "0.7mA",   2},
    {"Max cap/bus line?",     "100pF",   "200pF",   "400pF",   2},
    {"Min logic VIH = ? x VCC", "0.3",   "0.5",     "0.7",     2},
    {"Read bit (R/W) = ?",    "X",       "0",       "1",       2},
    {"3.3V & 2.2k -> I = ?",  "0.7mA",   "1.1mA",   "1.5mA",   2},
    {"7-bit addr bits?",      "5",       "6",       "7",       2},
    {"Standard Mode rise time?", "250ns", "500ns",  "1us",     2},
    {"Min sink current 1MHz?", "6mA",    "10mA",    "20mA",    2},
};

static void drawTrivia(const TriviaQ &qn, uint8_t sel, uint8_t qNum) {
    const char *opts[3] = {qn.a, qn.b, qn.c};
    const char *labels[4] = {"A )", "B )", "C )"};
    char numBuf[12];
    char buf[24];
    /* Clear screen and draw question number */
    uint8_t X_START = 15;
    uint8_t X_START_2 = 30;
    HAL::tft.push(true);
    HAL::tft.clear();
    snprintf(numBuf, sizeof(numBuf), "Q %u/10", qNum);
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.textFont(FONT_TEXT_SMALL);
    HAL::tft.drawText(numBuf, X_START, 14);
    /* Draw question text */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.textFont(FONT_TITLE);
    HAL::tft.drawText(qn.q, X_START, 50);
    /* Draw answer options with selection highlight */
    for (uint8_t i = 0; i < 3; i++) {
        uint16_t y = 90 + i * 46;
        if (i == sel) {
            HAL::tft.fill(COLOR_CURSOR);
            HAL::tft.noStroke();
            HAL::tft.drawRectangle(8, y - 6, 224, 32);
        }
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.textFont(FONT_TITLE);
        snprintf(buf, sizeof(buf), "%s   %s", labels[i], opts[i]);
        HAL::tft.drawText(buf, X_START_2, y);
    }
    /* Update display */
    HAL::tft.update();
    HAL::tft.pop();
}

static void drawFeedback(bool correct, const TriviaQ &qn, uint8_t score) {
    const char *opts[3] = {qn.a, qn.b, qn.c};
    char scoreBuf[20];
    char buf[20];
    /* Clear and draw result message */
    uint8_t X_START = 30;
    uint8_t Y_START = 80;
    uint8_t Y_ANSWER = 115;
    uint8_t Y_SCORE = 160;
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.textFont(FONT_TITLE);
    HAL::tft.stroke(correct ? COLOR_GOOD : COLOR_BAD);
    HAL::tft.drawText(correct ? "CORRECT!" : "WRONG", X_START, Y_START);
    /* Show correct answer if wrong */
    if (!correct) {
        snprintf(buf, sizeof(buf), "-> %s", opts[qn.correct]);
        HAL::tft.stroke(COLOR_TEXT);
        HAL::tft.textFont(FONT_TEXT);
        HAL::tft.drawText(buf, X_START, Y_ANSWER);
    }
    /* Draw current score */
    snprintf(scoreBuf, sizeof(scoreBuf), "Score: %u / 10", score);
    HAL::tft.stroke(COLOR_TEXT_WEAK);
    HAL::tft.textFont(FONT_TEXT_SMALL);
    HAL::tft.drawText(scoreBuf, X_START, Y_SCORE);
    /* Update and wait */
    HAL::tft.update();
    HAL::tft.pop();
    vTaskDelay(pdMS_TO_TICKS(1000));
}

void handleGameTrivia(QueueHandle_t buttonEventQueue) {
    uint8_t idx[30];
    uint8_t score = 0;
    uint8_t sel = 0;
    uint8_t best;
    char s1[20];
    char s2[20];
    buttonEvent_t ev;
    /* Fisher-Yates shuffle, use first 10 */
    for (uint8_t i = 0; i < 30; i++) { idx[i] = i; }
    for (uint8_t i = 29; i > 0; i--) {
        uint8_t j = esp_random() % (i + 1);
        uint8_t tmp = idx[i];
        idx[i] = idx[j];
        idx[j] = tmp;
    }
    /* Ask 10 questions */
    for (uint8_t q = 0; q < 10; q++) {
        const TriviaQ &qn = questions[idx[q]];
        sel = 0;
        bool answered = false;
        drawTrivia(qn, sel, q + 1);
        xQueueReset(buttonEventQueue); // ignore previously pressed buttons
        /* Wait for answer selection */
        while (!answered) {
            if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(100)) != pdTRUE) { continue; }
            /* pause when long press */
            if (ev.type == BUTTON_EVENT_LONG_PRESS && ev.id == BUTTON_MIDDLE) {
                /* when BACK selected -> return */
                if (!showPausePopup(buttonEventQueue, true)) { return; }
                drawTrivia(qn, sel, q + 1); // redraw to clear popup
            }
            if (ev.type != BUTTON_EVENT_RELEASED) { continue; }
            if (ev.id == BUTTON_UP) {
                sel = (sel + 2) % 3;
                drawTrivia(qn, sel, q + 1);
            } else if (ev.id == BUTTON_DOWN) {
                sel = (sel + 1) % 3;
                drawTrivia(qn, sel, q + 1);
            } else if (ev.id == BUTTON_MIDDLE) {
                answered = true;
                if (sel == qn.correct) { score++; }
                drawFeedback(sel == qn.correct, qn, score);
            }
        }
    }
    /* Check and update best score */
    best = gameScore_getTrivia();
    bool newRecord = score > best;
    if (newRecord) { gameScore_setTrivia(score); best = score; }
    /* Game Over screen */
    const char *title;
    uint16_t titleColor;
    if (score >= 10)      { title = "PERFECT :D"; titleColor = COLOR_GOOD; }
    else if (score >= 7)  { title = "GOOD :)";    titleColor = COLOR_GOOD; }
    else if (score >= 4)  { title = "MID :|";     titleColor = COLOR_WARN; }
    else                  { title = "BAD :(";      titleColor = COLOR_BAD;  }
    snprintf(s1, sizeof(s1), "%u / 10", score);
    snprintf(s2, sizeof(s2), "%u / 10", best);
    showGameOverScreen(buttonEventQueue, title, titleColor, s1, s2, newRecord);
}
