/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* ESP32 includes */
#include "esp_log.h"
#include "esp_timer.h"

/* Appliction includes */
#include "app_hal.h"
#include "i2c.h"
#include "i2c_2.h"
#include "versions.h" // CHECK_MIN_HW_VERSION

/* Defines */
#define I2C_2_SPEED   400000 // in Hz
#define IO_EXP_ADDR_PCA9539 0x74
#define IO_EXP_ADDR_PCA9536 0x41
#define IO_EXP_ADDR_PI4IOE5 0x49

/* Structures */
static tftHalConfig_t tftConfig = {
  .writeBytes = hspi_writeBytes,
  .setCsPin = HAL::setTftCsPin,
  .setDcPin = HAL::setTftDcPin,
  .setResetPin = HAL::setTftResetPin,
  .setBacklightPin = HAL::setTftBacklightPin,
  .delay = HAL::delay
};

/* Function prototypes */
static float cycles_to_ns(uint32_t cycles);
static uint32_t measureRiseTimeCycles(gpio_num_t pin);
static uint32_t measureRiseTimeCyclesOverhead(gpio_num_t pin);

/* Global variables */
static const char *TAG = "HAL";
static uint8_t ioExpAddr = 0;

uint8_t GPIO_BTN_DOWN = GPIO_BTN_DOWN_V10;
uint8_t GPIO_LED_Y = GPIO_LED_Y_V10;
uint8_t GPIO_EN_I2C = GPIO_EN_I2C_V10;
uint8_t GPIO_EN_T_RISE = GPIO_EN_T_RISE_V10;

TFT HAL::tft(tftConfig);
static TFT::rotation_t btnRotation = TFT::ROTATION_0;

/* Global functions */
void HAL::init(uint16_t rotation) {
  ESP_LOGI(TAG, "init");

  /* init I/O-Expander and determine HW version */
  HAL::initIOExp(); // this sets HW_VERSION_MAJOR and HW_VERSION_MINOR

  /* init GPIOs */
  HAL::initGPIO(GPIO_BTN_UP, INPUT);
  GPIO_BTN_DOWN = CHECK_MIN_HW_VERSION(1, 1) ? GPIO_BTN_DOWN_V11 : GPIO_BTN_DOWN_V10;
  HAL::initGPIO(GPIO_BTN_DOWN, INPUT);
  //HAL::initGPIO(GPIO_BTN_LEFT, INPUT);
  //HAL::initGPIO(GPIO_BTN_RIGHT, INPUT);
  HAL::initGPIO(GPIO_BTN_MIDDLE, INPUT);
  
  HAL::initGPIO(GPIO_TFT_RESET, OUTPUT);
  HAL::initGPIO(GPIO_TFT_DC, OUTPUT);
  HAL::initGPIO(GPIO_TFT_CS, OUTPUT);
  HAL::initGPIO(GPIO_TFT_BACKLIGHT, OUTPUT);
  HAL::writeGPIO(GPIO_TFT_RESET, 1);
  HAL::writeGPIO(GPIO_TFT_DC, 0);
  HAL::writeGPIO(GPIO_TFT_CS, 1);
  HAL::writeGPIO(GPIO_TFT_BACKLIGHT, 0);

  HAL::initGPIO(GPIO_ADC_VDD_USR, INPUT);
  HAL::initGPIO(GPIO_ADC_SDA, INPUT);
  HAL::initGPIO(GPIO_ADC_SCL, INPUT);

  HAL::initGPIO(GPIO_T_RISE_SDA, INPUT);
  HAL::initGPIO(GPIO_T_RISE_SCL, INPUT);

  GPIO_EN_I2C = CHECK_MIN_HW_VERSION(1, 2) ? GPIO_EN_I2C_V12 : GPIO_EN_I2C_V10;
  GPIO_EN_T_RISE = CHECK_MIN_HW_VERSION(1, 2) ? GPIO_EN_T_RISE_V12 : GPIO_EN_T_RISE_V10;
  HAL::initGPIO(GPIO_EN_I2C, OUTPUT);
  HAL::initGPIO(GPIO_EN_T_RISE, OUTPUT);
  HAL::initGPIO(GPIO_EN_ADC, OUTPUT);
  HAL::initGPIO(GPIO_EN_PULLUPS, OUTPUT);
  HAL::i2cEnable(0);
  HAL::tRiseEnable(0);
  HAL::adcEnable(0);
  HAL::writeGPIO(GPIO_EN_PULLUPS, 1); // default ON

  GPIO_LED_Y = CHECK_MIN_HW_VERSION(1, 1) ? GPIO_LED_Y_V11 : GPIO_LED_Y_V10;
  HAL::initGPIO(GPIO_LED_Y, OUTPUT);
  HAL::initGPIO(GPIO_LED_R, OUTPUT);
  HAL::writeGPIO(GPIO_LED_Y, 0);
  HAL::writeGPIO(GPIO_LED_R, 0);

  /* disable holding TFT backlight LOW during deep sleep */
  gpio_hold_dis(gpio_num_t(GPIO_TFT_BACKLIGHT));

  /* init display */
  hspi_init((gpio_num_t)GPIO_TFT_MISO, (gpio_num_t)GPIO_TFT_MOSI, (gpio_num_t)GPIO_TFT_CLK);
  setButtonRotation(rotation);
  HAL::tft.init(btnRotation);
}

int8_t HAL::initGPIO(uint8_t pinNr, HAL::io_mode_t mode) {
  gpio_config_t gpio;
  gpio.pin_bit_mask = (1ULL << pinNr);
  switch(mode){
    case INPUT: {
      gpio.mode = GPIO_MODE_INPUT;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case OUTPUT: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_OUTPUT;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case INPUT_OUTPUT: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_INPUT_OUTPUT;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case OUTPUT_OD: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_OUTPUT_OD;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case INPUT_OUTPUT_OD: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_INPUT_OUTPUT_OD;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case INPUT_PULLUP: {
      gpio.mode = GPIO_MODE_INPUT;
      gpio.pull_up_en = GPIO_PULLUP_ENABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case OUTPUT_OD_PULLUP: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_OUTPUT_OD;
      gpio.pull_up_en = GPIO_PULLUP_ENABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case INPUT_OUTPUT_OD_PULLUP: {
      if(pinNr >= 34 && pinNr <= 39) return -1; // these pins can not be used as output
      gpio.mode = GPIO_MODE_INPUT_OUTPUT_OD;
      gpio.pull_up_en = GPIO_PULLUP_ENABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_DISABLE;
    } break;
    case INPUT_PULLDOWN: {
      gpio.mode = GPIO_MODE_INPUT;
      gpio.pull_up_en = GPIO_PULLUP_DISABLE;
      gpio.pull_down_en = GPIO_PULLDOWN_ENABLE;
    } break;
    default: return -2;
  }
  gpio.intr_type = GPIO_INTR_DISABLE;
  gpio_config(&gpio);
  return 0;
}

void HAL::writeGPIO(uint8_t pinNr, bool value) {
  gpio_set_level((gpio_num_t)(pinNr), value);
}

bool HAL::readGPIO(uint8_t pinNr) {
  return gpio_get_level((gpio_num_t)(pinNr));
}

uint16_t HAL::analogReadGPIO(uint8_t pinNr, uint32_t nSamples, adc_atten_t atten) {
  return adc_read(pinNr, nSamples, atten);
}

float HAL::measureGPIOVoltage(uint8_t pinNr, uint32_t nSamples) {
  return adc_readVoltage(pinNr, nSamples);
}

float HAL::measureGPIORiseTime(uint8_t pinNr) {
  HAL::initGPIO(pinNr, HAL::INPUT);
  HAL::delay(1);
  /* Do not measure, when pin is not HIGH */
  if (!HAL::readGPIO(pinNr)) {
    ESP_LOGW(TAG, "pinNr = %u is LOW! -> exit (1)", pinNr);
    return 0;
  }
  // /* To prevent crashes: Make sure pin behaves as expected before measuring
  //    (this not required when EN_TIMEOUT_CYCLES == 1) */
  // HAL::initGPIO(pinNr, HAL::OUTPUT);
  // HAL::writeGPIO(pinNr, 0);
  // HAL::initGPIO(pinNr, HAL::INPUT);
  // HAL::delay(1);
  // if (!HAL::readGPIO(pinNr)) {
  //   ESP_LOGW(TAG, "pinNr = %u is LOW! -> exit (2)", pinNr);
  //   return 0;
  // }
  /* Measure low level */
  uint32_t baseline = measureRiseTimeCyclesOverhead((gpio_num_t)pinNr);
  ESP_LOGW(TAG, "baseline = %lu cycles", baseline);
  uint32_t riseTime = measureRiseTimeCycles((gpio_num_t)pinNr);
  uint32_t t2 = measureRiseTimeCycles((gpio_num_t)pinNr);
  uint32_t t3 = measureRiseTimeCycles((gpio_num_t)pinNr);
  if (t2 < riseTime) { riseTime = t2; }
  if (t3 < riseTime) { riseTime = t3; }
  ESP_LOGW(TAG, "rise time = %lu cycles", riseTime);
  //ESP_LOGW(TAG, "rise time2 = %lu cycles", t2);
  //ESP_LOGW(TAG, "rise time3 = %lu cycles", t3);
  ESP_LOGW(TAG, "rise time delta = %lu cycles", riseTime-baseline);
  float riseTime_ns = (baseline > riseTime ? 0 : cycles_to_ns(riseTime-baseline));
  ESP_LOGI(TAG, "rise time = %.2f ns", riseTime_ns);
  return riseTime_ns;
}

bool HAL::enableGPIOInterrupt(uint8_t pinNr, void (*funcPtr)(void*), HAL::io_intr_type_t intrType) {
  esp_err_t ret = gpio_set_intr_type((gpio_num_t)pinNr, (gpio_int_type_t)intrType);
  if (ret == ESP_OK) {
    static bool wasGpioIsrInstalled = false;
    if (!wasGpioIsrInstalled) {
      ret = gpio_install_isr_service(ESP_INTR_FLAG_IRAM); // make sure all your ISR handlers has the IRAM_ATTR flag!
      wasGpioIsrInstalled = (ret == ESP_OK);
    }
    ret = gpio_isr_handler_add((gpio_num_t)pinNr, funcPtr, (void*)((uint32_t)pinNr));
  }
  return (ret == ESP_OK);
}

bool HAL::disableGPIOInterrupt(uint8_t pinNr) {
  return (gpio_isr_handler_remove((gpio_num_t)pinNr) == ESP_OK);
}

bool HAL::readBtnUp() {
  switch(btnRotation) {
    case TFT::ROTATION_0: return readGPIO(GPIO_BTN_UP);
    case TFT::ROTATION_90: return readGPIO(GPIO_BTN_LEFT);
    case TFT::ROTATION_180: return readGPIO(GPIO_BTN_DOWN);
    case TFT::ROTATION_270: return readGPIO(GPIO_BTN_RIGHT);
  }
  return false;
}

bool HAL::readBtnDown() {
  switch(btnRotation) {
    case TFT::ROTATION_0: return readGPIO(GPIO_BTN_DOWN);
    case TFT::ROTATION_90: return readGPIO(GPIO_BTN_RIGHT);
    case TFT::ROTATION_180: return readGPIO(GPIO_BTN_UP);
    case TFT::ROTATION_270: return readGPIO(GPIO_BTN_LEFT);
  }
  return false;
}

bool HAL::readBtnLeft() {
  switch(btnRotation) {
    case TFT::ROTATION_0: return readGPIO(GPIO_BTN_LEFT);
    case TFT::ROTATION_90: return readGPIO(GPIO_BTN_DOWN);
    case TFT::ROTATION_180: return readGPIO(GPIO_BTN_RIGHT);
    case TFT::ROTATION_270: return readGPIO(GPIO_BTN_UP);
  }
  return false;
}

bool HAL::readBtnRight() {
  switch(btnRotation) {
    case TFT::ROTATION_0: return readGPIO(GPIO_BTN_RIGHT);
    case TFT::ROTATION_90: return readGPIO(GPIO_BTN_UP);
    case TFT::ROTATION_180: return readGPIO(GPIO_BTN_LEFT);
    case TFT::ROTATION_270: return readGPIO(GPIO_BTN_DOWN);
  }
  return false;
}

bool HAL::readBtnMiddle() {
  return !readGPIO(GPIO_BTN_MIDDLE);
}

bool HAL::isAnyButtonPressed() {
  return (HAL::readBtnUp() || HAL::readBtnDown() || HAL::readBtnLeft() || HAL::readBtnRight() || HAL::readBtnMiddle());
}

uint8_t HAL::readBtnByte() {
  return ((HAL::readBtnUp() << 4) | (HAL::readBtnDown() << 3) | (HAL::readBtnLeft() << 2) | (HAL::readBtnRight() << 1) | (HAL::readBtnMiddle() << 0));
}

void HAL::setButtonRotation(uint16_t rotation) {
  btnRotation = (TFT::rotation_t)(rotation);
}

TFT::rotation_t HAL::getButtonRotation() {
  return btnRotation;
}

void HAL::setTftCsPin(bool value) {
  writeGPIO(GPIO_TFT_CS, value);
}

void HAL::setTftDcPin(bool value) {
  writeGPIO(GPIO_TFT_DC, value);
}

void HAL::setTftResetPin(bool value) {
  writeGPIO(GPIO_TFT_RESET, value);
}

#include "driver/ledc.h"

#define TFT_BACKLIGHT_PWM_MODE    LEDC_LOW_SPEED_MODE
#define TFT_BACKLIGHT_PWM_TIMER   LEDC_TIMER_0
#define TFT_BACKLIGHT_PWM_CHANNEL LEDC_CHANNEL_1
#define TFT_BACKLIGHT_PWM_FREQ    (5000)

bool tftBacklightPwmInit = false;
uint8_t tftBacklightPwmPercent = 100;

void HAL::setTftBacklight(uint8_t percent) { // 0... 100
  if (percent > 100) percent = 100;
  if (tftBacklightPwmInit) {
    ledc_set_duty(TFT_BACKLIGHT_PWM_MODE, TFT_BACKLIGHT_PWM_CHANNEL, (uint32_t)(8191)*percent/100);
    ledc_update_duty(TFT_BACKLIGHT_PWM_MODE, TFT_BACKLIGHT_PWM_CHANNEL);
  } else {
    // Prepare and then apply the LEDC PWM timer configuration
    ledc_timer_config_t ledc_timer = {
      .speed_mode      = TFT_BACKLIGHT_PWM_MODE,
      .duty_resolution = LEDC_TIMER_13_BIT, // 0... 8191
      .timer_num       = TFT_BACKLIGHT_PWM_TIMER,
      .freq_hz         = TFT_BACKLIGHT_PWM_FREQ,
      .clk_cfg         = LEDC_AUTO_CLK,
      .deconfigure     = false
    };
    ledc_timer_config(&ledc_timer);
    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
      .gpio_num        = GPIO_TFT_BACKLIGHT,
      .speed_mode      = TFT_BACKLIGHT_PWM_MODE,
      .channel         = TFT_BACKLIGHT_PWM_CHANNEL,
      .intr_type       = LEDC_INTR_DISABLE,
      .timer_sel       = TFT_BACKLIGHT_PWM_TIMER,
      .duty            = (uint32_t)(8191)*percent/100,
      .hpoint          = 0,
      .sleep_mode      = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
      .flags           = { .output_invert = 0 },
      .deconfigure     = false
    };
    ledc_channel_config(&ledc_channel);
    tftBacklightPwmInit = true;
  }
  tftBacklightPwmPercent = percent;
}

uint8_t HAL::getTftBacklight() {
  return tftBacklightPwmPercent;
}

void HAL::setTftBacklightPin(bool value) {
  if (tftBacklightPwmInit) {
    tftBacklightPwmPercent = (value*100);
    ledc_set_duty(TFT_BACKLIGHT_PWM_MODE, TFT_BACKLIGHT_PWM_CHANNEL, (uint32_t)(8191)*tftBacklightPwmPercent/100);
    ledc_update_duty(TFT_BACKLIGHT_PWM_MODE, TFT_BACKLIGHT_PWM_CHANNEL);
  } else {
    writeGPIO(GPIO_TFT_BACKLIGHT, value);
  }
}

bool HAL::getTftBacklightPin() {
  if (tftBacklightPwmInit) {
    return (tftBacklightPwmPercent > 0);
  } else {
    return readGPIO(GPIO_TFT_BACKLIGHT);
  }
}

#define GENERIC_PWM_MODE    LEDC_LOW_SPEED_MODE
#define GENERIC_PWM_TIMER   LEDC_TIMER_1
#define GENERIC_PWM_FREQ    (500)
#define GENERIC_PWM_DC_RES  (12)

bool genericPwmTimerInit = false;
uint32_t pwmFreq = GENERIC_PWM_FREQ;
uint8_t dutyCycleResolution = GENERIC_PWM_DC_RES;
bool activePWMChannels[LEDC_CHANNEL_MAX] = {false};

void HAL::setPWMFrequency(uint32_t freq) {
  pwmFreq = freq;
  if (genericPwmTimerInit) ledc_set_freq(GENERIC_PWM_MODE, GENERIC_PWM_TIMER, pwmFreq);
}

void HAL::setPWMDutyCycleResolution(uint8_t res) { // 0... 20
  if (res > 20) res = 20;
  dutyCycleResolution = res;
  if (genericPwmTimerInit) genericPwmTimerInit = false; // to reinit timer when calling the next writePWM()
}

static ledc_channel_t getLedChannel(gpio_num_t pinNr) {
  // Determine LEDC_CHANNEL
  ledc_channel_t channel = LEDC_CHANNEL_0;
  switch(pinNr) {
    case GPIO_NUM_5:  channel = LEDC_CHANNEL_0; break;
    case GPIO_NUM_7:  channel = LEDC_CHANNEL_1; break;
    case GPIO_NUM_8:  channel = LEDC_CHANNEL_2; break;
    case GPIO_NUM_21: channel = LEDC_CHANNEL_3; break;
    case GPIO_NUM_22: channel = LEDC_CHANNEL_4; break;
    //case GPIO_NUM_26: channel = LEDC_CHANNEL_5; break;
    case GPIO_NUM_32: channel = LEDC_CHANNEL_6; break;
    case GPIO_NUM_33: channel = LEDC_CHANNEL_7; break;
    default: break;
  }
  return channel;
}

void HAL::writePWM(gpio_num_t pinNr, uint32_t dutyCycleValue) { // 0... 2^dutyCycleResolution
  uint32_t maxDutyCycleValue = ((uint32_t)(2) << (dutyCycleResolution-1));
  if (dutyCycleValue > maxDutyCycleValue) dutyCycleValue = maxDutyCycleValue;
  if (!genericPwmTimerInit) {
    // Prepare and then apply the LEDC PWM timer configuration
    ledc_timer_config_t ledc_timer = {
      .speed_mode      = GENERIC_PWM_MODE,
      .duty_resolution = (ledc_timer_bit_t)(dutyCycleResolution), // LEDC_TIMER_1_BIT... LEDC_TIMER_20_BIT
      // f_highest_13bit: 9765 Hz = floor(80000000/(1*2^13))
      // f_lowest_13bit: 10 Hz = ceil(80000000/(1024*2^13))
      // f_highest_12bit: 19531 Hz = floor(80000000/(1*2^12))
      // f_lowest_12bit: 20 Hz = ceil(80000000/(1024*2^12))
      // f_highest_11bit: 39062 Hz = floor(80000000/(1*2^11))
      // f_lowest_11bit: 39 Hz = ceil(80000000/(1024*2^11))
      .timer_num       = GENERIC_PWM_TIMER,
      .freq_hz         = pwmFreq,
      .clk_cfg         = LEDC_AUTO_CLK,
      .deconfigure     = false
    };
    ledc_timer_config(&ledc_timer);
    genericPwmTimerInit = true;
  }
  // Determine LEDC_CHANNEL
  ledc_channel_t channel = getLedChannel(pinNr);
  if (activePWMChannels[channel]) {
    // Only change the duty value when channel already active
    ledc_set_duty(GENERIC_PWM_MODE, channel, dutyCycleValue);
    ledc_update_duty(GENERIC_PWM_MODE, channel);
  } else {
    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
      .gpio_num        = pinNr,
      .speed_mode      = GENERIC_PWM_MODE,
      .channel         = channel,
      .intr_type       = LEDC_INTR_DISABLE,
      .timer_sel       = GENERIC_PWM_TIMER,
      .duty            = dutyCycleValue,
      .hpoint          = 0,
      .sleep_mode      = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD,
      .flags           = { .output_invert = 0 },
      .deconfigure     = false
    };
    ledc_channel_config(&ledc_channel);
    activePWMChannels[channel] = true;
  }
}

void HAL::stopPWM(gpio_num_t pinNr) {
  ledc_channel_t channel = getLedChannel(pinNr);
  if (activePWMChannels[channel]) {
    ledc_stop(GENERIC_PWM_MODE, channel, 0);
    activePWMChannels[channel] = false;
  }
}

#include <driver/dac_oneshot.h>
void HAL::writeDAC(gpio_num_t pinNr, uint8_t value) {
  if (pinNr == GPIO_NUM_25 || pinNr == GPIO_NUM_26) {
    dac_channel_t channel = (pinNr == GPIO_NUM_25 ? DAC_CHAN_0 : DAC_CHAN_1);
    const dac_oneshot_config_t oneshotCfg = {
      .chan_id = channel
    };
    dac_oneshot_handle_t oneshotHandle;
    dac_oneshot_new_channel(&oneshotCfg, &oneshotHandle);
    dac_oneshot_output_voltage(oneshotHandle, value); // Generally it'll take 7~11 us on ESP32 and 10~21 us on ESP32-S2
  }
}

void HAL::delay(uint32_t time) {
  vTaskDelay(pdMS_TO_TICKS(time));
}

uint32_t HAL::millis() {
  return (xTaskGetTickCount()*portTICK_PERIOD_MS);
}

uint32_t IRAM_ATTR HAL::micros() {
  return (uint32_t)(esp_timer_get_time());
}

uint32_t IRAM_ATTR HAL::cycles() {
  return esp_cpu_get_cycle_count();
}

void HAL::restart() {
  ESP_LOGW(TAG, "restart...");
  HAL::tft.clear();
  HAL::tft.update();
  HAL::setTftBacklightPin(0);
  //wifi.disconnect();
  HAL::delay(50);
  esp_deep_sleep(1000); // clean, complete shutdown and wake-up after 1 ms
  //esp_restart();  // peripherals (except for WiFi, BT, UART0, SPI1, and legacy timers) are not reset
  while(1) { HAL::delay(portMAX_DELAY); } // block program
}

void HAL::turnOff(uint64_t us) {
  // /* hold TFT backlight LOW during deep sleep */
  // HAL::setTftBacklightPin(0);
  // gpio_hold_en(gpio_num_t(GPIO_TFT_BACKLIGHT));
  // gpio_deep_sleep_hold_en();
  /* configure the wake up buttons */
  if (CHECK_MIN_HW_VERSION(1, 1)) { // >= V11
    uint64_t buttonLongLong = 0;
    buttonLongLong |= (1ULL << GPIO_BTN_UP);
    buttonLongLong |= (1ULL << GPIO_BTN_DOWN);
    // buttonLongLong |= (1ULL << GPIO_BTN_RIGHT);
    // buttonLongLong |= (1ULL << GPIO_BTN_LEFT);
    esp_sleep_enable_ext1_wakeup(buttonLongLong, ESP_EXT1_WAKEUP_ANY_HIGH);
  }
  esp_sleep_enable_ext0_wakeup(gpio_num_t(GPIO_BTN_MIDDLE), 0); // LOW
  // esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_OFF);    // ~0.1uA less -> if off, an ext. pull-up/down is requiered and ext0 doesn't work anymore!
  // esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_SLOW_MEM, ESP_PD_OPTION_OFF);  // ~0.5uA less
  // esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_FAST_MEM, ESP_PD_OPTION_OFF);  // ~0.5uA less -> required for wake up button recognation!
  esp_sleep_pd_config(ESP_PD_DOMAIN_MAX, ESP_PD_OPTION_AUTO);
  /* wait until no button is pressed */
  ESP_LOGE(TAG, "turnOff(%lld)...", us);
  do {
    HAL::delay(50);
  } while(HAL::isAnyButtonPressed());
  /* start deep sleep */
  if (us) esp_deep_sleep(us);
  else esp_deep_sleep_start();
}

void HAL::initIOExp() {
  i2c_2_init((gpio_num_t)GPIO_I2C_2_SDA, (gpio_num_t)GPIO_I2C_2_SCL, I2C_2_SPEED);
  /* determine HW version by probing I/O-Expander */
  if (i2c_2_probe(IO_EXP_ADDR_PCA9539) == ESP_OK) {         // HW >= V11
    ioExpAddr = IO_EXP_ADDR_PCA9539;
    HW_VERSION_MAJOR = 1;
    /* check minor hw version indicator (P13-10) */
    uint8_t data = 0;
    esp_err_t ret = i2c_2_read(ioExpAddr, 0x01, 1, &data, 1); // 0x01 = input port 1 register
    if (ret == ESP_OK && (data & 0x0F) == 0x00) {
      HW_VERSION_MINOR = 1; // only set to V11 when 0x00 was read
    } else {
      HW_VERSION_MINOR = 2; // set default to V12 (0x02)
    }
  } else if (i2c_2_probe(IO_EXP_ADDR_PCA9536) == ESP_OK) {  // HW == V10
    ioExpAddr = IO_EXP_ADDR_PCA9536;
    HW_VERSION_MAJOR = 1;
    HW_VERSION_MINOR = 0;
  } else if (i2c_2_probe(IO_EXP_ADDR_PI4IOE5) == ESP_OK) {  // HW < V10
    ioExpAddr = IO_EXP_ADDR_PI4IOE5;
    HW_VERSION_MAJOR = 0;
    HW_VERSION_MINOR = 1;
  }
  assert(ioExpAddr != 0);
  assert(HW_VERSION_MAJOR != 0 || HW_VERSION_MINOR != 0);
  /* init I/O-Expander */
  if (CHECK_MIN_HW_VERSION(1, 1)) { // >= V11
    // Reg0: 0x00 = input port 0 register (read only)
    // Reg1: 0x01 = input port 1 register (read only)
    // Reg2: 0x02 = output port 0 register
    // Reg3: 0x03 = output port 1 register
    // Reg4: 0x04 = polarity inversion register 0 (1 means input pin inverted)
    // Reg5: 0x05 = polarity inversion register 1 (1 means input pin inverted)
    // Reg6: 0x06 = configuration register 0 (I/O direction:  1 means input, 0 means output)
    // Reg7: 0x07 = configuration register 1 (I/O direction:  1 means input, 0 means output)
    uint8_t data = 0b11111100; // IO0&1 = Outputs
    i2c_2_write(ioExpAddr, 0x06, 1, &data, 1);
    data = 0b00111111; // IO16&17 = Outputs
    i2c_2_write(ioExpAddr, 0x07, 1, &data, 1);
    data = 0x00; // IO0-17 = LOW
    i2c_2_write(ioExpAddr, 0x02, 1, &data, 1);
    i2c_2_write(ioExpAddr, 0x03, 1, &data, 1);
  } else {
    // Reg0: 0x00 = input port register (read only)
    // Reg1: 0x01 = output port register
    // Reg2: 0x02 = polarity inversion register (1 means input pin inverted)
    // Reg3: 0x03 = configuration register (I/O direction:  1 means input, 0 means output)
    uint8_t data = 0xF0; // IO0-3 = Outputs
    i2c_2_write(ioExpAddr, 0x03, 1, &data, 1);
    data = 0x00; // IO0-3 = LOW
    i2c_2_write(ioExpAddr, 0x01, 1, &data, 1);
  }
}

void HAL::writeIOExp(uint8_t data) {
  if (CHECK_MIN_HW_VERSION(1, 1)) { // >= V11
    uint8_t tmpData = data & 0b00000011;
    i2c_2_write(ioExpAddr, 0x02, 1, &tmpData, 1);
    tmpData = (data & 0b00001100) << 4;
    i2c_2_write(ioExpAddr, 0x03, 1, &tmpData, 1);
  } else {
    i2c_2_write(ioExpAddr, 0x01, 1, &data, 1);
  }
}

uint8_t HAL::readIOExpOutputRegister() {
  uint8_t data = 0;
  if (CHECK_MIN_HW_VERSION(1, 1)) { // >= V11
    uint8_t tmpData;
    i2c_2_read(ioExpAddr, 0x02, 1, &tmpData, 1);
    data = tmpData & 0b00000011;
    i2c_2_read(ioExpAddr, 0x03, 1, &tmpData, 1);
    data |= (tmpData & 0b11000000) >> 4;
  } else {
    i2c_2_read(ioExpAddr, 0x01, 1, &data, 1);
  }
  return data;
}

void HAL::i2cEnable(bool en) {
  if (CHECK_MIN_HW_VERSION(1, 2)) { // >= V12
    HAL::writeGPIO(GPIO_EN_I2C, en);
  } else if (CHECK_MIN_HW_VERSION(1, 1)) { // >= V11
    HAL::writeGPIO(GPIO_EN_I2C, !en); // !EN_I2C
  } else {
    HAL::writeGPIO(GPIO_EN_I2C, en);
  }
}

void HAL::tRiseEnable(bool en) {
  HAL::writeGPIO(GPIO_EN_T_RISE, en);
}

void HAL::adcEnable(bool en) {
  HAL::writeGPIO(GPIO_EN_ADC, en);
}

void HAL::i2cInit(uint8_t sda, uint8_t scl, uint32_t speed) {
  /*
   * The ESP32 I2C driver, the hardware level shifter, and pull-up resistors introduce
   * a fixed signal propagation delay (t_overhead). We compensate for this by driving
   * the internal I2C controller at a higher target frequency (f_compensated).
   *
   * Reference measurements (3.3V, onboard 1k pull-up resistors, no external load):
   *   t_overhead = (1 / f_uncompensated) - (1 / f_target)
   *   f_compensated = f_target / (1 - (f_target * t_overhead))
   *
   * Measured f_uncompensated and calculated t_overhead:
   *    HW V10 (PI6ULS5V9509)           HW V12 (LSF0102)
   * 833kHz @ 1MHz   -> 200ns        943kHz @ 1MHz   -> 60ns
   * 367kHz @ 400kHz -> 225ns        390kHz @ 400kHz -> 64ns
   * 192kHz @ 200kHz -> 208ns        200kHz @ 200kHz ->  0ns
   *  98kHz @ 100kHz -> 204ns        100kHz @ 100kHz ->  0ns
   *  50kHz @  50kHz ->   0ns         50kHz @  50kHz ->  0ns
   *
   * Selected averages:
   *   V10: t_overhead = ~210ns       V12: t_overhead = ~62ns
   */
  uint32_t compensatedSpeed = speed;
  const float t_overhead = CHECK_MIN_HW_VERSION(1, 1) ? 62e-9f : 210e-9f;
  float denominator = 1.0f - ((float)speed * t_overhead);
  if (denominator > 0.0f) { // Safety-Guard
    compensatedSpeed = (uint32_t)((float)speed / denominator);
  }
  i2c_init((gpio_num_t)sda, (gpio_num_t)scl, compensatedSpeed);
}

/* Static functions */
static float cycles_to_ns(uint32_t cycles) {
  return ((float)(cycles) * (1000000000.0f / CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ / 1000000.0f));
}

IRAM_ATTR __attribute__((aligned(32), optimize("O3"), noinline)) static void delayIRAM(uint32_t ms) {
  vTaskDelay(pdMS_TO_TICKS(ms));
}

#include "soc/gpio_reg.h"
#include "soc/gpio_struct.h"
#define EN_TIMEOUT_CYCLES   1
const uint32_t TIMEOUT_CYCLES = 5000; // max realistic rise time ~3.4us (10k + 400pF), timeout = ~21us (5000 cycles @ 240MHz)
IRAM_ATTR __attribute__((aligned(32), optimize("O3"), noinline)) static uint32_t measureRiseTimeCycles(gpio_num_t pin) { // 1 cycle ~4.17ns @ 240MHz
  bool timeout = false;
  uint32_t startCycle, endCycle;
  uint32_t pinMask32;
  volatile uint32_t *regEnOut, *regSetOut, *regEnIn, *regGetIn;
  if (pin < 32) {
    pinMask32 = (1UL << pin);
    regEnOut  = (volatile uint32_t *)GPIO_ENABLE_W1TS_REG; // GPIO.enable_w1ts
    regSetOut = (volatile uint32_t *)GPIO_OUT_W1TC_REG; // GPIO.out_w1tc
    regEnIn   = (volatile uint32_t *)GPIO_ENABLE_W1TC_REG; // GPIO.enable_w1tc
    regGetIn  = (volatile uint32_t *)GPIO_IN_REG; // GPIO.in
  } else {
    pinMask32 = (1UL << (pin - 32));
    regEnOut  = (volatile uint32_t *)GPIO_ENABLE1_W1TS_REG; // GPIO.enable1_w1ts.data
    regSetOut = (volatile uint32_t *)GPIO_OUT1_W1TC_REG; // GPIO.out1_w1tc.val
    regEnIn   = (volatile uint32_t *)GPIO_ENABLE1_W1TC_REG; // GPIO.enable1_w1tc.data
    regGetIn  = (volatile uint32_t *)GPIO_IN1_REG; // GPIO.in1.data
  }
  *regEnOut = pinMask32; // gpio_set_direction(pin, GPIO_MODE_OUTPUT);
  *regSetOut = pinMask32; // gpio_set_level(pin, 0); // set pin to LOW
  delayIRAM(1); // ensure fully discharged
  asm volatile("" ::: "memory");
  portDISABLE_INTERRUPTS();
  startCycle = esp_cpu_get_cycle_count();
  *regEnIn = pinMask32; // gpio_set_direction(pin, GPIO_MODE_INPUT);
  while (!(*regGetIn & pinMask32)) {
#if (EN_TIMEOUT_CYCLES == 1)
    if ((esp_cpu_get_cycle_count() - startCycle) > TIMEOUT_CYCLES) {
      timeout = true;
      break;
    }
#else
    asm volatile("");
#endif
  }
  endCycle = esp_cpu_get_cycle_count();
  portENABLE_INTERRUPTS();
  asm volatile("" ::: "memory");
  gpio_set_direction(pin, GPIO_MODE_INPUT); // default pin mode
  delayIRAM(1); // ensure fully charged
  uint32_t deltaCycle = endCycle - startCycle;
  if (timeout) { deltaCycle = 0; } // return 0 when timeout
  return deltaCycle;
}

IRAM_ATTR __attribute__((aligned(32), optimize("O3"), noinline)) static uint32_t measureRiseTimeCyclesOverhead(gpio_num_t pin) { // 1 cycle ~4.17ns @ 240MHz
  bool timeout = false;
  uint32_t startCycle, endCycle;
  uint32_t pinMask32;
  volatile uint32_t *regEnOut, *regSetOut, *regResetOut, *regGetIn;
  if (pin < 32) {
    pinMask32 = (1UL << pin);
    regEnOut  = (volatile uint32_t *)GPIO_ENABLE_W1TS_REG; // GPIO.enable_w1ts
    regSetOut = (volatile uint32_t *)GPIO_OUT_W1TC_REG; // GPIO.out_w1tc
    regResetOut = (volatile uint32_t *)GPIO_OUT_W1TS_REG; // GPIO.out_w1ts
    regGetIn  = (volatile uint32_t *)GPIO_IN_REG; // GPIO.in
  } else {
    pinMask32 = (1UL << (pin - 32));
    regEnOut  = (volatile uint32_t *)GPIO_ENABLE1_W1TS_REG; // GPIO.enable1_w1ts.data
    regSetOut = (volatile uint32_t *)GPIO_OUT1_W1TC_REG; // GPIO.out1_w1tc.val
    regResetOut = (volatile uint32_t *)GPIO_OUT1_W1TS_REG; // GPIO.out1_w1ts.val
    regGetIn  = (volatile uint32_t *)GPIO_IN1_REG; // GPIO.in1.data
  }
  *regEnOut = pinMask32; // gpio_set_direction(pin, GPIO_MODE_OUTPUT);
  *regSetOut = pinMask32; // gpio_set_level(pin, 0); // set pin to LOW
  delayIRAM(1); // ensure fully discharged
  asm volatile("" ::: "memory");
  portDISABLE_INTERRUPTS();
  startCycle = esp_cpu_get_cycle_count();
  *regResetOut = pinMask32; // force instant HIGH
  while (!(*regGetIn & pinMask32)) {
#if (EN_TIMEOUT_CYCLES == 1)
    if ((esp_cpu_get_cycle_count() - startCycle) > TIMEOUT_CYCLES) {
      timeout = true;
      break;
    }
#else
    asm volatile("");
#endif
  }
  endCycle = esp_cpu_get_cycle_count();
  portENABLE_INTERRUPTS();
  asm volatile("" ::: "memory");
  gpio_set_direction(pin, GPIO_MODE_INPUT); // default pin mode
  delayIRAM(1); // ensure fully charged
  uint32_t deltaCycle = endCycle - startCycle;
  if (timeout) { deltaCycle = 0; } // return 0 when timeout
  return deltaCycle;
}

// Cycle measurements:
// @10k, 3k2, 4k7, 2k2, 0k7, 1k
// 219, 99, 123, 99, 75, 75 (with timeout)
// 206, 98, 116, 80, 62, 62 (without timeout, with NOP)
// 209, 101, 119, 83, 65, 65 (without timeout, without NOP)
// => The problem with a timeout is, that there's no longer a measurable
//    difference between 3.2k and 2.2k!
// 190, 82, 100, 64, 46, 46 (without timeout, with NOP, with predeclared gpio_reg.h)
// 205, 100, 121, 79, 58, 58 (with timeout, with predeclared gpio_reg.h)
// => With predeclared gpio_reg.h, using timeout is available again
// => In both cases: there's no difference between 2.2k and 1.8k
// => 64 - 46 = 18 cycles per loop -> 75ns accuracy (!)
