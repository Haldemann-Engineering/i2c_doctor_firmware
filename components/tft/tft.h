/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _LIB_TFT_H_
#define _LIB_TFT_H_

/* ------------------------------ Global imports ---------------------------- */
#include <stdbool.h>
#include <stdint.h>
#include <cstring>
#include <cstdio>
#include <vector>

#include "lv_font/lv_fonts.h"

extern uint16_t displayBuffer[]; //[TFT::WIDTH * TFT::HEIGHT] = {0x00};
extern uint16_t *offsetBuffer;  //[TFT::WIDTH * TFT::HEIGHT] = {0x00};

/* -------------------------------- Typedefs -------------------------------- */
typedef struct {
  void (*writeBytes)(uint8_t *, uint32_t);
  void (*setCsPin)(bool);
  void (*setDcPin)(bool);
  void (*setResetPin)(bool);
  void (*setBacklightPin)(bool);
  void (*delay)(uint32_t);
} tftHalConfig_t;

#define color(r,g,b) (((r & 0xf8)<<8) + ((g & 0xfc)<<3) + (b>>3))

#define COLOR_BLACK color(0,0,0)
#define COLOR_RED color(255,0,0)
#define COLOR_GREEN color(0,255,0)
#define COLOR_BLUE color(0,0,255)
#define COLOR_YELLOW color(255,255,0)
#define COLOR_MAGENTA color(255,0,255)
#define COLOR_CYAN color(0,255,255)
#define COLOR_ORANGE color(255,127,0)
#define COLOR_PINK color(255,0,127)
#define COLOR_VIOLETT color(127,0,255)
#define COLOR_WHITE color(255,255,255)

#define MAX_DRAW_CONFIG_ARRAY_SIZE 10

constexpr float PI = 3.14159265358979323846;
constexpr float PI_DIV_2 = 0.5*PI;
constexpr float TWO_PI = 2.0*PI;

/* ---------------------------- Class declaration --------------------------- */
/**
 * TFT SPI display:
 * Size: 1.3inch
 * Resolution: 240x240
 * Color: RGB
 */
class TFT {

public:
  /* Constructors / Destructors */
  TFT(tftHalConfig_t config);
  ~TFT();

  /* Operator overloading */

  /* Public constants (static) */
  static constexpr uint16_t WIDTH = 240;
  static constexpr uint16_t HEIGHT = 240;

  /* Public typedefs */
  typedef struct {
    uint16_t strokeColor;
    bool filled;
    bool stroked;
    uint16_t fillColor;
    float scale;
    int16_t originX;
    int16_t originY;
    float radians;
    lv_font_t *fontPtr;
    int16_t leading;
    uint8_t strokeWeight;
    int16_t clippingX0;
    int16_t clippingY0;
    int16_t clippingX1;
    int16_t clippingY1;
  } draw_config_t;

  typedef enum : uint8_t {
    FONT_ROBOTO_8,
    FONT_ROBOTO_16,
    FONT_ROBOTO_24,
    FONT_ROBOTO_32,
    FONT_ROBOTO_48,
    FONT_ROBOTO_64,
    FONT_ROBOTO_BOLD_16,
    FONT_ROBOTO_BOLD_24,
    FONT_ROBOTO_BOLD_32,
    FONT_ROBOTO_BOLD_48,
    FONT_ROBOTO_BOLD_64,
    FONT_NOTO_SANS_MEDIUM_8,
    FONT_NOTO_SANS_MEDIUM_16,
    FONT_NOTO_SANS_MEDIUM_24,
    FONT_NOTO_SANS_MEDIUM_32,
    FONT_NOTO_SANS_MEDIUM_64,
    FONT_NOTO_SANS_BOLD_8,
    FONT_NOTO_SANS_BOLD_16,
    FONT_NOTO_SANS_BOLD_24,
    FONT_NOTO_SANS_BOLD_32,
    FONT_NOTO_SANS_BOLD_64,
  } font_t;

  typedef enum : uint16_t {
    ROTATION_0 = 0,
    ROTATION_90 = 90,
    ROTATION_180 = 180,
    ROTATION_270 = 270,
  } rotation_t;

  /* Public class functions (static) */

  /* Public member functions */
  void init(rotation_t defaultRotation = ROTATION_0);
  void deInit();
  void resetSettings();

  void update();
  void fillScreen(uint16_t);
  void clear();
  void clear(int16_t x, int16_t y, int16_t l, int16_t h);
  uint16_t *getBuffer();
  void copyBuffer();
  void pasteBuffer();
  void moveScreenUp(uint16_t yOffset);

  inline void setPixel(int16_t x, int16_t y, uint16_t color) {
    if (x < drawConfig.clippingX0 || y < drawConfig.clippingY0 || x > drawConfig.clippingX1 || y > drawConfig.clippingY1) return;
    displayBuffer[y * TFT::WIDTH + x] = (color)<<8 | (color)>>8;
  }
  inline void setPixel(int16_t x, int16_t y) {
    this->setPixel(x, y, drawConfig.strokeColor);
  }

  /* graphics operation */
  int8_t sgn(int16_t value);

  void strokeWeight(uint8_t w);
  void stroke(uint16_t color);
  void stroke(uint8_t r, uint8_t g, uint8_t b);
  void noStroke();
  uint16_t strokeColor();
  void fill(uint16_t color);
  void fill(uint8_t r, uint8_t g, uint8_t b);
  void noFill();
  uint16_t fillColor();

  void push(bool resetToOrigin = false);
  void pop();
  void translate(int16_t x, int16_t y);
  void scale(float scale);
  void rotate(float rad);
  void clipRectangle(int16_t x, int16_t y, uint16_t w, uint16_t h);
  void noClipping();

  void drawPixel(int16_t x0, int16_t y0);

  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1);
  void drawNonScaledLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
  void drawHorizontalNonScaledLine(int16_t x0, int16_t x1, int16_t y, uint16_t color);
  void drawVerticalNonScaledLine(int16_t x, int16_t y0, int16_t y1, uint16_t color);
  void drawRectangle(int16_t x, int16_t y, int16_t l, int16_t h);
  void drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, bool noTransformation=false);
  void drawQuadrangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2,  int16_t x3, int16_t y3);
  void drawFlatTri(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2);
  void drawCircle(int16_t x0, int16_t y0, uint8_t r, bool scaleRadius = true);
  void drawNonScaledCircle(int16_t x0, int16_t y0, uint8_t r, uint16_t strokeColor, uint16_t fillColor);
  void drawEllipse(int16_t x0, int16_t y0, uint8_t rx, uint8_t ry);
  void drawArc(int16_t x0, int16_t y0, uint8_t r, float start, float angle);

  // Go to https://notisrac.github.io/FileToCArray/ and convert image to:
  // Hex (0x00), 1bit line art (1bit/pixel), Little-endian, uint8_t, PROGMEM off
  void drawBitImage(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h);
  void drawBitImageCentered(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h, bool centered = true);

  void drawColorImage(uint16_t *bitmap, int16_t x0, int16_t y0, int16_t w, int16_t h);
  void drawSprite24(uint8_t *bitImage, int16_t x0, int16_t y0, float rotationFactor, int16_t scaleFactor);
  void drawSprite(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h, bool centered);

  void drawText(const char *text, int16_t x, int16_t y, bool centered = false);
  void textFont(font_t font);
  void textFont(lv_font_t *customFont);
  uint16_t textWidth(const char *text);
  void textLeading(int16_t leading);
  lv_font_t* getFontPtr();

  void drawQrCode(char *str, int16_t xPos, int16_t yPos, uint8_t pixelSize, bool invert);

protected:
  /* Protected constants (static) */

  /* Protected class variables (static) */

  /* Protected member variables */

  /* Protected member functions */

private:
  /* Private Constructors */

  /* Private constants (static) */

  /* Private class variables (static) */

  /* Private member variables */
  tftHalConfig_t hal;

  draw_config_t defaultDrawConfig = {
    .strokeColor = COLOR_WHITE,
    .filled = false,
    .stroked = true,
    .fillColor = 0,
    .scale = 1.0f,
    .originX = 0,
    .originY = 0,
    .radians = 0,
    .fontPtr = &Roboto_Regular_32,
    .leading = 0,
    .strokeWeight = 1,
    .clippingX0 = 0,
    .clippingY0 = 0,
    .clippingX1 = WIDTH-1,
    .clippingY1 = HEIGHT-1
  };
  draw_config_t drawConfig = defaultDrawConfig;

  draw_config_t *draw_config_array = nullptr;
  uint8_t draw_config_stack_index = 0;
  float defaultRadians = 0;
  int16_t defaultOffsetX = 0;
  int16_t defaultOffsetY = 0;

  /* Private class functions (static) */

  /* Private member functions */
  void sendComand(uint8_t cmd);
  void sendAddress(uint16_t addr1, uint16_t addr2);
  void sendData(uint8_t data);
  void sendData(uint8_t *data, uint32_t size);

  void drawChar(char asciiChar, char nextAsciiChar, lv_font_t *fontPtr, int16_t x, int16_t y, bool centered = false);
  void drawString(const char *textPtr, int16_t x, int16_t y, bool centered = false);
  uint8_t utf8CharToExtendendAsciiByte(uint8_t ascii);
  char *strdupUtf8StringToExtendedAsciiString(const char* str);

  inline void transform(int16_t *x, int16_t *y);

  bool compareFloats(float f1, float f2, float epsilon = 0.01);

};

#endif /* _LIB_TFT_H_ */
