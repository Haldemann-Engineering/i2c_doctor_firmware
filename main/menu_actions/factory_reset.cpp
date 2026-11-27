/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "menu_actions.h"

/* Defines */
//...

/* Structures */
//...

/* Function prototypes */
//...

/* Global variables */
static const char *TAG = "FACTORY_RESET";

/* Global functions */
void handleFactoryReset(QueueHandle_t buttonEventQueue) {
    buttonEvent_t ev;
    bool selection = false;
    bool hasSelected = false;
    /* Confirmation screen */
    drawActionScreenTitle("FACTORY RESET");
    HAL::tft.push();
    HAL::tft.stroke(COLOR_WARN);
    HAL::tft.textFont(FONT_TEXT);
    const char *line1 = "Resets all settings, scores,";
    const char *line2 = "and calibrations to";
    const char *line3 = "factory defaults.";
    HAL::tft.drawText(line1, (TFT::WIDTH - HAL::tft.textWidth(line1)) / 2, 80);
    HAL::tft.drawText(line2, (TFT::WIDTH - HAL::tft.textWidth(line2)) / 2, 100);
    HAL::tft.drawText(line3, (TFT::WIDTH - HAL::tft.textWidth(line3)) / 2, 120);
    HAL::tft.pop();
    xQueueReset(buttonEventQueue);
    while (!hasSelected) {
        drawSelectionPopUp(selection, "CANCEL", "RESET");
        HAL::tft.update();
        if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(POPUP_DELAY))) {
            if (ev.type == BUTTON_EVENT_PRESSED && (ev.id == BUTTON_UP || ev.id == BUTTON_DOWN)) {
                selection = !selection;
            }
            if (ev.type == BUTTON_EVENT_RELEASED && ev.id == BUTTON_MIDDLE) { hasSelected = true; }
        }
    }
    if (!selection) { return; }
    /* Execute reset */
    bool ok = Memory::factoryReset();
    /* apply display settings when ok */
    if (ok) {
        uint16_t rotation = Memory::readRotation();
        HAL::setButtonRotation(rotation);
        HAL::tft.init((TFT::rotation_t)(rotation));
        HAL::setTftBacklight(Memory::readBrightness());
    }
    /* Result screen */
    HAL::tft.push(true);
    HAL::tft.clear();
    HAL::tft.textFont(FONT_TITLE_BIG);
    if (ok) {
        HAL::tft.stroke(COLOR_GOOD);
        const char *msg = "DONE";
        HAL::tft.drawText(msg, (TFT::WIDTH - HAL::tft.textWidth(msg)) / 2, 100);
    } else {
        HAL::tft.stroke(COLOR_BAD);
        const char *msg = "ERROR";
        HAL::tft.drawText(msg, (TFT::WIDTH - HAL::tft.textWidth(msg)) / 2, 80);
        HAL::tft.textFont(FONT_TEXT);
        HAL::tft.stroke(COLOR_TEXT_WEAK);
        const char *sub = "No factory calis found.";
        HAL::tft.drawText(sub, (TFT::WIDTH - HAL::tft.textWidth(sub)) / 2, 120);
    }
    HAL::tft.pop();
    /* PopUp */
    xQueueReset(buttonEventQueue); // ignore previously pressed buttons
    hasSelected = false;
    while (!hasSelected) {
            drawSelectionPopUp(false, ok ? "RESTART" : "BACK", "");
            HAL::tft.update();
            if (xQueueReceive(buttonEventQueue, &ev, pdMS_TO_TICKS(POPUP_DELAY))) {
            ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", ev.id, ev.type, ev.dt);
            if (ev.type == BUTTON_EVENT_RELEASED && ev.id == BUTTON_MIDDLE) {
                hasSelected = true;
            }
        }
    }
    /* Restart when factory reset was ok (to make sure all settings are re-applied) */
    if (ok) { HAL::restart(); }
}
