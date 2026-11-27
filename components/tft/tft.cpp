/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* --------------------------------- Imports -------------------------------- */

/* Library */
#include "tft.h"
#include "macros.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>

/* --------------------------- Private Constants ---------------------------- */

uint16_t displayBuffer[TFT::WIDTH * TFT::HEIGHT] = {0x00};
uint16_t *offsetBuffer = nullptr;

/* ----------------------- Constructors / Destructors ----------------------- */

/**
 * TFT constructor
 *
 * \param  config    tftConfig_t Struct filled with the function pointers
 */
TFT::TFT(tftHalConfig_t config) {
  this->hal = config;
}

/**
 * TFT destructor
 */
TFT::~TFT() {
  this->deInit();
}

/* -------------------------- Operator overloading -------------------------- */

/* -------------------------- Public class Functions ------------------------ */

/* ------------------------- Public member Functions ------------------------ */

void TFT::init(rotation_t defaultRotation) {
  /* handle default rotation */
  switch (defaultRotation) {
    case TFT::ROTATION_0: {
      this->defaultRadians = 0;
      this->defaultOffsetX = 0;
      this->defaultOffsetY = 0;
    } break;
    case TFT::ROTATION_90: {
      this->defaultRadians = PI_DIV_2;
      this->defaultOffsetX = TFT::HEIGHT-1;
      this->defaultOffsetY = 0;
    } break;
    case TFT::ROTATION_180: {
      this->defaultRadians = PI;
      this->defaultOffsetX = TFT::WIDTH-1;
      this->defaultOffsetY = TFT::HEIGHT-1;
    } break;
    case TFT::ROTATION_270: {
      this->defaultRadians = -PI_DIV_2;
      this->defaultOffsetX = 0;
      this->defaultOffsetY = TFT::WIDTH-1;
    } break;
  }
  defaultDrawConfig.radians = this->defaultRadians;
  drawConfig.radians = this->defaultRadians;

  /* allocate memory */
  //if (displayBuffer == nullptr) displayBuffer = (uint16_t*)(malloc(TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t)));
  if (this->draw_config_array == nullptr) {
    this->draw_config_array = (draw_config_t*)(malloc(MAX_DRAW_CONFIG_ARRAY_SIZE * sizeof(draw_config_t)));
    assert(this->draw_config_array != nullptr);
  }
  this->draw_config_stack_index = 0;
  
  // this->hal.setResetPin(0);
  // this->hal.delay(10);
  // this->hal.setResetPin(1);
  // this->hal.delay(10);

  /* setup TFT */
  // this->sendComand(0x01); // POWER SETTING
  // this->sendData(0x03);
  this->sendComand(0x01);  //Software Reset
  this->hal.delay(15); // this->hal.delay(150);

  this->sendComand(0x11);  //Sleep Out
  this->hal.delay(25); // this->hal.delay(255);

  this->sendComand(0x3A);  //Interface Pixel Format
  this->sendData(0x55);
  this->hal.delay(1); // this->hal.delay(10);

  this->sendComand(0x36);  //Memory Data Access Control
  this->sendData(0x00); // 0°
  // /* TODO: handle default rotation via hardware */
  // switch (defaultRotation) {
  //   case TFT::ROTATION_0: {
  //     this->sendData(0x00); // 0°
  //     this->defaultOffsetX = 0;
  //     this->defaultOffsetY = 0;
  //   } break;
  //   case TFT::ROTATION_90: {
  //     this->sendData(0x60); // 90° (clock wise)
  //     this->defaultOffsetX = 0;
  //     this->defaultOffsetY = 0;
  //   } break;
  //   case TFT::ROTATION_180: { // not working correctly -> 80 pixel offset
  //     // this->sendData(0xC0); // 180°
  //     // this->defaultOffsetX = 0;
  //     // this->defaultOffsetY = 80;
  //     // this->sendComand(0x37);
  //     // this->sendData(0x00);
  //     // this->sendData(0x50);
  //   } break;
  //   case TFT::ROTATION_270: { // not working correctly -> 80 pixel offset
  //     // this->sendData(0xA0); // 90° (counter clock wise)
  //     // this->defaultOffsetX = 80;
  //     // this->defaultOffsetY = 0;
  //     // this->sendComand(0x37);
  //     // this->sendData(0x00);
  //     // this->sendData(0x50);
  //   } break;
  // }

  this->sendComand(0x2A);  //Column Address Set
  this->sendData(0x00);
  this->sendData(0x00);
  this->sendData(0x00);
  this->sendData(0xF0);

  this->sendComand(0x2B);  //Row Address Set
  this->sendData(0x00);
  this->sendData(0x00);
  this->sendData(0x00);
  this->sendData(0xF0);

  this->sendComand(0x21);  //Display Inversion On
  this->hal.delay(1); // this->hal.delay(10);

  this->sendComand(0x13);  //Normal Display Mode On
  this->hal.delay(1); // this->hal.delay(10);

  this->sendComand(0x29);  //Display ON
  this->hal.delay(25); // this->hal.delay(255);

  this->clear();
  this->update();

  this->hal.delay(50);  // wait a little to prevent showing the previous image
  this->hal.setBacklightPin(1);
}

void TFT::deInit() {
  if (draw_config_array != nullptr) {
    free(draw_config_array);
    draw_config_array = nullptr;
  }
  if (offsetBuffer != nullptr) {
    free(offsetBuffer);
    offsetBuffer = nullptr;
  }
}

void TFT::resetSettings() {
  memcpy(&drawConfig, &defaultDrawConfig, sizeof(drawConfig));
  this->draw_config_stack_index = 0;
}

void TFT::update() {
  /* Reset the CS pin */
  CS_L;

  /* set column(x) address */
  DC_C; tft_Write_8(0x2A);
  DC_D; tft_Write_32C(0, TFT::WIDTH-1);

  /* set page(y) address */
  DC_C; tft_Write_8(0x2B);
  DC_D; tft_Write_32C(0, TFT::HEIGHT-1);

  /* set pixel data */
  DC_C; tft_Write_8(0x2C);
  DC_D; this->hal.writeBytes((uint8_t*)displayBuffer, TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t));

  /* Set the CS pin */
  CS_H;
}

void TFT::fillScreen(uint16_t color) {
  for (uint32_t i = 0; i < TFT::WIDTH * TFT::HEIGHT; i++) {
    displayBuffer[i] = (color)<<8 | (color)>>8;
  }
}

void TFT::clear() {
  memset(displayBuffer, 0, TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t));
}

void TFT::clear(int16_t x, int16_t y, int16_t l, int16_t h) {
  this->push();
  this->fill(0, 0, 0);
  this->noStroke();
  this->drawRectangle(x, y, l, h);
  this->pop();
}

uint16_t *TFT::getBuffer() {
  return displayBuffer;
}

void TFT::copyBuffer() {
  if (offsetBuffer == nullptr) offsetBuffer = (uint16_t*)(malloc(TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t)));
  memcpy(offsetBuffer, displayBuffer, TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t));
}

void TFT::pasteBuffer() {
   if (offsetBuffer != nullptr) memcpy(displayBuffer, offsetBuffer, TFT::WIDTH * TFT::HEIGHT * sizeof(uint16_t));
}

void TFT::moveScreenUp(uint16_t yOffset) {
  uint32_t pixelToMove = TFT::WIDTH * (TFT::HEIGHT - yOffset);
  uint32_t pixelToClear = TFT::WIDTH * yOffset;
  memmove(displayBuffer, &displayBuffer[pixelToClear], pixelToMove * sizeof(uint16_t));
  memset(&displayBuffer[pixelToMove], 0, pixelToClear * sizeof(uint16_t));
}

// graphics operation ----------------------------------------------------------

int8_t TFT::sgn(int16_t value) {
  if (value > 0) return 1;
  if (value < 0) return -1;
  return 0;
}

void TFT::strokeWeight(uint8_t w) {
  // clamp value
  drawConfig.strokeWeight = std::min((uint8_t) 10, std::max((uint8_t) 1, w));
}

void TFT::stroke(uint16_t color) {
  drawConfig.stroked = true;
  drawConfig.strokeColor = color;
}

void TFT::stroke(uint8_t r, uint8_t g, uint8_t b) {
  this->stroke(color(r,g,b));
}

void TFT::noStroke() {
  drawConfig.stroked = false;
}

uint16_t TFT::strokeColor() {
  return drawConfig.strokeColor;
}

void TFT::fill(uint16_t color) {
  drawConfig.filled = true;
  drawConfig.fillColor = color;
}

void TFT::fill(uint8_t r, uint8_t g, uint8_t b) {
  this->fill(color(r,g,b));
}

void TFT::noFill() {
  drawConfig.filled = false;
}

uint16_t TFT::fillColor() {
  return drawConfig.fillColor;
}

void TFT::push(bool resetToOrigin) {
  if (this->draw_config_stack_index < MAX_DRAW_CONFIG_ARRAY_SIZE) {
    memcpy(&(this->draw_config_array[this->draw_config_stack_index]), &drawConfig, sizeof(drawConfig));
    if (resetToOrigin) {
      memcpy(&drawConfig, &defaultDrawConfig, sizeof(drawConfig));
    }
    this->draw_config_stack_index++;
  }
}

void TFT::pop() {
  if (this->draw_config_stack_index > 0) {
    memcpy(&drawConfig, &(this->draw_config_array[--this->draw_config_stack_index]), sizeof(drawConfig));
  }
}

void TFT::translate(int16_t x, int16_t y) {
  /* handleRotation */
  if (drawConfig.radians != 0 && !compareFloats(drawConfig.radians, TWO_PI)) {
    if (compareFloats(drawConfig.radians, PI_DIV_2) || compareFloats(drawConfig.radians, -3*PI_DIV_2)) {
      int16_t x_ = x;
      x = -y;
      y = x_;
    } else if (compareFloats(drawConfig.radians, PI) || compareFloats(drawConfig.radians, -PI)) {
      x = -x;
      y = -y;
    } else if (compareFloats(drawConfig.radians, 3*PI_DIV_2) || compareFloats(drawConfig.radians, -PI_DIV_2)) {
      int16_t x_ = x;
      x = y;
      y = -x_;
    } else {
      float x_ = (float)(x);
      float y_ = (float)(y);
      x = round(x_ * cos(drawConfig.radians) - y_ * sin(drawConfig.radians));
      y = round(x_ * sin(drawConfig.radians) + y_ * cos(drawConfig.radians));
    }
  }
  /* translate */
  drawConfig.originX += x;
  drawConfig.originY += y;
}

void TFT::scale(float scale) {
  drawConfig.scale *= scale;
}

void TFT::rotate(float rad) {
  drawConfig.radians += rad;
  while(drawConfig.radians >= TWO_PI) drawConfig.radians -= TWO_PI;
  while(drawConfig.radians <= -TWO_PI) drawConfig.radians += TWO_PI;
}

void TFT::clipRectangle(int16_t x, int16_t y, uint16_t w, uint16_t h) {
  int16_t x0 = x;
  int16_t y0 = y;
  int16_t x1 = x+w-1;
  int16_t y1 = y+h-1;
  transform(&x0,&y0);
  transform(&x1,&y1);
  // order variables
  if (x0 > x1) std::swap(x0, x1);
  if (y0 > y1) std::swap(y0, y1);
  // limit variables
  if(x0 >= TFT::WIDTH) x0 = TFT::WIDTH-1;
  else if(x0 < 0) x0 = 0;
  if(y0 >= TFT::HEIGHT) y0 = TFT::HEIGHT-1;
  else if(y0 < 0) y0 = 0;
  if(x1 >= TFT::WIDTH) x1 = TFT::WIDTH-1;
  else if(x1 < 0) x1 = 0;
  if(y1 >= TFT::HEIGHT) y1 = TFT::HEIGHT-1;
  else if(y1 < 0) y1 = 0;
  // assign variables
  drawConfig.clippingX0 = x0;
  drawConfig.clippingY0 = y0;
  drawConfig.clippingX1 = x1;
  drawConfig.clippingY1 = y1;
}

void TFT::noClipping() {
  this->clipRectangle(0, 0, TFT::WIDTH, TFT::HEIGHT);
}

void TFT::drawPixel(int16_t x0, int16_t y0) {
  transform(&x0,&y0);
  setPixel(x0,y0);
}

void TFT::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1) {
  transform(&x0,&y0);
  transform(&x1,&y1);
  this->drawNonScaledLine(x0, y0, x1, y1, drawConfig.strokeColor);
}

void TFT::drawHorizontalNonScaledLine(int16_t x0, int16_t x1, int16_t y, uint16_t color) {
  int16_t dx = x1 - x0;
  int16_t dx_abs = abs(dx);
  int16_t s_dx = sgn(dx);
  int16_t x = x0;
  for (int16_t i = 0; i <= dx_abs; i++) {
    setPixel(x, y, color);
    x += s_dx;
  }
}

void TFT::drawVerticalNonScaledLine(int16_t x, int16_t y0, int16_t y1, uint16_t color) {
  int16_t dy = y1 - y0;
  int16_t dy_abs = abs(dy);
  int16_t s_dy = sgn(dy);
  int16_t y = y0;
  for (int16_t i = 0; i <= dy_abs; i++) {
    setPixel(x, y, color);
    y += s_dy;
  }
}

void TFT::drawTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, bool noTransformation) {
    if (!noTransformation) {
        transform(&x0, &y0);
        transform(&x1, &y1);
        transform(&x2, &y2);
    }

    if (drawConfig.filled) {
        // sort vertices by y value
        if (y0 > y2) {
            std::swap(y0, y2);
            std::swap(x0, x2);
        }
        if (y0 > y1) {
            std::swap(y0, y1);
            std::swap(x0, x1);
        }
        if (y1 > y2) {
            std::swap(y1, y2);
            std::swap(x1, x2);
        }

        // Check for trivial cases
        if (y1 == y2) {
            drawFlatTri(x0, y0, x1, y1, x2);
        } else if (y0 == y1) {
            drawFlatTri(x2, y2, x1, y1, x0);
        } else {
            int16_t x3 = (int) (x0 + ((float) (y1 - y0) / (float) (y2 - y0)) * (x2 - x0));

            drawFlatTri(x0, y0, x1, y1, x3);
            drawFlatTri(x2, y2, x1, y1, x3);
            // this line covers rounding errors from x3
            uint8_t tmp = drawConfig.strokeWeight;
            drawConfig.strokeWeight = 1;
            drawNonScaledLine(x0, y0, x2, y2, drawConfig.fillColor);
            drawConfig.strokeWeight = tmp;
        }
    }
    if (drawConfig.stroked) {
        drawNonScaledLine(x0, y0, x1, y1, drawConfig.strokeColor);
        drawNonScaledLine(x0, y0, x2, y2, drawConfig.strokeColor);
        drawNonScaledLine(x1, y1, x2, y2, drawConfig.strokeColor);
    }
}

void TFT::drawFlatTri(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2) {
    // fills between the two lines from (x0, y0) to (x1, y1) and from (x0, y0) to (x2, y1)
    // leading to a flat bottom/top triangle
    int16_t l_dx = x1 - x0, r_dx = x2 - x0;
    int16_t dy = y1 - y0;
    int16_t l_dx_abs = abs(l_dx), r_dx_abs = abs(r_dx);
    int16_t dy_abs = abs(dy);
    int16_t l_s_dx = sgn(l_dx), r_s_dx = sgn(r_dx);
    int16_t s_dy = sgn(dy);
    int16_t l_x, r_x;
    l_x = r_x = dy_abs >> 1;
    int16_t l_y = l_dx_abs >> 1, r_y = r_dx_abs >> 1;
    int16_t l_px, r_px;
    l_px = r_px = x0;
    int16_t py, l_py, r_py;
    py = l_py = r_py = y0;

    while (py != y1) {
        // draw horizontal line from left to right line
        drawHorizontalNonScaledLine(l_px, r_px, py, drawConfig.fillColor);

        // step y towards target value
        py += s_dy;

        // step left line until y value changes
        if (l_dx_abs >= dy_abs) {
            // the line is more horizontal than vertical
            while (l_py != py) {
                l_y += dy_abs;
                if (l_y >= l_dx_abs) {
                    l_y -= l_dx_abs;
                    l_py += s_dy;
                }
                l_px += l_s_dx;
                setPixel(l_px, l_py, drawConfig.fillColor);
            }
        } else {
            l_x += l_dx_abs;
            if (l_x >= dy_abs) {
                l_x -= dy_abs;
                l_px += l_s_dx;
            }
            l_py += s_dy;
            setPixel(l_px, l_py, drawConfig.fillColor);
        }

        // step right line until y value changes
        if (r_dx_abs >= dy_abs) {
            // the line is more horizontal than vertical
            while (r_py != py) {
                r_y += dy_abs;
                if (r_y >= r_dx_abs) {
                    r_y -= r_dx_abs;
                    r_py += s_dy;
                }
                r_px += r_s_dx;
                setPixel(r_px, r_py, drawConfig.fillColor);
            }
        } else {
            r_x += r_dx_abs;
            if (r_x >= dy_abs) {
                r_x -= dy_abs;
                r_px += r_s_dx;
            }
            r_py += s_dy;
            setPixel(r_px, r_py, drawConfig.fillColor);
        }
    }
    drawHorizontalNonScaledLine(l_px, r_px, py, drawConfig.fillColor);
}

void TFT::drawNonScaledLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    int16_t dx = x1 - x0;
    int16_t dy = y1 - y0;
    int16_t dx_abs = abs(dx);
    int16_t dy_abs = abs(dy);
    int16_t s_dx = sgn(dx);
    int16_t s_dy = sgn(dy);
    int16_t x = dy_abs >> 1;
    int16_t y = dx_abs >> 1;
    int16_t px = x0;
    int16_t py = y0;

    int16_t w = drawConfig.strokeWeight;
    int16_t w_n = 0;
    int16_t w_p = 0;

    // caps
    if (w > 1) {
        bool fill_tmp = drawConfig.filled;
        bool stroke_tmp = drawConfig.stroked;
        drawConfig.filled = true;
        drawConfig.stroked = false;
        drawNonScaledCircle(x0, y0, w / 2, drawConfig.strokeColor, drawConfig.strokeColor);
        drawNonScaledCircle(x1, y1, w / 2, drawConfig.strokeColor, drawConfig.strokeColor);
        drawConfig.filled = fill_tmp;
        drawConfig.stroked = stroke_tmp;
    }

    if (dx_abs >= dy_abs) {
        if (w > 1) {
            // this corrects the width for angled lines
            w = w / cos(atan2(dy_abs, dx_abs));
            w_p = w >> 1;
            w_n = w_p - w;
            drawVerticalNonScaledLine(x0, y0 + w_n, y0 + w_p, color);
        } else {
            setPixel(x0, y0, color);
        }
        // the line is more horizontal than vertical
        int16_t i;
        for (i = 0; i < dx_abs; i++) {
            y += dy_abs;
            if (y >= dx_abs) {
                y -= dx_abs;
                py += s_dy;
            }
            px += s_dx;
            if (w > 1) {
                drawVerticalNonScaledLine(px, py + w_n, py + w_p, color);
            } else {
                setPixel(px, py, color);
            }
        }
    } else {
        if (w > 1) {
            // this corrects the width for angled lines
            w = w / cos(atan2(dx_abs, dy_abs));
            w_p = w >> 1;
            w_n = w_p - w;
            drawHorizontalNonScaledLine(x0 + w_n, x0 + w_p, y0, color);
        } else {
            setPixel(x0, y0, color);
        }
        // the line is more vertical than horizontal
        int16_t i;
        for (i = 0; i < dy_abs; i++) {
            x += dx_abs;
            if (x >= dy_abs) {
                x -= dy_abs;
                px += s_dx;
            }
            py += s_dy;

            if (w > 1) {
                drawHorizontalNonScaledLine(px + w_n, px + w_p, py, color);
            } else {
                setPixel(px, py, color);
            }
        }
    }
}

void TFT::drawQuadrangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2,  int16_t x3, int16_t y3) {
    transform(&x0,&y0);
    transform(&x1,&y1);
    transform(&x2,&y2);
    transform(&x3,&y3);

    bool tmp = drawConfig.stroked;
    drawConfig.stroked = false;
    drawTriangle(x0, y0, x1, y1, x2, y2, true);
    drawTriangle(x0, y0, x2, y2, x3, y3, true);
    drawConfig.stroked = tmp;

    if (drawConfig.stroked) {
        drawNonScaledLine(x0, y0, x1, y1, drawConfig.strokeColor);
        drawNonScaledLine(x1, y1, x2, y2, drawConfig.strokeColor);
        drawNonScaledLine(x2, y2, x3, y3, drawConfig.strokeColor);
        drawNonScaledLine(x3, y3, x0, y0, drawConfig.strokeColor);
    }
}

void TFT::drawRectangle(int16_t x, int16_t y, int16_t l, int16_t h) {
    int16_t x0 = x;
    int16_t y0 = y;
    int16_t x1 = x;
    int16_t y1 = y+h-1;
    int16_t x2 = x+l-1;
    int16_t y2 = y+h-1;
    int16_t x3 = x+l-1;
    int16_t y3 = y;

    transform(&x0,&y0);
    transform(&x1,&y1);
    transform(&x2,&y2);
    transform(&x3,&y3);

    if (drawConfig.radians != 0) {
        bool tmp = drawConfig.stroked;
        drawConfig.stroked = false;
        drawTriangle(x0, y0, x1, y1, x2, y2, true);
        drawTriangle(x0, y0, x2, y2, x3, y3, true);
        drawConfig.stroked = tmp;
    } else {
        if (drawConfig.filled) {
            for (int16_t i = y0; i < y0 + h; i++) {
                drawHorizontalNonScaledLine(x0, x0+l-1, i, drawConfig.fillColor);
            }
        }
    }

    if (drawConfig.stroked) {
        // draw normal rectangle
        drawNonScaledLine(x0, y0, x1, y1, drawConfig.strokeColor);
        drawNonScaledLine(x1, y1, x2, y2, drawConfig.strokeColor);
        drawNonScaledLine(x2, y2, x3, y3, drawConfig.strokeColor);
        drawNonScaledLine(x3, y3, x0, y0, drawConfig.strokeColor);
    }
}

void TFT::drawCircle(int16_t x0, int16_t y0, uint8_t r, bool scaleRadius) {
    transform(&x0, &y0);
    if (scaleRadius) r *= drawConfig.scale;
    drawNonScaledCircle(x0, y0, r, drawConfig.strokeColor, drawConfig.fillColor);
}

void TFT::drawNonScaledCircle(int16_t x0, int16_t y0, uint8_t r, uint16_t strokeColor, uint16_t fillColor) {
    int16_t f = 1 - r;
    int16_t ddF_x = 1;
    int16_t ddF_y = -2 * r;
    int16_t x = 0;
    int16_t y = r;
    if (drawConfig.filled) {
        uint8_t tmp = drawConfig.strokeWeight;
        drawConfig.strokeWeight = 1;
        drawHorizontalNonScaledLine(x0 - r, x0 + r, y0, fillColor);
        drawConfig.strokeWeight = tmp;
    }
    if (drawConfig.stroked) {
        setPixel(x0, y0 + r, strokeColor);
        setPixel(x0, y0 - r, strokeColor);
        setPixel(x0 + r, y0, strokeColor);
        setPixel(x0 - r, y0, strokeColor);
    }
    while (x < y) {
        if (f >= 0) {
            y--;
            ddF_y += 2;
            f += ddF_y;

            if (drawConfig.filled) {
                uint8_t tmp = drawConfig.strokeWeight;
                drawConfig.strokeWeight = 1;
                drawHorizontalNonScaledLine(x0 + x, x0 - x, y0 + y, fillColor);
                drawHorizontalNonScaledLine(x0 + x, x0 - x, y0 - y, fillColor);
                drawConfig.strokeWeight = tmp;
            }
        }
        x++;
        ddF_x += 2;
        f += ddF_x;
        if (drawConfig.filled) {
            uint8_t tmp = drawConfig.strokeWeight;
            drawConfig.strokeWeight = 1;
            drawHorizontalNonScaledLine(x0 + y, x0 - y, y0 + x, fillColor);
            drawHorizontalNonScaledLine(x0 + y, x0 - y, y0 - x, fillColor);
            drawConfig.strokeWeight = tmp;
        }
        if (drawConfig.stroked) {
            setPixel(x0 + x, y0 + y, strokeColor);
            setPixel(x0 - x, y0 + y, strokeColor);
            setPixel(x0 + x, y0 - y, strokeColor);
            setPixel(x0 - x, y0 - y, strokeColor);
            setPixel(x0 + y, y0 + x, strokeColor);
            setPixel(x0 - y, y0 + x, strokeColor);
            setPixel(x0 + y, y0 - x, strokeColor);
            setPixel(x0 - y, y0 - x, strokeColor);
        }
    }
}

void TFT::drawEllipse(int16_t x0, int16_t y0, uint8_t rx, uint8_t ry) {
    transform(&x0,&y0);
    rx *= drawConfig.scale;
    ry *= drawConfig.scale;
    /* swap rx and ry if rotated by 90° or 270° */
    if (drawConfig.radians != 0 && !compareFloats(drawConfig.radians, TWO_PI)) {
      if (compareFloats(drawConfig.radians, PI_DIV_2) || compareFloats(drawConfig.radians, -3*PI_DIV_2) ||
          compareFloats(drawConfig.radians, 3*PI_DIV_2) || compareFloats(drawConfig.radians, -PI_DIV_2)) {
        std::swap(rx, ry);
      }
    }
    uint16_t x, y;
    int32_t xchg, ychg;
    int32_t err;
    int32_t rxrx2;
    int32_t ryry2;
    int32_t stopx, stopy;
    rxrx2 = rx;
    rxrx2 *= rx;
    rxrx2 *= 2;
    ryry2 = ry;
    ryry2 *= ry;
    ryry2 *= 2;
    x = rx;
    y = 0;
    xchg = 1;
    xchg -= rx;
    xchg -= rx;
    xchg *= ry;
    xchg *= ry;
    ychg = rx;
    ychg *= rx;
    err = 0;
    stopx = ryry2;
    stopx *= rx;
    stopy = 0;
    while(stopx >= stopy) {
        if (drawConfig.stroked) {
            setPixel(x0 + x, y0 - y, drawConfig.strokeColor); // upper right
            setPixel(x0 - x, y0 - y, drawConfig.strokeColor); // upper left
            setPixel(x0 + x, y0 + y, drawConfig.strokeColor); // lower right
            setPixel(x0 - x, y0 + y, drawConfig.strokeColor); // lower left
        }
        y++;
        stopy += rxrx2;
        err += ychg;
        ychg += rxrx2;
        if (2*err+xchg > 0) {
            x--;
            stopx -= ryry2;
            err += xchg;
            xchg += ryry2;

            if (drawConfig.filled) {
                uint8_t tmp = drawConfig.strokeWeight;
                drawConfig.strokeWeight = 1;
                drawVerticalNonScaledLine(x0 + x, y0 - y, y0, drawConfig.fillColor);
                drawVerticalNonScaledLine(x0 - x, y0 - y, y0, drawConfig.fillColor);
                drawVerticalNonScaledLine(x0 + x, y0, y0 + y, drawConfig.fillColor);
                drawVerticalNonScaledLine(x0 - x, y0, y0 + y, drawConfig.fillColor);
                drawConfig.strokeWeight = tmp;
            }
        }
    }
    x = 0;
    y = ry;
    xchg = ry;
    xchg *= ry;
    ychg = 1;
    ychg -= ry;
    ychg -= ry;
    ychg *= rx;
    ychg *= rx;
    err = 0;
    stopx = 0;
    stopy = rxrx2;
    stopy *= ry;
    while(stopx <= stopy) {
        if (drawConfig.filled) {
            uint8_t tmp = drawConfig.strokeWeight;
            drawConfig.strokeWeight = 1;
            drawVerticalNonScaledLine(x0 + x, y0 - y, y0, drawConfig.fillColor);
            drawVerticalNonScaledLine(x0 - x, y0 - y, y0, drawConfig.fillColor);
            drawVerticalNonScaledLine(x0 + x, y0, y0 + y, drawConfig.fillColor);
            drawVerticalNonScaledLine(x0 - x, y0, y0 + y, drawConfig.fillColor);
            drawConfig.strokeWeight = tmp;
        }
        if (drawConfig.stroked) {
            setPixel(x0 + x, y0 - y, drawConfig.strokeColor); // upper right
            setPixel(x0 - x, y0 - y, drawConfig.strokeColor); // upper left
            setPixel(x0 + x, y0 + y, drawConfig.strokeColor); // lower right
            setPixel(x0 - x, y0 + y, drawConfig.strokeColor); // lower left
        }
        x++;
        stopx += ryry2;
        err += xchg;
        xchg += ryry2;
        if (2*err+ychg > 0) {
            y--;
            stopy -= rxrx2;
            err += ychg;
            ychg += rxrx2;
        }
    }
}

void TFT::drawArc(int16_t x0, int16_t y0, uint8_t r, float start, float angle) {
    float fraction = angle/(r*0.5);
    float a = start;
    int16_t x1=0,x2=0,y1=0,y2=0;
    //transform(&x0,&y0);
    int16_t x4= 0, y4= 0;
    x4 = x0;
    y4 = y0;
    transform(&x4,&y4);

    for (int i =0 ;i< (r*0.5)+1;i++) {
        if (i == 0) {
            x2 = x0 + (r * cos(a));
            y2 = y0 + (r * sin(a));
            transform(&x2,&y2);
        }
        else {
            x1 = x2;
            y1 = y2;
            x2 = x0 + (r * cos(a));
            y2 = y0 + (r * sin(a));
            transform(&x2,&y2);
            if (drawConfig.filled) {
                bool stroked = drawConfig.stroked;
                drawConfig.stroked = false;
                drawTriangle(x4, y4, x1, y1, x2, y2,true);
                drawConfig.stroked = stroked;
            }
            if (drawConfig.stroked) {
                this->drawNonScaledLine(x1, y1, x2, y2, drawConfig.strokeColor);
            }
        }
        a = a + fraction;
    }
}

void TFT::drawBitImage(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h) {
    drawBitImageCentered(bitImage,x0,y0,w,h,false);
}

void TFT::drawBitImageCentered(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h, bool centered) {
    float scale_div_2 = drawConfig.scale / 2;
    bool filled = drawConfig.filled;
    uint16_t color = drawConfig.fillColor;
    drawConfig.filled = true;
    drawConfig.fillColor = drawConfig.strokeColor;
    for (int16_t y = 0; y < h; y++) {
        for (int16_t x = 0; x < w; x++) {
            if ((bitImage[(x + y * w) / 8] & (0x80 >> (x % 8))) != 0) {
                int16_t xt = x0 + x;
                int16_t yt = y0 + y;
                if (centered) {
                    xt = xt - (w / 2);
                    yt = yt - (h / 2);
                }
                if (drawConfig.scale < 2.0f) {
                    transform(&xt,&yt);
                    setPixel(xt, yt, drawConfig.strokeColor);
                }
                else {
                    drawCircle(xt,yt,scale_div_2, false);
                }
            }
        }
    }
    drawConfig.filled = filled;
    drawConfig.fillColor = color;
}

static const uint16_t colormap8bit[256] = {
  0,2113,10565,16904,23243,27469,31695,33840,38066
  ,42292,46518,50712,54938,59164,63390,65535,53419,50579
  ,65371,26202,33880,48345,63984,49120,8169,2047,63519
  ,31,58254,60399,62641,64884,64918,65142,65238,65494
  ,63415,57208,46840,46908,46911,46781,50715,56827,64986
  ,61210,59065,54871,64723,64979,65139,65491,61332,55126
  ,40598,40699,40703,40508,44410,54618,64825,61112,56919
  ,52660,64495,64847,65039,65455,61298,50963,32340,32441
  ,32447,32219,38105,52376,62583,58998,54773,48434,64300
  ,64716,64940,65452,59247,48881,26097,26200,26239,25946
  ,33815,48119,62421,56884,52626,44207,64105,64553,64841
  ,65417,59212,44719,19855,19991,20031,19674,27510,45878
  ,62228,54739,50448,39948,63878,64422,64742,65414,57129
  ,42636,13645,13782,13791,13433,23253,43668,62034,54673
  ,48302,37770,63683,64291,64643,65379,57094,38506,7402
  ,7572,7583,7160,16947,39411,59824,52527,44108,33511
  ,63488,64160,64544,65376,55044,36391,1160,1363,1375
  ,919,10642,37169,59631,50413,41962,29284,57344,57952
  ,58272,59040,50755,32135,1063,1233,1244,821,10608
  ,33040,53453,46188,37769,27172,51200,51744,52032,52704
  ,44419,29926,934,1071,1113,722,8494,28910,47308
  ,39914,33544,23011,45056,45504,45792,46368,38114,25669
  ,806,941,982,624,8460,24780,41130,35689,29351
  ,20899,38912,39296,39520,40032,33826,21412,709,811
  ,819,558,6379,22698,34953,29416,25158,16738,32768
  ,33088,33280,33696,27522,17156,580,681,688,459
  ,4297,18601,28775,25190,20965,14626,24576,24832,24992
  ,25312,21185,14947,451,551,556,361,4263,14471
  ,22630,18917,16772,10465
};

void TFT::drawSprite24(uint8_t *bitImage, int16_t x0, int16_t y0, float rotationFactor, int16_t scaleFactor) {
    push();
    noStroke();
    int half = scaleFactor>>1;
    int offsetX = -12*scaleFactor;
    int offsetY = -12*scaleFactor;
    translate(x0,y0);
    if (rotationFactor != 0) {
        rotate(rotationFactor);
    };
    drawConfig.filled = true;
    for (int y = 0;y < 24;y++) {
        for (int x = 0;x < 24;x++) {
            uint8_t b = bitImage[x + (y * 24)];
            if (b > 0) {
                drawConfig.fillColor = colormap8bit[b];
                drawCircle(half+offsetX+x*scaleFactor, half+offsetY+y*scaleFactor,half);
                //drawRectangle(offsetX+x*scaleFactor, offsetY+y*scaleFactor, scaleFactor, scaleFactor);
            };
        };
    };
    pop();
};

void TFT::drawSprite(uint8_t *bitImage, int16_t x0, int16_t y0, int16_t w, int16_t h, bool centered) {
    float scale_div_2 = drawConfig.scale / 2;
    int radius = round(scale_div_2)+1;
    push();
    noStroke();
    drawConfig.filled = true;
    for (int16_t y = 0; y < h; y++) {
        for (int16_t x = 0; x < w; x++) {

            uint8_t b = bitImage[x + (y * w)];
            if (b > 0) {
                int16_t xt = x0 + x;
                int16_t yt = y0 + y;
                if (centered) {
                    xt = xt - (w / 2);
                    yt = yt - (h / 2);
                }

                drawConfig.fillColor = colormap8bit[b];
                if (drawConfig.scale < 2.0f) {
                    transform(&xt,&yt);
                    setPixel(xt, yt, colormap8bit[b]);
                }
                else {

                    drawCircle(xt,yt,radius, false);
                }

            };
        }
    }
    pop();
}

void TFT::drawColorImage(uint16_t *bitmap, int16_t x0, int16_t y0, int16_t w, int16_t h) {
    for (int16_t y = 0; y < h; y++) {
        for (int16_t x = 0; x < w; x++)
        {
            int16_t xt = x0 + x;
            int16_t yt = y0 + y;
            transform(&xt,&yt);
            setPixel(xt, yt, bitmap[(x + y * w)]);
        }
    }
}

void TFT::drawText(const char *text, int16_t x, int16_t y, bool centered) {
    char *newText = this->strdupUtf8StringToExtendedAsciiString(text);
    uint8_t subStrCtr = 0;
    uint8_t subStrBeginIndex = 0;
    int16_t xNew = 0;
    int16_t yNew = 0;
    for (int16_t i = 0; i < strlen(newText)+1; i++) {
        xNew = x;
        yNew = y + subStrCtr * (this->drawConfig.fontPtr->line_height + this->drawConfig.leading);
        if (yNew >= TFT::HEIGHT) yNew = TFT::HEIGHT;
        if(newText[i] == '\n') {
            newText[i] = 0;
            this->drawString(&newText[subStrBeginIndex], xNew, yNew, centered);
            newText[i] = '\n';
            subStrCtr++;
            subStrBeginIndex = i+1;
        } else if(newText[i] == 0) {
            this->drawString(&newText[subStrBeginIndex], xNew, yNew, centered);
        }
    }
    free(newText);
}

void TFT::textFont(font_t font) {
  switch (font) {
    // case  FONT_ROBOTO_8: this->drawConfig.fontPtr = &Roboto_Regular_8; break;
    // case  FONT_ROBOTO_16: this->drawConfig.fontPtr = &Roboto_Regular_16; break;
    // case  FONT_ROBOTO_24: this->drawConfig.fontPtr = &Roboto_Regular_24; break;
    // case  FONT_ROBOTO_32: this->drawConfig.fontPtr = &Roboto_Regular_32; break;
    // case  FONT_ROBOTO_48: this->drawConfig.fontPtr = &Roboto_Regular_48; break;
    // case  FONT_ROBOTO_64: this->drawConfig.fontPtr = &Roboto_Regular_64; break;
    // case  FONT_ROBOTO_BOLD_16: this->drawConfig.fontPtr = &Roboto_Bold_16; break;
    // case  FONT_ROBOTO_BOLD_24: this->drawConfig.fontPtr = &Roboto_Bold_24; break;
    // case  FONT_ROBOTO_BOLD_32: this->drawConfig.fontPtr = &Roboto_Bold_32; break;
    // case  FONT_ROBOTO_BOLD_48: this->drawConfig.fontPtr = &Roboto_Bold_48; break;
    // case  FONT_ROBOTO_BOLD_64: this->drawConfig.fontPtr = &Roboto_Bold_64; break;
    case  FONT_NOTO_SANS_MEDIUM_8: this->drawConfig.fontPtr = &Noto_Sans_Medium_8; break;
    case  FONT_NOTO_SANS_MEDIUM_16: this->drawConfig.fontPtr = &Noto_Sans_Medium_16; break;
    case  FONT_NOTO_SANS_MEDIUM_24: this->drawConfig.fontPtr = &Noto_Sans_Medium_24; break;
    case  FONT_NOTO_SANS_MEDIUM_32: this->drawConfig.fontPtr = &Noto_Sans_Medium_32; break;
    // case  FONT_NOTO_SANS_MEDIUM_64: this->drawConfig.fontPtr = &Noto_Sans_Medium_64; break;
    case  FONT_NOTO_SANS_BOLD_8: this->drawConfig.fontPtr = &Noto_Sans_Bold_8; break;
    case  FONT_NOTO_SANS_BOLD_16: this->drawConfig.fontPtr = &Noto_Sans_Bold_16; break;
    case  FONT_NOTO_SANS_BOLD_24: this->drawConfig.fontPtr = &Noto_Sans_Bold_24; break;
    case  FONT_NOTO_SANS_BOLD_32: this->drawConfig.fontPtr = &Noto_Sans_Bold_32; break;
    // case  FONT_NOTO_SANS_BOLD_64: this->drawConfig.fontPtr = &Noto_Sans_Bold_64; break;
    default: this->drawConfig.fontPtr = &Noto_Sans_Medium_16; break;
  }
}

void TFT::textFont(lv_font_t *customFont) {
  this->drawConfig.fontPtr = customFont;
}

uint16_t TFT::textWidth(const char *text) {
  uint32_t width = 0;
  char *newText = this->strdupUtf8StringToExtendedAsciiString(text);
  for (char *textPtr = newText; *textPtr != 0; textPtr++) {
    width += lv_font_get_glyph_width(this->drawConfig.fontPtr, *textPtr, *(textPtr+1));
  }
  free(newText);
  return width;
}

void TFT::textLeading(int16_t leading) {
  this->drawConfig.leading = leading;
}

lv_font_t* TFT::getFontPtr() {
  return this->drawConfig.fontPtr;
}

#include "qrcodegen.h"
void TFT::drawQrCode(char *str, int16_t xPos, int16_t yPos, uint8_t pixelSize, bool invert) {
  uint8_t qr0[qrcodegen_BUFFER_LEN_FOR_VERSION(3)];
  uint8_t tempBuffer[qrcodegen_BUFFER_LEN_FOR_VERSION(3)];
  bool ok = qrcodegen_encodeText(str,
    tempBuffer, qr0, qrcodegen_Ecc_MEDIUM,
    3, 3, //qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
    qrcodegen_Mask_AUTO, true
  );
  if (!ok) return;
  push();
  int size = qrcodegen_getSize(qr0);
  for (int y = 0; y < size; y++) {
    for (int x = 0; x < size; x++) {
      if (qrcodegen_getModule(qr0, x, y)) {
        noStroke();
        fill(invert ? COLOR_BLACK : COLOR_WHITE);
        drawRectangle(xPos+x*pixelSize, yPos+y*pixelSize, pixelSize, pixelSize);
      } else {
        noFill();
        stroke(invert ? COLOR_WHITE : COLOR_BLACK);
        drawRectangle(xPos+x*pixelSize, yPos+y*pixelSize, pixelSize, pixelSize);
      }
    }
  }
  pop();
}

/* ------------------------ Protected class Functions ----------------------- */

/* ----------------------- Protected member Functions ----------------------- */

/* ------------------------ Private class Functions ------------------------- */

/* ------------------------ Private member Functions ------------------------ */

void TFT::sendComand(uint8_t cmd) {
  this->hal.setDcPin(0);
  this->hal.setCsPin(0);
  this->hal.writeBytes(&cmd, 1);
  this->hal.setCsPin(1);
}

void TFT::sendAddress(uint16_t addr1, uint16_t addr2) {
  static uint8_t addressByte[4];
  addressByte[0] = (addr1 >> 8) & 0xFF;
  addressByte[1] = addr1 & 0xFF;
  addressByte[2] = (addr2 >> 8) & 0xFF;
  addressByte[3] = addr2 & 0xFF;
  this->sendData(addressByte, 4);
}

void TFT::sendData(uint8_t data) {
  this->hal.setDcPin(1);
  this->hal.setCsPin(0);
  this->hal.writeBytes(&data, 1);
  this->hal.setCsPin(1);
}

void TFT::sendData(uint8_t *data, uint32_t size) {
  this->hal.setDcPin(1);
  this->hal.setCsPin(0);
  this->hal.writeBytes(data, size);
  this->hal.setCsPin(1);
}

void TFT::drawChar(char asciiChar, char nextAsciiChar, lv_font_t *fontPtr, int16_t x, int16_t y, bool centered) {
  if (asciiChar >= ' ') {
    float scale_div_2 = drawConfig.scale / 2;
    bool filled = drawConfig.filled;
    uint16_t fillColor = drawConfig.fillColor;
    drawConfig.filled = true;
    drawConfig.fillColor = drawConfig.strokeColor;
    lv_font_glyph_dsc_t glyphDesc = {};
    lv_font_get_glyph_dsc(fontPtr, &glyphDesc, asciiChar, nextAsciiChar);
    //drawConfig.filled = false; //only for debugging
    //drawRectangle(x, y, glyphDesc.adv_w, fontPtr->line_height); //only for debugging
    //drawConfig.filled = true; //only for debugging
    const uint8_t *bytePtr = lv_font_get_glyph_bitmap(fontPtr, asciiChar);
    uint8_t bitCtr = 0;
    for (int16_t cy = 0; cy < glyphDesc.box_h; cy++) {
      for (int16_t cx = 0; cx < glyphDesc.box_w; cx++) {
        if (*bytePtr & (0x80 >> (bitCtr % 8))) {
          const int8_t yOffset = fontPtr->line_height - fontPtr->base_line - glyphDesc.box_h - glyphDesc.ofs_y;
          int16_t xt = x + cx + glyphDesc.ofs_x;
          int16_t yt = y + cy + yOffset;
          if (centered) {
            xt -= glyphDesc.adv_w / 2;
            yt -= fontPtr->line_height / 2;
          }
          if (drawConfig.scale < 2.0f) {
            transform(&xt,&yt);
            this->setPixel(xt, yt, drawConfig.strokeColor);
          } else {
            this->drawCircle(xt, yt, scale_div_2, false);
          }
        }
        bitCtr++;
        if (bitCtr >= 8) {
          bitCtr = 0;
          bytePtr++;
        }
      }
    }
    drawConfig.filled = filled;
    drawConfig.fillColor = fillColor;
  }
}

void TFT::drawString(const char *textPtr, int16_t x, int16_t y, bool centered) {
  int16_t refColumn = x;
  while (*textPtr != 0) {
    if (*textPtr != '\r') { // ignore a '\r' (since it's unused but valid)
      this->drawChar(*textPtr, *(textPtr+1), this->drawConfig.fontPtr, refColumn, y, centered);
      refColumn += lv_font_get_glyph_width(this->drawConfig.fontPtr, *textPtr, *(textPtr+1));
    }
    textPtr++;  // point to the next character
  }
}

uint8_t TFT::utf8CharToExtendendAsciiByte(uint8_t ascii) {
  static uint8_t c1 = 0;  // Last character buffer
  if (ascii <= 127) {     // Standard ASCII-set 0..0x7F handling
    c1 = 0;
    return ascii;
  }
  uint8_t last = c1;  // get last char
  c1 = ascii;         // remember actual character
  switch (last) {     // conversion depending on first UTF8-character
    case 0xC2: return ascii; break;
    case 0xC3: return (ascii | 0xC0); break;
    case 0x82: {if (ascii == 0xAC) return(0x80);} break; // special case Euro-symbol
  }
  return 0; // otherwise: return zero, if character has to be ignored
}

char *TFT::strdupUtf8StringToExtendedAsciiString(const char* str) {
  char *newStr = strdup(str);
  uint16_t k = 0;
  for (uint16_t i = 0; i < strlen(newStr); i++) {
    uint8_t c = utf8CharToExtendendAsciiByte(newStr[i]);
    if (c != 0) newStr[k++] = c;
  }
  newStr[k] = 0;
  return newStr;
}

float cached_radians = NAN;
float cached_cos = 0;
float cached_sin = 0;
inline void TFT::transform(int16_t *x, int16_t *y) {
  // scale
  if (drawConfig.scale != 1.0) {
    *x *= drawConfig.scale;
    *y *= drawConfig.scale;
  }
  // rotate
  if (drawConfig.radians != 0 && !compareFloats(drawConfig.radians, TWO_PI)) {
    if (compareFloats(drawConfig.radians, PI_DIV_2) || compareFloats(drawConfig.radians, -3*PI_DIV_2)) {
      int16_t x_ = *x;
      *x = -*y;
      *y = x_;
    } else if (compareFloats(drawConfig.radians, PI) || compareFloats(drawConfig.radians, -PI)) {
      *x = -*x;
      *y = -*y;
    } else if (compareFloats(drawConfig.radians, 3*PI_DIV_2) || compareFloats(drawConfig.radians, -PI_DIV_2)) {
      int16_t x_ = *x;
      *x = *y;
      *y = -x_;
    } else {
      float x_ = (float)(*x);
      float y_ = (float)(*y);
      if (cached_radians != drawConfig.radians) {
        cached_radians = drawConfig.radians;
        cached_cos = cos(cached_radians);
        cached_sin = sin(cached_radians);
      }
      *x = x_ * cached_cos - y_ * cached_sin;
      *y = x_ * cached_sin + y_ * cached_cos;
    }
  }
  // translate
  *x += drawConfig.originX;
  *y += drawConfig.originY;
  // defaultOffset (when rotated)
  *x += this->defaultOffsetX;
  *y += this->defaultOffsetY;
}

bool TFT::compareFloats(float f1, float f2, float epsilon) {
	return (fabs(f1 - f2) < epsilon);
}
