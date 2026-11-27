/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "driver/uart.h"
#include "esp_log.h"
#include "i2c.h"
#include "i2c_diagnose.h"
#include "menu_actions.h"

/* Defines */
#define BRIDGE_UART_PORT    UART_NUM_0
#define BRIDGE_RX_BUF_SIZE  512
#define BRIDGE_TX_BUF_SIZE  512
#define BRIDGE_CMD_BUF_SIZE 128
#define BRIDGE_MAX_DATA_LEN 32

/* Function prototypes */
static void processCmd(const char *cmd, uint32_t *txCtr);
static void bridgeWrite(const char *str);
static int bridgeRead(uint8_t *data, uint32_t size);
static bool bridgeAvailable();

/* Global variables */
static const char *TAG = "USB_BRIDGE";
uint32_t speedHz;
bool hasAnyFaultsInjected = false;

/* Global functions */
void handleUsbBridge(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleUsbBridge()");
  speedHz = I2C_SPEED_HZ;
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, speedHz);
  HAL::i2cEnable(1);
  HAL::delay(5);
  /* Install UART driver for bidirectional access, then suppress logging to keep the channel clean */
  uart_driver_install(BRIDGE_UART_PORT, BRIDGE_RX_BUF_SIZE, BRIDGE_TX_BUF_SIZE, 0, NULL, 0);
  esp_log_level_set("*", ESP_LOG_NONE);
  bridgeWrite("=== I2C DOCTOR - USB/I2C BRIDGE ===\r\n");
  bridgeWrite("DIAGNOSE | SCAN | PROBE XX | READ XX N | WRITE XX YY.. | READ_REG XX XX N | WRITE_REG XX XX YY.. | SPEED XX\r\n");
  /* State */
  uint32_t rxCtr = 0;
  uint32_t txCtr = 0;
  char cmdBuf[BRIDGE_CMD_BUF_SIZE] = {0};
  uint8_t cmdLen = 0;
  bool isNewCmd = false;
  char lastCmd0[BRIDGE_CMD_BUF_SIZE] = "--";
  char lastCmd1[BRIDGE_CMD_BUF_SIZE] = {0};
  char lastCmd2[BRIDGE_CMD_BUF_SIZE] = {0};
  hasAnyFaultsInjected = false;
  /* save initial inectedFaultValues */
  injectedFaultValues_t initialInjectedFaultValues = global_injectedFaultValues;
  /* Layout constants */
  uint8_t X = 15;
  uint8_t X2 = 30;
  uint8_t X_STATUS = 140;
  uint8_t Y = 42;
  uint8_t LH = 28;
  xQueueReset(buttonEventQueue);
  while (1) {
    /* Draw status screen */
    drawActionScreenTitle("USB/I2C  BRIDGE");
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("Run \"bridge.py\" on your PC", X, Y+LH*0);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("RX/TX CTR :", X, Y+LH*1);
    HAL::tft.stroke(COLOR_CURSOR);
    char rxtxStr[24] = {0};
    snprintf(rxtxStr, sizeof(rxtxStr), "%lu / %lu", rxCtr, txCtr);
    HAL::tft.drawText(rxtxStr, X_STATUS, Y+LH*1);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("LAST :", X, Y+LH*2);
    HAL::tft.stroke(COLOR_CURSOR);
    if (strlen(lastCmd2)) {
      HAL::tft.drawText(lastCmd2, X2, Y+LH*3);
      HAL::tft.drawText(lastCmd1, X2, Y+LH*4);
      HAL::tft.drawText(lastCmd0, X2, Y+LH*5);
    } else if (strlen(lastCmd1)) {
      HAL::tft.drawText(lastCmd1, X2, Y+LH*3);
      HAL::tft.drawText(lastCmd0, X2, Y+LH*4);
    } else {
      HAL::tft.drawText(lastCmd0, X2, Y+LH*3);
    }
    HAL::tft.pop();
    /* PopUp */
    buttonEvent_t buttonEvent;
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) { break; }
    }
    /* Handle new command (after tft.update()) */
    if (isNewCmd) {
      processCmd(cmdBuf, &txCtr);
      isNewCmd = false;
      xQueueReset(buttonEventQueue); // ignore button presses during processCmd()
    }
    /* Read and process incoming UART bytes */
    uint8_t byte;
    while (bridgeRead(&byte, 1) == 1) {
      if (byte == '\n' || byte == '\r') {
        if (cmdLen > 0) {
          cmdBuf[cmdLen] = '\0';
          memcpy(lastCmd2, lastCmd1, sizeof(lastCmd2));
          memcpy(lastCmd1, lastCmd0, sizeof(lastCmd1));
          memcpy(lastCmd0, cmdBuf, cmdLen + 1);
          rxCtr++;
          cmdLen = 0;
          isNewCmd = true; // do not processCmd() here, to ensure it is drawn first
        }
      } else if (cmdLen < BRIDGE_CMD_BUF_SIZE - 1) {
        cmdBuf[cmdLen++] = (char)byte;
      }
    }
    HAL::delay(1);
  }
  /* Cleanup */
  bridgeWrite("===================================\r\n");
  esp_log_level_set("*", ESP_LOG_INFO);
  uart_driver_delete(BRIDGE_UART_PORT);
  HAL::i2cEnable(0);
  if (hasAnyFaultsInjected) {
    /* reset all injected faults to its initial value in this case */
    updateInjectedFaultValue(&global_injectedFaultValues.longCable, initialInjectedFaultValues.longCable, false);
    updateInjectedFaultValue(&global_injectedFaultValues.noise, initialInjectedFaultValues.noise, true);
    updateInjectedFaultValue(&global_injectedFaultValues.sdaHold, initialInjectedFaultValues.sdaHold, true);
    updateInjectedFaultValue(&global_injectedFaultValues.clockStretch, initialInjectedFaultValues.clockStretch, true);
    handleLongCable(initialInjectedFaultValues.longCable, false);
    handleNoise(initialInjectedFaultValues.noise, false);
    handleSdaHold(initialInjectedFaultValues.sdaHold, false);
    handleClockStretch(initialInjectedFaultValues.clockStretch, false);
  }
}

/* Static functions */
static void bridgeWrite(const char *str) {
  uart_write_bytes(BRIDGE_UART_PORT, str, strlen(str));
}

static int bridgeRead(uint8_t *data, uint32_t size) {
  return uart_read_bytes(BRIDGE_UART_PORT, data, size, 0);
}

static bool bridgeAvailable() {
  size_t size = 0;
  uart_get_buffered_data_len(BRIDGE_UART_PORT, &size);
  return (size > 0);
}

static void processCmd(const char *cmd, uint32_t *txCtr) {
  /* Case-insensitive: make uppercase copy */
  char uc[BRIDGE_CMD_BUF_SIZE] = {0};
  for (uint8_t i = 0; i < BRIDGE_CMD_BUF_SIZE - 1 && cmd[i]; i++) {
    uc[i] = (cmd[i] >= 'a' && cmd[i] <= 'z') ? cmd[i] - 32 : cmd[i];
  }

  /* --- BASIC I2C COMMANDS --- */
  if (strncmp(uc, "SCAN", 4) == 0 && (uc[4] == '\0' || uc[4] == ' ')) {
    /* Stream found addresses: OK:3C 48 68\r\n or OK:\r\n if empty */
    bridgeWrite("OK:");
    bool first = true;
    for (uint8_t addr = 0x01; addr <= 0x7F; addr++) {
      if (i2c_probe(addr) == ESP_OK) {
        char hex[4] = {0};
        snprintf(hex, sizeof(hex), first ? "%02X" : " %02X", addr);
        bridgeWrite(hex);
        first = false;
      }
    }
    bridgeWrite("\r\n");
  } else if (strncmp(uc, "PROBE ", 6) == 0) {
    uint8_t addr = (uint8_t)strtol(uc + 6, NULL, 16);
    bridgeWrite((i2c_probe(addr) == ESP_OK) ? "OK\r\n" : "ERR:NACK\r\n");
  } else if (strncmp(uc, "PROBE_READ ", 11) == 0) {
    uint32_t addr = 0, reg = 0;
    int parsed = sscanf(uc + 11, "%lx %lx", &addr, &reg);
    if (parsed == 1) {
      bridgeWrite((i2c_probeRead(addr, 0, 0) == ESP_OK) ? "OK\r\n" : "ERR:NACK\r\n");
    } else if (parsed == 2) {
      bridgeWrite((i2c_probeRead(addr, reg, 1) == ESP_OK) ? "OK\r\n" : "ERR:NACK\r\n");
    } else {
      bridgeWrite("ERR:SYNTAX\r\n");
    }
  } else if (strncmp(uc, "READ_REG ", 9) == 0) {
    /* READ_REG <addr_hex> <reg_hex> <len_dec> */
    uint32_t addr = 0, reg = 0, len = 0;
    int parsed = sscanf(uc + 9, "%lx %lx %lu", &addr, &reg, &len);
    if (parsed == 3 && len >= 1 && len <= BRIDGE_MAX_DATA_LEN) {
      uint8_t data[BRIDGE_MAX_DATA_LEN] = {0};
      if (i2c_read((uint8_t)addr, (uint8_t)reg, 1, data, len) == ESP_OK) {
        bridgeWrite("OK:");
        for (uint8_t i = 0; i < len; i++) {
          char hex[4] = {0};
          snprintf(hex, sizeof(hex), i ? " %02X" : "%02X", data[i]);
          bridgeWrite(hex);
        }
        bridgeWrite("\r\n");
      } else {
        bridgeWrite("ERR:NACK\r\n");
      }
    } else {
      if (len > BRIDGE_MAX_DATA_LEN) {
        bridgeWrite("ERR:MAXLEN=32\r\n"); // BRIDGE_MAX_DATA_LEN
      } else {
        bridgeWrite("ERR:SYNTAX\r\n");
      }
    }
  } else if (strncmp(uc, "WRITE_REG ", 10) == 0) {
    /* WRITE_REG <addr_hex> <reg_hex> <data_hex...> */
    char *ptr = uc + 10;
    uint8_t addr = (uint8_t)strtol(ptr, &ptr, 16);
    uint8_t reg  = (uint8_t)strtol(ptr, &ptr, 16);
    uint8_t data[BRIDGE_MAX_DATA_LEN] = {0};
    uint8_t dataLen = 0;
    while (*ptr && dataLen < BRIDGE_MAX_DATA_LEN) {
      char *next = NULL;
      long val = strtol(ptr, &next, 16);
      if (next == ptr) { break; }
      data[dataLen++] = (uint8_t)val;
      ptr = next;
    }
    if (dataLen > 0) {
      bridgeWrite((i2c_write(addr, reg, 1, data, dataLen) == ESP_OK) ? "OK\r\n" : "ERR:NACK\r\n");
    } else {
      bridgeWrite("ERR:SYNTAX\r\n");
    }
  } else if (strncmp(uc, "READ ", 5) == 0) {
    /* READ <addr_hex> <len_dec> — read without register address */
    uint32_t addr = 0, len = 0;
    int parsed = sscanf(uc + 5, "%lx %lu", &addr, &len);
    if (parsed == 2 && len >= 1 && len <= BRIDGE_MAX_DATA_LEN) {
      uint8_t data[BRIDGE_MAX_DATA_LEN] = {0};
      if (i2c_readOnly((uint8_t)addr, data, len) == ESP_OK) {
        bridgeWrite("OK:");
        for (uint8_t i = 0; i < len; i++) {
          char hex[4] = {0};
          snprintf(hex, sizeof(hex), i ? " %02X" : "%02X", data[i]);
          bridgeWrite(hex);
        }
        bridgeWrite("\r\n");
      } else {
        bridgeWrite("ERR:NACK\r\n");
      }
    } else {
      if (len > BRIDGE_MAX_DATA_LEN) {
        bridgeWrite("ERR:MAXLEN=32\r\n"); // BRIDGE_MAX_DATA_LEN
      } else {
        bridgeWrite("ERR:SYNTAX\r\n");
      }
    }
  } else if (strncmp(uc, "WRITE ", 6) == 0) {
    /* WRITE <addr_hex> <data_hex...> — write without register address */
    char *ptr = uc + 6;
    uint8_t addr = (uint8_t)strtol(ptr, &ptr, 16);
    uint8_t data[BRIDGE_MAX_DATA_LEN] = {0};
    uint8_t dataLen = 0;
    while (*ptr && dataLen < BRIDGE_MAX_DATA_LEN) {
      char *next = NULL;
      long val = strtol(ptr, &next, 16);
      if (next == ptr) { break; }
      data[dataLen++] = (uint8_t)val;
      ptr = next;
    }
    if (dataLen > 0) {
      bridgeWrite((i2c_writeOnly((uint8_t)addr, data, dataLen) == ESP_OK) ? "OK\r\n" : "ERR:NACK\r\n");
    } else {
      bridgeWrite("ERR:SYNTAX\r\n");
    }
  } else if (strncmp(uc, "SPEED", 5) == 0) {
    const char *p = strchr(uc, ' '); // find first space
    if (p != NULL) {
      // SPEED <khz>
      uint32_t khz = (uint32_t)strtol(p + 1, NULL, 10);
      if (khz >= 10 && khz <= 1000) { // 10kHz - 1MHz
        speedHz = khz * 1000;
        HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, speedHz);
        bridgeWrite("OK\r\n");
      } else {
        bridgeWrite("ERR:INVALID_SPEED\r\n");
      }
    } else {
      // SPEED (no argument)
      char resp[32] = {0};
      snprintf(resp, sizeof(resp), "OK:SPEED=%u kHz\r\n", (uint16_t)(speedHz / 1000));
      bridgeWrite(resp);
    }
  }
  /* --- DIAGNOSTICS --- */
  else if (strncmp(uc, "DIAGNOSE", 8) == 0 /*|| strncmp(uc, "DIAGNOSE_JSON", 13) == 0*/) {
    HAL::i2cEnable(0);
    HAL::delay(5);
    /* diagnose */
    i2c_diagnose_results_t r = i2c_diagnose();
    HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, speedHz);
    HAL::i2cEnable(1);
    HAL::delay(5);
    /* scan devices */
    uint8_t deviceCtr = 0;
    if (!r.hasShort && r.hasVSda && r.hasVScl) {
      for (uint8_t row = 0; row <= 0x70; row += 16) {
        for (uint8_t col = 0; col < 16; col++) {
          uint8_t addr = row + col;
          if (addr < 0x03 || addr > 0x77) { continue; } // reserved addresses
          esp_err_t ret = i2c_probe(addr);
          if (ret == ESP_OK) { deviceCtr++; }
        }
      }
    }
    scoreScan(&r, deviceCtr); // this is the only way to get score from 90% to 100%
    /* build response */
    char resp[512] = {0};
    char rec[128] = "None";
    if (strlen(r.recmdt) > 0) {
      snprintf(rec, sizeof(rec), "%s %s %s", r.recmdt, r.recmdt2, r.recmdt3);
    }
    if ((strncmp(uc, "DIAGNOSE_JSON", 13) == 0)) {
      snprintf(resp, sizeof(resp),
        "OK:{\"vdd\":%.2f,\"v_sda\":%.2f,\"v_scl\":%.2f,\"i_sda\":%.2f,\"i_scl\":%.2f,"
        "\"r_sda\":%.2f,\"r_scl\":%.2f,\"r_status\":\"%s\",\"tr_sda\":%.0f,\"tr_scl\":%.0f,"
        "\"f_sda\":%u,\"f_scl\":%u,\"max_speed\":%u,\"shorts\":%s,\"devices\":%u,\"score\":%d,"
        "\"status\":\"%s\",\"issues\":\"%s\",\"recmdt\":\"%s\"}\r\n",
        r.vddUsr, r.vSda, r.vScl,
        r.iSda * 1000.0f, r.iScl * 1000.0f,
        r.rPuSda / 1000.0f, r.rPuScl / 1000.0f,
        r.rPuStatus, r.tRiseSda, r.tRiseScl,
        r.maxSpeedSda, r.maxSpeedScl, r.maxSpeed,
        r.hasShort ? "true" : "false",
        r.deviceCtr, r.score, r.status,
        strlen(r.issues) > 0 ? r.issues : "None", rec
      );
    } else {
      snprintf(resp, sizeof(resp),
        "OK:VDD=%.2f V_SDA=%.2f V_SCL=%.2f I_SDA=%.2f I_SCL=%.2f R_SDA=%.2f R_SCL=%.2f "
        "R_STAT=%s TR_SDA=%.0f TR_SCL=%.0f F_SDA=%u F_SCL=%u MAX_SPD=%u SHORTS=%s "
        "DEVS=%u SCORE=%d STATUS=\"%s\" ISSUES=\"%s\" RECMDT=\"%s\"\r\n",
        r.vddUsr, r.vSda, r.vScl,
        r.iSda * 1000.0f, r.iScl * 1000.0f,
        r.rPuSda / 1000.0f, r.rPuScl / 1000.0f,
        r.rPuStatus, r.tRiseSda, r.tRiseScl,
        r.maxSpeedSda, r.maxSpeedScl, r.maxSpeed,
        r.hasShort ? "DETECTED" : "NONE",
        r.deviceCtr, r.score, r.status,
        strlen(r.issues) > 0 ? r.issues : "None", rec
      );
    }
    bridgeWrite(resp);
  }
  /* --- MONITOR --- */
  else if (strncmp(uc, "MONITOR", 7) == 0) {
    handleUsbLiveMonitor(bridgeWrite, bridgeAvailable); // blocking
  }
  /* --- BUS RECOVERY --- */
  else if (strncmp(uc, "BUS_RECOVERY", 12) == 0) {
    int8_t pulses = recoverI2CBus();
    bool sda = HAL::readGPIO(GPIO_I2C_SDA);
    bool scl = HAL::readGPIO(GPIO_I2C_SCL);
    if (pulses >= 0 && scl && sda) {
      bridgeWrite("OK\r\n");
    } else {
      bridgeWrite("ERR:BUS_STUCK\r\n");
    }
    HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, speedHz);
  }
  /* --- STRESS TEST --- */
  else if (strncmp(uc, "STRESS", 6) == 0 /* || strncmp(uc, "STRESS_TEST ", 12) == 0*/) {
    const char *p = strchr(uc, ' '); // jump to the first space
    if (p != NULL) {
      p++; // jump over space
      uint32_t addr = 0, reg = 0, count = 0;
      int parsed = sscanf(p, "%lx %lx %lu", &addr, &reg, &count);
      if (parsed == 2) { // Syntax: STRESS <addr_hex> <count_dec>
        sscanf(p, "%lx %lu", &addr, &count);
      }
      if (parsed >= 2 && count > 0 && count <= 100000000) {
        uint32_t ms = HAL::millis();
        uint32_t ackCnt = 0;
        uint32_t nackCnt = 0;
        for (uint32_t i = 0; i < count; i++) {
          esp_err_t ret;
          if (parsed == 3) {
            ret = i2c_probeRead((uint8_t)addr, reg, 1);
          } else {
            ret = i2c_probeRead((uint8_t)addr, 0, 0);
          }
          if (ret == ESP_OK) {
            ackCnt++;
          } else {
            nackCnt++;
          }
          /* feed WDT from time to time */
          if (HAL::millis() - ms >= 1000) {
            HAL::delay(1);
            ms = HAL::millis();
          }
        }
        char resp[96] = {0};
        snprintf(resp, sizeof(resp), "OK:TOTAL=%lu ACK=%lu NACK=%lu\r\n", count, ackCnt, nackCnt);
        bridgeWrite(resp);
      } else {
        bridgeWrite((count > 100000000) ? "ERR:MAX_COUNT=100000000\r\n" : "ERR:SYNTAX\r\n");
      }
    } else {
      bridgeWrite("ERR:SYNTAX\r\n");
    }
  }
  /* --- FAULT INJECTIONS --- */
  // LONG CABLE
  else if (strncmp(uc, "LONG_CABLE ", 11) == 0) {
    const char *p = uc + 11;
    int val = atoi(p);
    if (val >= 0 && val <= 5) {
      uint16_t cap_pf = 0;
      switch(val) {
        case 1: cap_pf = 47; break;
        case 2: cap_pf = 100; break;
        case 3: cap_pf = 147; break;
        case 4: cap_pf = 470; break;
        case 5: cap_pf = 1000; break;
      }
      updateInjectedFaultValue(&global_injectedFaultValues.longCable, cap_pf, false);
      handleLongCable(cap_pf, false);
      bridgeWrite("OK\r\n");
    } else {
      bridgeWrite("ERR:MAX_LEVEL=5\r\n");
    }
    hasAnyFaultsInjected = true;
  }
  // NOISE (SDA Spikes)
  else if (strncmp(uc, "NOISE ", 6) == 0) {
    const char *p = uc + 6;
    int val = atoi(p);
    if (val >= 0 && val <= 5) {
      uint16_t noise_hz = 0;
      switch(val) {
        case 1: noise_hz = 1; break;
        case 2: noise_hz = 5; break;
        case 3: noise_hz = 10; break;
        case 4: noise_hz = 50; break;
        case 5: noise_hz = 100; break;
      }
      updateInjectedFaultValue(&global_injectedFaultValues.noise, noise_hz, true);
      handleNoise(noise_hz, false);
      bridgeWrite("OK\r\n");
    } else {
      bridgeWrite("ERR:MAX_LEVEL=5\r\n");
    }
    hasAnyFaultsInjected = true;
  }
  // SDA HOLD
  else if (strncmp(uc, "SDA_HOLD ", 9) == 0) {
    const char *p = uc + 9;
    int val = atoi(p);
    if (val >= 0 && val <= 5) {
      uint16_t sda_hold_us = 0;
      switch(val) {
        case 1: sda_hold_us = 5; break;
        case 2: sda_hold_us = 10; break;
        case 3: sda_hold_us = 50; break;
        case 4: sda_hold_us = 100; break;
        case 5: sda_hold_us = 1000; break;
      }
      updateInjectedFaultValue(&global_injectedFaultValues.sdaHold, sda_hold_us, true);
      handleSdaHold(sda_hold_us, false);
      bridgeWrite("OK\r\n");
    } else {
      bridgeWrite("ERR:MAX_LEVEL=5\r\n");
    }
    hasAnyFaultsInjected = true;
  }
  // CLOCK STRETCH
  else if (strncmp(uc, "CLOCK_STRETCH ", 14) == 0) {
    const char *p = uc + 14;
    int val = atoi(p);
    if (val >= 0 && val <= 5) {
      uint16_t clock_stretch_us = 0;
      switch(val) {
        case 1: clock_stretch_us = 5; break;
        case 2: clock_stretch_us = 10; break;
        case 3: clock_stretch_us = 50; break;
        case 4: clock_stretch_us = 100; break;
        case 5: clock_stretch_us = 1000; break;
      }
      updateInjectedFaultValue(&global_injectedFaultValues.clockStretch, clock_stretch_us, true);
      handleClockStretch(clock_stretch_us, false);
      bridgeWrite("OK\r\n");
    } else {
      bridgeWrite("ERR:MAX_LEVEL=5\r\n");
    }
    hasAnyFaultsInjected = true;
  }
  /* --- UNKNOWN COMMAND --- */
  else {
    bridgeWrite("ERR:UNKNOWN\r\n");
  }
  (*txCtr)++;
}
