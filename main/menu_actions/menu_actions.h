/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef MENU_ACTIONS_H
#define MENU_ACTIONS_H

#include "globals.h"

#define POPUP_DELAY 100 // in ms

void handleDiagnose(QueueHandle_t buttonEventQueue);
void handleScan(QueueHandle_t buttonEventQueue);
void handlePullups(QueueHandle_t buttonEventQueue);
void handleLiveMonitor(QueueHandle_t buttonEventQueue);
void handleUsbLiveMonitor(void (*writeFn)(const char *), bool (*availableFn)(void));
void handleBusRecovery(QueueHandle_t buttonEventQueue);
void handleAddrConverter(QueueHandle_t buttonEventQueue);
void handleWriteByte(QueueHandle_t buttonEventQueue);
void handleWriteRegister(QueueHandle_t buttonEventQueue);
void handleReadBytes(QueueHandle_t buttonEventQueue);
void handleReadRegister(QueueHandle_t buttonEventQueue);
void handleRegDump(QueueHandle_t buttonEventQueue);
void handleStressTest(QueueHandle_t buttonEventQueue);
void handleSpeedScout(QueueHandle_t buttonEventQueue);
void handleContinuousScan(QueueHandle_t buttonEventQueue);
void handleAbout(QueueHandle_t buttonEventQueue);
void handleCalibration(QueueHandle_t buttonEventQueue, bool isFirst = false);
void handleFactoryReset(QueueHandle_t buttonEventQueue);
void handleSensorSimulator(QueueHandle_t buttonEventQueue);
void handleUsbBridge(QueueHandle_t buttonEventQueue);

void handleLongCable(int16_t actionValue, bool print = true);
void handleNoise(int16_t actionValue, bool print = true);
void handleClockStretch(int16_t actionValue, bool print = true);
void handleSdaHold(int16_t actionValue, bool print = true);
void handleManualSdaHold(QueueHandle_t buttonEventQueue);
void handleManualClockStretch(QueueHandle_t buttonEventQueue);
void syncFaultInjectionGPIOs();

void handleGameTrivia(QueueHandle_t buttonEventQueue);
void handleGameSnake(QueueHandle_t buttonEventQueue);
void handleGamePullItUp(QueueHandle_t buttonEventQueue);
void handleGameJumpRun(QueueHandle_t buttonEventQueue);

void drawCheckMark(int16_t x, int16_t y);
void drawHazard(int16_t x, int16_t y);
void drawCrossMark(int16_t x, int16_t y);

void drawActionScreenTitle(const char *title, uint16_t speed = 0);
void clearSelectionPopUp(bool hasChoice1, bool hasChoice2);
void drawSelectionPopUp(uint8_t selection, const char *choice1, const char *choice2);

void updateInjectedFaultValue(int16_t *faultValuePtr, int16_t value, bool isTaskFault);

#endif /* MENU_ACTIONS_H */
