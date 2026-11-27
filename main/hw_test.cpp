/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

#include "hw_test.h"
#include "i2c.h"
#include "i2c_diagnose.h"

/* Defines */
#define V_MIN_VALID        0.9f // in V
#define V_MAX_VALID        3.6f    // in V
#define T_RISE_MIN_VALID   20.0f   // in ns, below this is likely a measurement artifact
#define T_RISE_MAX_VALID   8000.0f // in ns, above this suggests missing/shorted pullup
#define COLOR_TEST_GREEN   color(0, 228, 20)
#define COLOR_TEST_YELLOW  color(255, 210, 0)
#define COLOR_TEST_RED     color(255, 0, 140)

/* Function prototypes */
static void testButton(uint8_t buttonNumberToTest, const char *buttonName, uint8_t testLineNumber);
static void drawHeadline(void);
static void drawTestName(uint8_t lineNumber, const char *text);
static void drawTestResult(uint8_t lineNumber, bool testPassed);
static void drawTestInfo(uint8_t lineNumber, const char *text);
static bool drawQuestion(const char *text, bool preselection);

/* Global variables */
static const char *TAG = "HW-Test";
static const uint8_t X_TAB1 = 10;
static const uint8_t X_TAB2 = 130;
static const uint8_t X_TAB3 = 240;
static const uint8_t X_END = 240;
static const uint8_t Y_TAB1 = 15;
static const uint8_t Y_TAB2 = 25;
static const uint8_t Y_TAB3 = 170;
static const uint8_t Y_END = 240;

/* Functions */
void handleHwTest(esp_reset_reason_t resetReason) {
  printf("Start HW-Test\n");
  HAL::tft.clear();

  /* Draw headline */
  drawHeadline();

  /* Handle brownout rst */
  if (resetReason == ESP_RST_BROWNOUT) {
    drawTestName(2, "Brownout detected!");
    drawTestName(4, "Please fix the power supply");
    drawTestName(5, "issue (e.g. replace LDO)");
    drawTestName(7, "Test Result");
    drawTestResult(7, false);
    while(1) HAL::delay(5000);
  }

  bool errorFlag = false;
  uint8_t lineNumber = 1;

  /* Button Test ======================================== */
  drawTestName(lineNumber, "Button");
  printf("Test Buttons\n");
  testButton(0b0001, "UP", lineNumber);
  testButton(0b0010, "MIDDLE", lineNumber);
  testButton(0b0100, "DOWN", lineNumber);
  drawTestResult(lineNumber, true);
  printf("Button test passed\n");

  /* Display Test ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "Display");
  drawTestInfo(lineNumber, "Check Pixel");
  printf("Test Display\n");
  //Show white display
  HAL::delay(1000);
  HAL::tft.stroke(COLOR_WHITE);
  HAL::tft.fill(COLOR_WHITE);
  HAL::tft.drawRectangle(0, 0, X_END, Y_END);
  HAL::tft.update();
  HAL::setTftBacklight(32);
  HAL::delay(1000);
  HAL::setTftBacklight(64);
  HAL::delay(1000);
  HAL::setTftBacklight(100);
  HAL::delay(1000);
  HAL::setTftBacklight(64);
  //Redraw
  HAL::tft.stroke(COLOR_BLACK);
  HAL::tft.fill(COLOR_BLACK);
  HAL::tft.drawRectangle(0, 0, X_END, Y_END);
  HAL::tft.update();
  HAL::tft.noFill();
  drawHeadline();
  drawTestName(1, "Button");
  drawTestResult(1, true);
  drawTestName(lineNumber, "Display");
  drawTestInfo(lineNumber, "Check Pixel");
  if(drawQuestion("All pixels white & backlight?", true)) {
    drawTestResult(lineNumber, true);
    printf("Display test passed\n");
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "Diplay test failed");
  }

  /* VDD select ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "VDD select");
  drawTestInfo(lineNumber, "Enable VDD");
  printf("Test VDD select\n");
  if(drawQuestion("VDD LED green?", true)) {
    float vddUsr = readVddUsr();
    ESP_LOGE(TAG, "vddUsr = %.2f V", vddUsr);
    if (vddUsr > VDD_USR_MIN && vddUsr < VDD_USR_MAX) {
      drawTestResult(lineNumber, true);
      printf("VDD select passed\n");
    } else {
      drawTestResult(lineNumber, false);
      errorFlag |= 1;
      ESP_LOGE(TAG, "VDD select failed");
    }
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "VDD select failed");
  }
  
  /* LEDs ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "LEDs");
  printf("Test LEDs\n");
  HAL::i2cEnable(1);
  HAL::writeGPIO(GPIO_LED_Y, 1);
  HAL::writeGPIO(GPIO_LED_R, 1);
  if(drawQuestion("All LEDs on?", true)) {
    drawTestResult(lineNumber, true);
    printf("LEDs passed\n");
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "LEDs failed");
  }
  HAL::i2cEnable(0);
  HAL::writeGPIO(GPIO_LED_Y, 0);
  HAL::writeGPIO(GPIO_LED_R, 0);

  /* ADC ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "ADC");
  drawTestInfo(lineNumber, "Enable 10k PUs");
  printf("Test ADC\n");
  if(drawQuestion("Both 10k pullups enabled?", true)) {
    HAL::adcEnable(1);
    HAL::delay(100);
    float vAdcSda = HAL::measureGPIOVoltage(GPIO_ADC_SDA, 100);
    float vAdcScl = HAL::measureGPIOVoltage(GPIO_ADC_SCL, 100);
    ESP_LOGE(TAG, "vAdcSda = %.2f V", vAdcSda);
    ESP_LOGE(TAG, "vAdcScl = %.2f V", vAdcScl);
    if ((vAdcSda > V_MIN_VALID && vAdcSda < V_MAX_VALID) && (vAdcScl > V_MIN_VALID && vAdcScl < V_MAX_VALID)) {
      drawTestResult(lineNumber, true);
      printf("ADC passed\n");
    } else {
      drawTestResult(lineNumber, false);
      errorFlag |= 1;
      ESP_LOGE(TAG, "ADC failed");
    }
    HAL::adcEnable(0);
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "ADC failed");
  }

  /* T_RISE ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "T_RISE");
  printf("Test T_RISE\n");
  HAL::tRiseEnable(1);
  HAL::delay(10);
  float tRiseSda = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda = %.2f ns", tRiseSda);
  ESP_LOGE(TAG, "tRiseScl = %.2f ns", tRiseScl);
  if ((tRiseSda > T_RISE_MIN_VALID && tRiseSda < T_RISE_MAX_VALID) && (tRiseScl > T_RISE_MIN_VALID && tRiseScl < T_RISE_MAX_VALID)) {
    drawTestResult(lineNumber, true);
    printf("T_RISE passed\n");
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "T_RISE failed");
  }
  HAL::tRiseEnable(0);

  /* FAULT INJ. ======================================= */
  bool faultInjFailed = false;
  lineNumber++;
  drawTestName(lineNumber, "FAULT INJ.");
  printf("Test FAULT INJ.\n");
  HAL::tRiseEnable(1);
  HAL::delay(10);
  float tRiseSda_0pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl_0pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda_0pF = %.2f ns", tRiseSda_0pF); // 87.5ns @ 1k
  ESP_LOGE(TAG, "tRiseScl_0pF = %.2f ns", tRiseScl_0pF); // 700ns @ 10k
  HAL::writeIOExp(0x01); // 47pF
  HAL::delay(10);
  float tRiseSda_47pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl_47pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda_47pF = %.2f ns", tRiseSda_47pF); // 175ns @ 1k
  ESP_LOGE(TAG, "tRiseScl_47pF = %.2f ns", tRiseScl_47pF); // 1137.5ns @ 10k
  if (tRiseSda_47pF < tRiseSda_0pF+200 || tRiseScl_47pF < tRiseScl_0pF+200) {
    faultInjFailed = true;
    ESP_LOGE(TAG, "FAULT INJ. 47pF failed");
  }
  HAL::writeIOExp(0x02); // 100pF
  HAL::delay(10);
  float tRiseSda_100pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl_100pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda_100pF = %.2f ns", tRiseSda_100pF); // 175ns @ 1k
  ESP_LOGE(TAG, "tRiseScl_100pF = %.2f ns", tRiseScl_100pF); // 1487.5ns @ 10k
  if (tRiseSda_100pF < tRiseSda_47pF+200 || tRiseScl_100pF < tRiseScl_47pF+200) {
    faultInjFailed = true;
    ESP_LOGE(TAG, "FAULT INJ. 100pF failed");
  }
  HAL::writeIOExp(0x04); // 470pF
  HAL::delay(10);
  float tRiseSda_470pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl_470pF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda_470pF = %.2f ns", tRiseSda_470pF); // 350ns @ 1k
  ESP_LOGE(TAG, "tRiseScl_470pF = %.2f ns", tRiseScl_470pF); // 4112.5ns @ 10k
  if (tRiseSda_470pF < tRiseSda_100pF+2000 || tRiseScl_470pF < tRiseScl_100pF+2000) {
    faultInjFailed = true;
    ESP_LOGE(TAG, "FAULT INJ. 470pF failed");
  }
  HAL::writeIOExp(0x08); // 1nF
  HAL::delay(10);
  float tRiseSda_1nF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SDA);
  float tRiseScl_1nF = HAL::measureGPIORiseTime((gpio_num_t)GPIO_T_RISE_SCL);
  ESP_LOGE(TAG, "tRiseSda_1nF = %.2f ns", tRiseSda_1nF); // 700ns @ 1k
  ESP_LOGE(TAG, "tRiseScl_1nF = %.2f ns", tRiseScl_1nF); // 7962.5ns @ 10k
  if (tRiseSda_1nF < tRiseSda_470pF+3000 || tRiseScl_1nF < tRiseScl_470pF+3000) {
    faultInjFailed = true;
    ESP_LOGE(TAG, "FAULT INJ. 1nF failed");
  }
  if (!faultInjFailed) {
    drawTestResult(lineNumber, true);
    printf("FAULT INJ. passed\n");
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "FAULT INJ. failed");
  }
  HAL::writeIOExp(0x00); // 0pF
  HAL::tRiseEnable(0);

  /* I2C scan ======================================= */
  lineNumber++;
  drawTestName(lineNumber, "I2C scan");
  drawTestInfo(lineNumber, "Connect sensor");
  printf("Test I2C scan\n");
  if(drawQuestion("Sensor connected?", true)) {
    uint8_t foundCtr = 0;
    HAL::i2cInit(GPIO_I2C_SDA, GPIO_I2C_SCL, I2C_SPEED_HZ);
    HAL::i2cEnable(1);
    HAL::delay(1);
    printf("Starting I2C scan...\n");
    printf("    00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
    for (uint8_t row = 0; row <= 0x70; row += 16) {
      printf("%02X: ", row);
      for (uint8_t col = 0; col < 16; col++) {
        uint8_t addr = row + col;
        if (addr < 0x03 || addr > 0x77) {
          printf("   "); // reserved addresses
          continue;
        } else {
          if (i2c_probe(addr) == ESP_OK) {
            printf("%02X ", addr);
            foundCtr++;
          } else {
            printf("-- ");
          }
        }
      }
      printf("\n");
    }
    printf("I2C scan finished!\n");
    HAL::i2cEnable(0);
    if (foundCtr > 0) {
      drawTestResult(lineNumber, true);
      printf("I2C scan passed\n");
    } else {
      drawTestResult(lineNumber, false);
      errorFlag |= 1;
      ESP_LOGE(TAG, "I2C scan failed");
    }
  } else {
    drawTestResult(lineNumber, false);
    errorFlag |= 1;
    ESP_LOGE(TAG, "I2C scan failed");
  }

  /* Show Test Results ====================================== */
  lineNumber++;
  drawTestName(lineNumber, "Test Results =>");
  if(errorFlag != 0) {
    // Test failed
    drawTestResult(lineNumber, false);
  } else {
    // Test passed
    drawTestResult(lineNumber, true);
    Memory::storeHwTestPassed(true);
  }
  drawTestName(lineNumber+2, "Press any button to continue");
  while(!HAL::isAnyButtonPressed()) {
    HAL::delay(50);
  }
}

/* Private functions */
static void testButton(uint8_t buttonNumberToTest, const char *buttonName, uint8_t testLineNumber) {
  // Button number -> Up = 00001 / Middle = 00010 / Down = 00100
  int ii = 0;
  while((((uint8_t) HAL::readBtnUp()) + ((uint8_t) HAL::readBtnMiddle()) * 2 + ((uint8_t) HAL::readBtnDown()) * 4) != buttonNumberToTest) {
    char str[20] = "Press ";
    strcat(str, buttonName);
    switch(ii) {
      case 0: strcat(str, "."); drawTestInfo(testLineNumber, str); break;
      case 10: strcat(str, ".."); drawTestInfo(testLineNumber, str); break;
      case 20: strcat(str, "..."); drawTestInfo(testLineNumber, str); break;
    }
    HAL::delay(50);
    if(ii < 30){ii++;}else{ii = 0;}
  }
}

static void drawHeadline(void) {
  const uint16_t TEXT_HEIGHT = 16;
  const uint16_t TEXT_OFFSET_X = X_TAB1;
  const uint16_t TEXT_OFFSET_Y = Y_TAB1;
  HAL::tft.stroke(COLOR_WHITE);
  HAL::tft.textFont(TFT::FONT_ROBOTO_16);
  HAL::tft.drawText("Hardware Test", TEXT_OFFSET_X, TEXT_OFFSET_Y);
  HAL::tft.drawLine(X_TAB1, TEXT_HEIGHT + Y_TAB1 + 5, X_TAB3, TEXT_HEIGHT + Y_TAB1 + 5);
  HAL::tft.update();
}

static void drawTestName(uint8_t lineNumber, const char *text) {
  const uint16_t TEXT_HEIGHT = 16;
  const uint16_t TEXT_OFFSET_X = X_TAB1;
  const uint16_t TEXT_OFFSET_Y = lineNumber * TEXT_HEIGHT + Y_TAB2;
  HAL::tft.stroke(COLOR_WHITE);
  HAL::tft.textFont(TFT::FONT_ROBOTO_16);
  HAL::tft.drawText(text, TEXT_OFFSET_X, TEXT_OFFSET_Y);
  HAL::tft.update();
}

static void drawTestResult(uint8_t lineNumber, bool testPassed) {
  const uint16_t TEXT_HEIGHT = 16;
  const uint16_t TEXT_OFFSET_X = X_TAB2;
  const uint16_t TEXT_OFFSET_Y = lineNumber * TEXT_HEIGHT + Y_TAB2;
  HAL::tft.stroke(COLOR_BLACK);
  HAL::tft.fill(COLOR_BLACK);
  HAL::tft.drawRectangle(TEXT_OFFSET_X, TEXT_OFFSET_Y, X_END, TEXT_OFFSET_Y + TEXT_HEIGHT);
  HAL::tft.noFill();
  if(testPassed) {
    HAL::tft.stroke(COLOR_TEST_GREEN);
    HAL::tft.textFont(TFT::FONT_ROBOTO_16);
    HAL::tft.drawText("PASSED", TEXT_OFFSET_X, TEXT_OFFSET_Y);
  } else {
    HAL::tft.stroke(COLOR_TEST_RED);
    HAL::tft.textFont(TFT::FONT_ROBOTO_16);
    HAL::tft.drawText("FAILED", TEXT_OFFSET_X, TEXT_OFFSET_Y);
  }
  HAL::tft.update();
}

static void drawTestInfo(uint8_t lineNumber, const char *text) {
  const uint16_t TEXT_HEIGHT = 16;
  const uint16_t TEXT_OFFSET_X = X_TAB2;
  const uint16_t TEXT_OFFSET_Y = lineNumber * TEXT_HEIGHT + Y_TAB2;
  HAL::tft.stroke(COLOR_BLACK);
  HAL::tft.fill(COLOR_BLACK);
  HAL::tft.drawRectangle(TEXT_OFFSET_X, TEXT_OFFSET_Y, X_END, TEXT_OFFSET_Y + TEXT_HEIGHT);
  HAL::tft.noFill();
  HAL::tft.stroke(COLOR_TEST_YELLOW);
  HAL::tft.textFont(TFT::FONT_ROBOTO_16);
  HAL::tft.drawText(text, TEXT_OFFSET_X, TEXT_OFFSET_Y);
  HAL::tft.update();
}

static bool drawQuestion(const char *text, bool preselection) {
  const uint16_t TEXT_HEIGHT = 16;
  const uint16_t TEXT_OFFSET_X = X_TAB1;
  const uint16_t TEXT_OFFSET_Y = Y_TAB3;
  bool answer = preselection;
  /* Text and answers */
  HAL::tft.stroke(COLOR_WHITE);
  HAL::tft.textFont(TFT::FONT_ROBOTO_16);
  HAL::tft.drawText(text, TEXT_OFFSET_X, TEXT_OFFSET_Y);
  HAL::tft.stroke(COLOR_TEST_GREEN);
  HAL::tft.drawText("YES", X_TAB1, TEXT_OFFSET_Y + TEXT_HEIGHT + 10);
  HAL::tft.stroke(COLOR_TEST_RED);
  HAL::tft.drawText("NO", X_TAB2, TEXT_OFFSET_Y + TEXT_HEIGHT + 10);
  bool actuelButtonStatus = false;
  bool lastButtonStatus = false;
  while(!HAL::readBtnMiddle()) {
    /* Change answer */
    lastButtonStatus = actuelButtonStatus;
    actuelButtonStatus = HAL::readBtnRight() or HAL::readBtnLeft();
    if(actuelButtonStatus && !lastButtonStatus) {
      answer = !answer;
    }
    HAL::tft.stroke(COLOR_BLACK);
    HAL::tft.drawLine(X_TAB1, TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12, X_TAB2 + HAL::tft.textWidth("NO"), TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12);
    /* Show Answer */
    if(answer) {
      HAL::tft.stroke(COLOR_TEST_GREEN);
      HAL::tft.drawLine(X_TAB1, TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12, X_TAB1 + HAL::tft.textWidth("YES"), TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12);
    } else {
      HAL::tft.stroke(COLOR_TEST_RED);
      HAL::tft.drawLine(X_TAB2, TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12, X_TAB2 + HAL::tft.textWidth("NO"), TEXT_OFFSET_Y + 2 * TEXT_HEIGHT + 12);
    }
    HAL::delay(50);
    HAL::tft.update();
  }
  while(HAL::readBtnMiddle()) HAL::delay(50);
  HAL::tft.stroke(COLOR_BLACK);
  HAL::tft.fill(COLOR_BLACK);
  HAL::tft.drawRectangle(TEXT_OFFSET_X, TEXT_OFFSET_Y, X_END, TEXT_OFFSET_Y + 2*TEXT_HEIGHT);
  HAL::tft.noFill();
  return answer;
}
