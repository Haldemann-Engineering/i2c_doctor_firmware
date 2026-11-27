/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "driver/i2c_slave.h"
#include "i2c.h"
#include "menu_actions.h"

/* Defines */
#define SIM_PORT            ((i2c_port_num_t)(0))
#define SIM_TX_BUF_LEN      256
#define SIM_RX_BUF_LEN      256
#define SIM_RX_POLL_LEN     64
#define SIM_LAST_RX_BYTES   8
#define SIM_RX_QUEUE_DEPTH  16

/* Types */
typedef struct {
    uint8_t data[SIM_RX_POLL_LEN];
    uint8_t length;
} sim_rx_event_t;

/* Function prototypes */
static void runSimulator(QueueHandle_t buttonEventQueue, uint8_t addr7bit, uint8_t dataByte);
static void drawConfigScreen(nibbles_t addrNibbles, nibbles_t dataNibbles, int8_t selection, bool hasSelected, bool toggle);
static void printSimStats(uint8_t addr7bit, uint8_t dataByte, uint32_t writeCount, uint8_t *lastRxBytes);

/* Global variables */
static const char *TAG = "SENSOR_SIM";
static nibbles_t dataNibbles = {10, 10}; // default data: 0xAA

/* Callbacks */
static bool IRAM_ATTR on_slave_receive_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg) {
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  sim_rx_event_t event;
  event.length = (evt_data->length > SIM_RX_POLL_LEN) ? SIM_RX_POLL_LEN : (uint8_t)evt_data->length;
  memcpy(event.data, evt_data->buffer, event.length);
  xQueueSendFromISR((QueueHandle_t)arg, &event, &xHigherPriorityTaskWoken);
  return xHigherPriorityTaskWoken == pdTRUE;
}

/* Global functions */
void handleSensorSimulator(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleSensorSimulator()");
  bool hasSelected = false;
  bool toggle = true;
  int8_t selection = 0;
  nibbles_t addrNibbles = global_addrNibbles;
  /* sel 0: addrH, sel 1: addrL, sel 2: dataNibH, sel 3: dataNibL, sel 4: START, sel 5: BACK */
  const int8_t NUMBER_OF_SELECTIONS = 6;
  xQueueReset(buttonEventQueue);
  while (1) {
    drawConfigScreen(addrNibbles, dataNibbles, selection, hasSelected, toggle);
    toggle = !toggle;
    HAL::tft.pop();
    HAL::tft.update();
    buttonEvent_t buttonEvent;
    if (xQueueReceive(buttonEventQueue, &buttonEvent, pdMS_TO_TICKS(POPUP_DELAY))) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if ((buttonEvent.type == BUTTON_EVENT_RELEASED || buttonEvent.type == BUTTON_EVENT_REPEAT) && (buttonEvent.id == BUTTON_UP || buttonEvent.id == BUTTON_DOWN)) {
        if (hasSelected) {
          /* edit mode: UP/DOWN changes the selected nibble */
          if (selection == 0) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.hPos++; if (addrNibbles.hPos >= 8)  { addrNibbles.hPos = 0; } }
            else                             { addrNibbles.hPos--; if (addrNibbles.hPos < 0)   { addrNibbles.hPos = 7; } }
            global_addrNibbles.hPos = addrNibbles.hPos;
          } else if (selection == 1) {
            if (buttonEvent.id == BUTTON_UP) { addrNibbles.lPos++; if (addrNibbles.lPos >= 16) { addrNibbles.lPos = 0; } }
            else                             { addrNibbles.lPos--; if (addrNibbles.lPos < 0)   { addrNibbles.lPos = 15; } }
            global_addrNibbles.lPos = addrNibbles.lPos;
          } else if (selection == 2) {
            if (buttonEvent.id == BUTTON_UP) { dataNibbles.hPos++; if (dataNibbles.hPos >= 16) { dataNibbles.hPos = 0; } }
            else                             { dataNibbles.hPos--; if (dataNibbles.hPos < 0)   { dataNibbles.hPos = 15; } }
          } else if (selection == 3) {
            if (buttonEvent.id == BUTTON_UP) { dataNibbles.lPos++; if (dataNibbles.lPos >= 16) { dataNibbles.lPos = 0; } }
            else                             { dataNibbles.lPos--; if (dataNibbles.lPos < 0)   { dataNibbles.lPos = 15; } }
          }
        } else {
          /* navigate mode */
          if (buttonEvent.id == BUTTON_DOWN) { selection++; if (selection >= NUMBER_OF_SELECTIONS) { selection = 0; } }
          else                               { selection--; if (selection < 0) { selection = NUMBER_OF_SELECTIONS - 1; } }
        }
      }
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        if (selection == 5) {
          break; // BACK
        } else if (selection == 4) {
          uint8_t addr7bit = nibblesToByte(addrNibbles);
          uint8_t dataByte = nibblesToByte(dataNibbles);
          runSimulator(buttonEventQueue, addr7bit, dataByte);
          xQueueReset(buttonEventQueue);
        } else {
          /* addr/data nibbles: toggle edit mode */
          hasSelected = !hasSelected;
          if (!hasSelected) { selection++; } // auto jump to next selection
        }
      }
      if ((buttonEvent.type == BUTTON_EVENT_LONG_PRESS || buttonEvent.type == BUTTON_EVENT_REPEAT) && buttonEvent.id == BUTTON_MIDDLE) {
        break; // long press = BACK
      }
    }
  }
}

/* Static functions */

static void runSimulator(QueueHandle_t buttonEventQueue, uint8_t addr7bit, uint8_t dataByte) {
  ESP_LOGI(TAG, "runSimulator() addr=0x%02X data=0x%02X", addr7bit, dataByte);
  /* Deinit master and install slave */
  i2c_deinit();
  HAL::i2cEnable(1);
  i2c_slave_config_t slave_cfg = {};
  slave_cfg.i2c_port                    = SIM_PORT;
  slave_cfg.sda_io_num                  = (gpio_num_t)(GPIO_I2C_SDA);
  slave_cfg.scl_io_num                  = (gpio_num_t)(GPIO_I2C_SCL);
  slave_cfg.clk_source                  = I2C_CLK_SRC_DEFAULT;
  slave_cfg.send_buf_depth              = SIM_TX_BUF_LEN;
  slave_cfg.receive_buf_depth           = SIM_RX_BUF_LEN;
  slave_cfg.slave_addr                  = addr7bit;
  slave_cfg.addr_bit_len                = I2C_ADDR_BIT_LEN_7;
  slave_cfg.intr_priority               = 0;
  slave_cfg.flags.enable_internal_pullup = false;
  i2c_slave_dev_handle_t slave_dev;
  esp_err_t ret = i2c_new_slave_device(&slave_cfg, &slave_dev);
  if (ret != ESP_OK) { ESP_LOGE(TAG, "i2c_new_slave_device failed: %d", ret); }
  /* Register receive callback with a dedicated queue as context */
  QueueHandle_t rxQueue = xQueueCreate(SIM_RX_QUEUE_DEPTH, sizeof(sim_rx_event_t));
  i2c_slave_event_callbacks_t cbs = {};
  cbs.on_receive = on_slave_receive_cb;
  i2c_slave_register_event_callbacks(slave_dev, &cbs, rxQueue);
  /* Pre-fill TX buffer */
  uint8_t txFill[SIM_TX_BUF_LEN];
  memset(txFill, dataByte, SIM_TX_BUF_LEN);
  uint32_t written = 0;
  i2c_slave_write(slave_dev, txFill, SIM_TX_BUF_LEN, &written, 10);
  uint32_t writeCount = 0;
  uint8_t lastRxBytes[SIM_LAST_RX_BYTES] = {0};
  // bool hasRxData = false;
  uint32_t lastPrintTime = 0;
  xQueueReset(buttonEventQueue);
  while (1) {
    /* Refill TX buffer so master always gets data on read */
    uint8_t refillBuf[16];
    memset(refillBuf, dataByte, sizeof(refillBuf));
    uint32_t refilled = 0;
    i2c_slave_write(slave_dev, refillBuf, sizeof(refillBuf), &refilled, 0);
    /* Drain RX queue for master writes */
    sim_rx_event_t rxEvent;
    while (xQueueReceive(rxQueue, &rxEvent, 0) == pdTRUE) {
      writeCount++;
      for (uint8_t i = 0; i < rxEvent.length && i < SIM_LAST_RX_BYTES; i++) {
        memmove(lastRxBytes, lastRxBytes + 1, SIM_LAST_RX_BYTES - 1);
        lastRxBytes[SIM_LAST_RX_BYTES - 1] = rxEvent.data[i];
      }
      // hasRxData = true;
    }
    /* Draw running screen */
    drawActionScreenTitle("SENSOR  SIMULATOR", 0);
    uint8_t X_START = 15;
    uint8_t Y_START = 36;
    uint8_t LINE_H = 28;
    uint8_t X_STATUS = 120;
    HAL::tft.textFont(FONT_TEXT);
    /* Addr row */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("ADDR :", X_START, Y_START+LINE_H*0);
    char addrStr[7] = {0};
    snprintf(addrStr, 7, "0x%02X", addr7bit);
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawText(addrStr, X_STATUS, Y_START+LINE_H*0);
    /* TX data row */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("TX :", X_START, Y_START+LINE_H*1);
    char txStr[5] = {0};
    snprintf(txStr, 5, "0x%02X", dataByte);
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawText(txStr, X_STATUS, Y_START+LINE_H*1);
    /* Divider */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawLine(X_START, Y_START+LINE_H*2+10, TFT::WIDTH-X_START, Y_START+LINE_H*2+10);
    /* Writes row */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("WRITES :", X_START, Y_START+LINE_H*3);
    char writeStr[12] = {0};
    snprintf(writeStr, 12, "%lu", (unsigned long)writeCount);
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawText(writeStr, X_STATUS, Y_START+LINE_H*3);
    /* Last RX header */
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("LAST  RX :", X_START, Y_START+LINE_H*4);
    /* Last RX bytes spread out like live_monitor */
    HAL::tft.stroke(COLOR_CURSOR);
    uint8_t X_LAST = (TFT::WIDTH - HAL::tft.textWidth("FF 00 AA BB CC DD EE FF")) / 2;
    uint8_t W_LAST = HAL::tft.textWidth("FF 00 AA BB CC DD EE FF") / SIM_LAST_RX_BYTES;
    for (uint8_t i = 0; i < SIM_LAST_RX_BYTES; i++) {
      char byteStr[3] = {0};
      snprintf(byteStr, 3, "%02X", lastRxBytes[i]);
      HAL::tft.drawText(byteStr, X_LAST + W_LAST*i, Y_START+LINE_H*5);
    }
    // /* Addr line like live_monitor, only when data has been received */
    // if (hasRxData) {
    //   char addrLineStr[30] = {0};
    //   snprintf(addrLineStr, 30, "(Addr :  0x%02X / W)", addr7bit);
    //   HAL::tft.drawText(addrLineStr, TFT::WIDTH/3+16, Y_START+LINE_H*6-4);
    // }
    /* UART print once per second */
    if (HAL::millis() - lastPrintTime >= 1000) {
      printSimStats(addr7bit, dataByte, writeCount, lastRxBytes);
      lastPrintTime = HAL::millis();
    }
    HAL::tft.pop();
    /* PopUp */
    buttonEvent_t buttonEvent;
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        break;
      }
    }
    HAL::delay(1);
  }
  /* Restore master — wait one I2C frame so the external master can finish any in-flight transaction */
  HAL::delay(10);
  i2c_del_slave_device(slave_dev);
  vQueueDelete(rxQueue);
  HAL::i2cEnable(0);
  HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
  ESP_LOGI(TAG, "runSimulator() done, master restored");
}

static void drawConfigScreen(nibbles_t addrNibbles, nibbles_t dataNibbles, int8_t selection, bool hasSelected, bool toggle) {
  drawActionScreenTitle("SENSOR  SIMULATOR", 0);
  uint8_t X_START = 15;
  uint8_t Y_START = 36;
  uint8_t LINE_H = 28;
  /* Addr row (sel 0 = nibble H, sel 1 = nibble L) */
  char addrNibbleHText[2] = {nibbleToHexChar(addrNibbles.hPos), 0};
  char addrNibbleLText[2] = {nibbleToHexChar(addrNibbles.lPos), 0};
  uint8_t lineNr = 1;
  HAL::tft.textFont(FONT_MENU);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Addr :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.textFont(FONT_TEXT_BIG);
  uint8_t y_addr = Y_START+LINE_H*lineNr-8;
  uint8_t addrHx = X_START+HAL::tft.textWidth("Addr :  0x");
  uint8_t addrLx = X_START+HAL::tft.textWidth("Addr :  0xC");
  uint8_t addrHw = HAL::tft.textWidth(addrNibbleHText);
  uint8_t addrLw = HAL::tft.textWidth(addrNibbleLText);
  HAL::tft.stroke(COLOR_INPUT);
  HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Addr :  "), y_addr);
  HAL::tft.drawText(addrNibbleHText, addrHx, y_addr);
  HAL::tft.drawText(addrNibbleLText, addrLx, y_addr);
  if (hasSelected && selection == 0) {
    HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
    HAL::tft.drawText(addrNibbleHText, addrHx, y_addr);
  } else if (!hasSelected && selection == 0 && toggle) {
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawLine(addrHx-1, y_addr+24+2, addrHx+addrHw+1, y_addr+24+2);
    HAL::tft.drawLine(addrHx-1, y_addr+24+2+1, addrHx+addrHw+1, y_addr+24+2+1);
  }
  if (hasSelected && selection == 1) {
    HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
    HAL::tft.drawText(addrNibbleLText, addrLx, y_addr);
  } else if (!hasSelected && selection == 1 && toggle) {
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawLine(addrLx-1, y_addr+24+2, addrLx+addrLw+1, y_addr+24+2);
    HAL::tft.drawLine(addrLx-1, y_addr+24+2+1, addrLx+addrLw+1, y_addr+24+2+1);
  }
  /* Data row (sel 2 = nibble H, sel 3 = nibble L) */
  char dataNibbleHText[2] = {nibbleToHexChar(dataNibbles.hPos), 0};
  char dataNibbleLText[2] = {nibbleToHexChar(dataNibbles.lPos), 0};
  lineNr = 2;
  HAL::tft.textFont(FONT_MENU);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("Data :", X_START, Y_START+LINE_H*lineNr);
  HAL::tft.textFont(FONT_TEXT_BIG);
  uint8_t y_data = Y_START+LINE_H*lineNr-8;
  uint8_t dataHx = X_START+HAL::tft.textWidth("Data :  0x");
  uint8_t dataLx = X_START+HAL::tft.textWidth("Data :  0xC");
  uint8_t dataHw = HAL::tft.textWidth(dataNibbleHText);
  uint8_t dataLw = HAL::tft.textWidth(dataNibbleLText);
  HAL::tft.stroke(COLOR_INPUT);
  HAL::tft.drawText("0x", X_START+HAL::tft.textWidth("Data :  "), y_data);
  HAL::tft.drawText(dataNibbleHText, dataHx, y_data);
  HAL::tft.drawText(dataNibbleLText, dataLx, y_data);
  if (hasSelected && selection == 2) {
    HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
    HAL::tft.drawText(dataNibbleHText, dataHx, y_data);
  } else if (!hasSelected && selection == 2 && toggle) {
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawLine(dataHx-1, y_data+24+2, dataHx+dataHw+1, y_data+24+2);
    HAL::tft.drawLine(dataHx-1, y_data+24+2+1, dataHx+dataHw+1, y_data+24+2+1);
  }
  if (hasSelected && selection == 3) {
    HAL::tft.stroke(toggle ? COLOR_CURSOR : 0);
    HAL::tft.drawText(dataNibbleLText, dataLx, y_data);
  } else if (!hasSelected && selection == 3 && toggle) {
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawLine(dataLx-1, y_data+24+2, dataLx+dataLw+1, y_data+24+2);
    HAL::tft.drawLine(dataLx-1, y_data+24+2+1, dataLx+dataLw+1, y_data+24+2+1);
  }
  /* START button (sel 4) */
  lineNr = 4;
  HAL::tft.textFont(FONT_MENU);
  uint8_t startTextW = HAL::tft.textWidth("START");
  uint8_t startBtnW  = startTextW + 16;
  uint8_t startBtnH  = 24;
  uint8_t startBtnX  = TFT::WIDTH/2 - startBtnW/2;
  uint8_t startBtnY  = Y_START+LINE_H*lineNr-LINE_H/2-2;
  uint8_t startTextX = TFT::WIDTH/2 - startTextW/2;
  uint8_t startTextY = Y_START+LINE_H*lineNr-LINE_H/2;
  uint16_t startBorderColor = (selection == 4) ? (toggle ? COLOR_CURSOR : 0) : COLOR_TEXT;
  HAL::tft.fill(0, 0, 0);
  HAL::tft.stroke(startBorderColor);
  HAL::tft.drawRectangle(startBtnX, startBtnY, startBtnW, startBtnH);
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.drawText("START", startTextX, startTextY);
  /* BACK (sel 5) */
  uint8_t POP_UP_X = 16;
  uint8_t POP_UP_Y = TFT::HEIGHT-32;
  HAL::tft.fill(0, 0, 0);
  HAL::tft.noStroke();
  HAL::tft.stroke(COLOR_TEXT);
  HAL::tft.textFont(FONT_MENU);
  HAL::tft.drawText("BACK", POP_UP_X, POP_UP_Y);
  uint8_t backW = HAL::tft.textWidth("BACK");
  if (toggle && selection == 5) {
    HAL::tft.stroke(COLOR_CURSOR);
    HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2, POP_UP_X+backW+1, POP_UP_Y+16+2);
    HAL::tft.drawLine(POP_UP_X-1, POP_UP_Y+16+2+1, POP_UP_X+backW+1, POP_UP_Y+16+2+1);
  }
}

static void printSimStats(uint8_t addr7bit, uint8_t dataByte, uint32_t writeCount, uint8_t *lastRxBytes) {
  printf("=== I2C DOCTOR - SENSOR SIM. ===\n");
  printf("Addr:     0x%02X\n", addr7bit);
  printf("TX data:  0x%02X\n", dataByte);
  printf("Writes:   %lu\n", (unsigned long)writeCount);
  printf("Last RX:  ");
  for (uint8_t i = 0; i < SIM_LAST_RX_BYTES; i++) { printf("%02X ", lastRxBytes[i]); }
  printf("\n");
  printf("================================\n");
}
