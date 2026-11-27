/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include <cmath> // round()
#include "driver/rmt_rx.h"
#include "menu_actions.h"

/* Defines */
#define MAX_I2C_BYTES 256
#define MAX_LAST_BYTES 8
#define CLOCKS_TO_MEDIAN 7
#define RMT_RESOLUTION_HZ 10000000 // 10 MHz = 1 Tick = 100ns

/* Types */
typedef struct {
    uint8_t byte = 0;
    bool ack = false;
    bool isAddr = false;
} i2c_byte_t;

/* Function prototypes */
static void sclRiseISR(void* arg);
static void sdaChangeISR(void* arg);
static void resetGlobalMonitorVariables();
static void printLiveMonitorStats(float busSpeed_kHz, uint32_t packetCtr, uint32_t pps, uint32_t byteCtr, uint32_t bps, float load);
static void init_high_speed_rmt(uint8_t pinNr);
static bool rmt_rx_done_callback(rmt_channel_handle_t rx_chan, const rmt_rx_done_event_data_t *edata, void *user_ctx);

/* Global variables */
static const char *TAG = "LIVE_MONITOR";

// Volatile variables
static volatile uint8_t bitCtr = 0;
static volatile uint8_t currentByte = 0;
static volatile uint32_t packetCtr = 0;
//static volatile uint32_t frameCtr = 0;
static volatile uint32_t byteCtr = 0;
static volatile uint8_t lastAddrByte = 0;
static volatile bool lastAddrAck = false;
static volatile bool isAddrByteNext = false;
static volatile uint32_t packetStartTime = 0; // in µs
static volatile uint32_t busyTime = 0; // in µs
static volatile i2c_byte_t byteBuffer[MAX_I2C_BYTES];
static volatile uint16_t byteWriteIdx = 0;

// RMT variables
static rmt_symbol_word_t rmt_data[64];
static rmt_channel_handle_t rx_channel = NULL;
static rmt_receive_config_t receive_config;
static SemaphoreHandle_t rmt_rx_sem = NULL;

/* Global functions */
void handleLiveMonitor(QueueHandle_t buttonEventQueue) {
  ESP_LOGI(TAG, "handleLiveMonitor()");

  /* inite live monitor */
  HAL::initGPIO(GPIO_I2C_SDA, HAL::INPUT);
  HAL::initGPIO(GPIO_I2C_SCL, HAL::INPUT);
  HAL::i2cEnable(1);
  HAL::enableGPIOInterrupt(GPIO_I2C_SCL, sclRiseISR, HAL::INTR_TYPE_EDGE_POS);
  HAL::enableGPIOInterrupt(GPIO_I2C_SDA, sdaChangeISR, HAL::INTR_TYPE_EDGE_ANY);

  /* init RMT for the speed detection */
  init_high_speed_rmt(GPIO_I2C_SCL);
  xSemaphoreTake(rmt_rx_sem, 0);
  rmt_receive(rx_channel, rmt_data, sizeof(rmt_data), &receive_config);

  /* reset all global monitor variables */
  resetGlobalMonitorVariables();

  /* live monitor loop variables */
  float busSpeed_kHz = 0;
  float load = 0;
  uint32_t pps = 0;
  uint32_t bps = 0;
  uint32_t lastTime = 0;
  uint32_t lastPacketCtr = 0;
  uint32_t lastByteCtr = 0;

  /* live monitor loop */
  xQueueReset(buttonEventQueue); // ignore previously pressed buttons
  while(1) {

    /* --- SPEED DETECTION: HIGH-SPEED RMT --- */
    if (xSemaphoreTake(rmt_rx_sem, pdMS_TO_TICKS(0)) == pdTRUE) {
      uint32_t min_period_ticks = 0xFFFFFFFF;
      for (int i = 0; i < 16; i++) {
        uint16_t d0 = rmt_data[i].duration0 & 0x7FFF;
        uint16_t d1 = rmt_data[i].duration1 & 0x7FFF;
        // filter for glitches (< 3 ticks = 300ns)
        if (d0 >= 3 && d1 >= 3) {
          uint32_t period = d0 + d1;
          if (period < min_period_ticks) {
            min_period_ticks = period;
          }
        }
      }
      memset(rmt_data, 0, sizeof(rmt_data)); // reset buffer to prevent reading the same data multiple times
      ESP_LOGD(TAG, "min_period_ticks: %lu", min_period_ticks);
      if (min_period_ticks != 0xFFFFFFFF && min_period_ticks > 0) {
        busSpeed_kHz = (float)RMT_RESOLUTION_HZ / (float)min_period_ticks / 1000.0f;
        ESP_LOGD(TAG, "busSpeed_kHz = %.2f kHz\n", busSpeed_kHz);
      }
      // re-start RMT for the next "One-Shot"
      xSemaphoreTake(rmt_rx_sem, 0);
      rmt_receive(rx_channel, rmt_data, sizeof(rmt_data), &receive_config);
    }

    if (HAL::millis() - lastTime >= 1000) {
      pps = packetCtr - lastPacketCtr;
      lastPacketCtr = packetCtr;
      bps = byteCtr - lastByteCtr;
      lastByteCtr = byteCtr;
      load = (busyTime / 1000000.0f) * 100.0f; // in %
      busyTime = 0;
      printLiveMonitorStats(busSpeed_kHz, packetCtr, pps, byteCtr, bps, load);
      lastTime = HAL::millis();
    }

    drawActionScreenTitle("LIVE  MONITOR");

    uint8_t X_START = 15;
    uint8_t Y_START = 36;
    uint8_t LINE_H = 28;
    uint8_t X_START_STATUS = 140;
    uint8_t lineNr = 0;
    HAL::tft.textFont(FONT_TEXT);
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("SPEED :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(COLOR_CURSOR);
    char speedStr[20] = {0};
    if (busSpeed_kHz >= 1000) {
      snprintf(speedStr, 20, "%.1f MHz", busSpeed_kHz/1000.0);
    } else {
      snprintf(speedStr, 20, "%d kHz", (int)(round(busSpeed_kHz)));
    }
    HAL::tft.drawText(speedStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 1;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("PACKETS :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(COLOR_CURSOR);
    char packetsStr[20] = {0};
    snprintf(packetsStr, 20, "%lu", packetCtr);
    HAL::tft.drawText(packetsStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 2;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("BYTES :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(COLOR_CURSOR);
    char bytesStr[20] = {0};
    snprintf(bytesStr, 20, "%lu", byteCtr);
    HAL::tft.drawText(bytesStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 3;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("BYTES / s :", X_START, Y_START+LINE_H*lineNr);
    HAL::tft.stroke(COLOR_CURSOR);
    char bpsStr[20] = {0};
    snprintf(bpsStr, 20, "%lu  (%.1f%%)", bps, load);
    HAL::tft.drawText(bpsStr, X_START_STATUS, Y_START+LINE_H*lineNr);
    //HAL::tft.update();

    lineNr = 4;
    HAL::tft.stroke(COLOR_TEXT);
    HAL::tft.drawText("LAST  BYTES :", X_START, Y_START+LINE_H*lineNr);
    lineNr = 5;
    HAL::tft.stroke(COLOR_CURSOR);
    uint8_t X_START_LAST_BYTES = (TFT::WIDTH-HAL::tft.textWidth("FF 00 AA BB CC DD EE FF"))/2;
    uint8_t LAST_BYTES_WIDTH = HAL::tft.textWidth("FF 00 AA BB CC DD EE FF") / MAX_LAST_BYTES;
    uint16_t currentWriteIdx = byteWriteIdx; // atomic snapshot
    for (uint8_t i = 0; i < MAX_LAST_BYTES; i++) {
      uint8_t lastByte = byteBuffer[(currentWriteIdx - MAX_LAST_BYTES + i) & (MAX_I2C_BYTES - 1)].byte;
      char lastByteStr[3] = {0};
      snprintf(lastByteStr, 3, "%02X", lastByte); // oldest byte left, newest right
      HAL::tft.drawText(lastByteStr, X_START_LAST_BYTES+LAST_BYTES_WIDTH*i, Y_START+LINE_H*lineNr);
    }
    //HAL::tft.update();

    lineNr = 6;
    HAL::tft.stroke(COLOR_CURSOR);
    char lastAddrByteStr[30] = {0}; // "(Addr :  0xDF / W)" o. "(Addr :  0xDF / R)"
    snprintf(lastAddrByteStr, 30, "(Addr :  0x%02X / %c)", (lastAddrByte>>1), (lastAddrByte&0x1 ? 'R' : 'W'));
    HAL::tft.drawText(lastAddrByteStr, TFT::WIDTH/3+16, Y_START+LINE_H*lineNr-4);

    HAL::tft.pop();

    /* PopUp */
    buttonEvent_t buttonEvent;
    drawSelectionPopUp(false, "BACK", "");
    HAL::tft.update();
    if (xQueueReceive(buttonEventQueue, &buttonEvent, 0)) {
      ESP_LOGI(TAG, "Button %d | Event %d (dt = %ld)", buttonEvent.id, buttonEvent.type, buttonEvent.dt);
      if (buttonEvent.type == BUTTON_EVENT_RELEASED && buttonEvent.id == BUTTON_MIDDLE) {
        HAL::disableGPIOInterrupt(GPIO_I2C_SDA);
        HAL::disableGPIOInterrupt(GPIO_I2C_SCL);
        HAL::i2cEnable(0);
        /* stop and free RMT resources */
        if (rx_channel != NULL) {
          rmt_disable(rx_channel);
          rmt_del_channel(rx_channel);
          rx_channel = NULL;
        }
        return; // EXIT
      }
    }
  }
}

void handleUsbLiveMonitor(void (*writeFn)(const char *), bool (*availableFn)(void)) {
  assert(writeFn != NULL && availableFn != NULL);
  writeFn("OK:MONITORING\r\n");
  /* Initialize live monitor interrupts */
  //HAL::initGPIO(GPIO_I2C_SDA, HAL::INPUT);
  //HAL::initGPIO(GPIO_I2C_SCL, HAL::INPUT);
  //HAL::i2cEnable(1);
  HAL::enableGPIOInterrupt(GPIO_I2C_SCL, sclRiseISR, HAL::INTR_TYPE_EDGE_POS);
  HAL::enableGPIOInterrupt(GPIO_I2C_SDA, sdaChangeISR, HAL::INTR_TYPE_EDGE_ANY);
  /* Reset all global monitor variables */
  resetGlobalMonitorVariables();
  /* Live monitor loop variables */
  uint8_t byteReadIdx = 0;
  bool hasOpenLine = false;
  while (1) {
    bool isFirstDataByte = true;
    uint16_t currentWriteIdx = byteWriteIdx; // atomic snapshot
    while (byteReadIdx != currentWriteIdx) {
      uint8_t b = byteBuffer[byteReadIdx].byte;
      bool ack = byteBuffer[byteReadIdx].ack;
      bool isAddr = byteBuffer[byteReadIdx].isAddr;
      byteReadIdx = (byteReadIdx + 1) & (MAX_I2C_BYTES - 1);
      if (isAddr) {
        /* --- New frame begins (addr) --- */
        if (hasOpenLine) { writeFn("\r\n"); } // close any open lines
        uint8_t addr = (b >> 1);
        char rw = (b & 0x01) ? 'R' : 'W';
        char headerBuf[64];
        snprintf(headerBuf, sizeof(headerBuf), "ADDR=0x%02X:%s DIR=%c DATA=", 
                 addr, ack ? "ACK" : "NACK", rw);
        writeFn(headerBuf);
        hasOpenLine = true;
        isFirstDataByte = true;
      } else {
        /* --- Data bytes --- */
        char dataByteBuf[32];
        snprintf(dataByteBuf, sizeof(dataByteBuf), "%s0x%02X:%s", 
                 isFirstDataByte ? "" : ",", b, ack ? "ACK" : "NACK");
        writeFn(dataByteBuf);
        isFirstDataByte = false;
      }
    }
    /* Close the line if all bytes have been processed and the bus is idle, but a line is still open */
    if (hasOpenLine && (packetStartTime == 0)) {
      writeFn("\r\n");
      hasOpenLine = false;
    }
    /* CHECK FOR ABORT (UART user input) */
    if (availableFn()) {
      if (hasOpenLine) { writeFn("\r\n"); } // close any open lines
      writeFn("OK:STOPPED\r\n");
      break;
    }
    HAL::delay(1);
  }
  /* Deinitialize live monitor interrupts */
  HAL::disableGPIOInterrupt(GPIO_I2C_SDA);
  HAL::disableGPIOInterrupt(GPIO_I2C_SCL);
  //HAL::i2cEnable(0);
}

/* Static functions */
static void resetGlobalMonitorVariables() {
  bitCtr = 0;
  currentByte = 0;
  packetCtr = 0;
  //frameCtr = 0;
  byteCtr = 0;
  lastAddrByte = 0;
  lastAddrAck = false;
  isAddrByteNext = false;
  packetStartTime = 0;
  busyTime = 0;
  memset((void*)(byteBuffer), 0, sizeof(byteBuffer));
  byteWriteIdx = 0;
}

static void printLiveMonitorStats(float busSpeed_kHz, uint32_t packetCtr, uint32_t pps, uint32_t byteCtr, uint32_t bps, float load) {
  printf("=== I2C DOCTOR - LIVE MONITOR ===\n");
  printf("Speed:       %d kHz\n", (int)(round(busSpeed_kHz)));
  printf("Packets:     %lu  (%lu/s)\n", (unsigned long)packetCtr, (unsigned long)pps);
  printf("Bytes:       %lu  (%lu/s)\n", (unsigned long)byteCtr, (unsigned long)bps);
  printf("Load:        %.1f%%\n", load);
  printf("Last addr:   0x%02X / %c (%s)\n", (lastAddrByte>>1), (lastAddrByte&0x1 ? 'R' : 'W'), (lastAddrAck ? "ACK" : "NACK"));
  i2c_byte_t lastBytes[MAX_LAST_BYTES] = {};
  uint16_t currentWriteIdx = byteWriteIdx; // atomic snapshot
  for (uint8_t i = 0; i < MAX_LAST_BYTES; i++) {
    uint16_t idx = (currentWriteIdx - MAX_LAST_BYTES + i) & (MAX_I2C_BYTES - 1);
    lastBytes[i].byte = byteBuffer[idx].byte;
    lastBytes[i].ack = byteBuffer[idx].ack;
    lastBytes[i].isAddr = byteBuffer[idx].isAddr;
  }
  printf("Last bytes:  ");
  for (uint8_t i = 0; i < MAX_LAST_BYTES; i++) { printf("%02X ", lastBytes[i].byte); }
  printf("\n");
  printf("Last acks:   ");
  for (uint8_t i = 0; i < MAX_LAST_BYTES; i++) { printf(" %01X ", lastBytes[i].ack); }
  printf("\n");
  printf("Last isAddr: ");
  for (uint8_t i = 0; i < MAX_LAST_BYTES; i++) { printf(" %01X ", lastBytes[i].isAddr); }
  printf("\n");
  printf("=================================\n");
}

#include "soc/gpio_struct.h"
static void IRAM_ATTR sclRiseISR(void* arg) {
  // uint32_t gpio_num = (uint32_t)(arg);
  /* bit decoder */
  uint32_t gpioIn = GPIO.in; // atomic register snapshot
  uint8_t sda = (gpioIn & (1UL << GPIO_I2C_SDA)) ? 1 : 0; // HAL::readGPIO(GPIO_I2C_SDA);
  if (bitCtr < 8) { // Data bits 0-7
    currentByte = (currentByte << 1) | sda;
    bitCtr += 1;
  } else { // Bit 8 = ACK (0) / NACK (1)
    bool isAck = (sda == 0);
    uint16_t idx = byteWriteIdx;
    byteBuffer[idx].byte = currentByte;
    byteBuffer[idx].ack = isAck;
    byteBuffer[idx].isAddr = isAddrByteNext;
    byteWriteIdx = (idx + 1) & (MAX_I2C_BYTES - 1);
    if (isAddrByteNext) {
      lastAddrByte = currentByte;
      lastAddrAck = isAck;
      isAddrByteNext = false;
    }
    byteCtr += 1;
    bitCtr = 0;
    currentByte = 0;
  }
}

/* Example (to clarify variable meanings):
 *
 * [START] -> [0x29/W] -> [0x01] -> [ReSTART] -> [0x29/R] -> [0xFF] -> [STOP]
 * |___________________________|    |_____________________________|
 *     FRAME 1 (frameCtr = 1)            FRAME 2 (frameCtr = 2)
 * |________________________________________________________________________|
 *                    TRANSACTION / PACKET (packetCtr = 1)
 */
static void IRAM_ATTR sdaChangeISR(void* arg) {
  // uint32_t gpio_num = (uint32_t)(arg);
  uint32_t gpioIn = GPIO.in; // atomic register snapshot
  if (!(gpioIn & (1UL << GPIO_I2C_SCL))) { return; } // nothing to do when SCL is LOW - return as fast as possible
  uint8_t sda = (gpioIn & (1UL << GPIO_I2C_SDA)) ? 1 : 0; // HAL::readGPIO(GPIO_I2C_SDA);
  uint32_t now = HAL::micros();
  bool inPacket = (packetStartTime != 0);
  if (!sda) {
    // START or ReSTART
    if (!inPacket) { // START
      packetCtr += 1;
      packetStartTime = now;
    }
    //frameCtr += 1;
    bitCtr = 0;
    currentByte = 0;
    isAddrByteNext = true;
  } else {
    // STOP
    if (inPacket) {
      busyTime += now - packetStartTime;
      packetStartTime = 0;
    }
  }
}

static bool IRAM_ATTR rmt_rx_done_callback(rmt_channel_handle_t rx_chan, const rmt_rx_done_event_data_t *edata, void *user_ctx) {
  BaseType_t high_task_wakeup = pdFALSE;
  xSemaphoreGiveFromISR(rmt_rx_sem, &high_task_wakeup);
  return high_task_wakeup == pdTRUE;
}

static void init_high_speed_rmt(uint8_t pinNr) {
  if (rmt_rx_sem == NULL) { rmt_rx_sem = xSemaphoreCreateBinary(); }
  rmt_rx_channel_config_t rx_chan_config;
  rx_chan_config.gpio_num = (gpio_num_t)(pinNr);
  rx_chan_config.clk_src = RMT_CLK_SRC_DEFAULT;
  rx_chan_config.resolution_hz = RMT_RESOLUTION_HZ;
  rx_chan_config.mem_block_symbols = 64;
  rx_chan_config.intr_priority = 0;
  rx_chan_config.flags.invert_in = false;
  rx_chan_config.flags.with_dma = false;
  rx_chan_config.flags.allow_pd = false;
  if (rx_channel != NULL) {
    rmt_disable(rx_channel);
    rmt_del_channel(rx_channel);
    rx_channel = NULL;
  }
  rmt_new_rx_channel(&rx_chan_config, &rx_channel);
  rmt_rx_event_callbacks_t cbs = { .on_recv_done = rmt_rx_done_callback, };
  rmt_rx_register_event_callbacks(rx_channel, &cbs, NULL);
  rmt_enable(rx_channel);
  // High-Speed RMT Konfiguration limits setzen
  receive_config.signal_range_min_ns = 200;   // Glitch filter (alles unter 200ns ignorieren)
  receive_config.signal_range_max_ns = 500000; // Timeout (500µs Idle = Übertragung beendet)
}
