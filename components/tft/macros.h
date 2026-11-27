/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _TFT_eSPI_ESP32H_
#define _TFT_eSPI_ESP32H_

// Include processor specific header
#include "soc/spi_reg.h"
#include "soc/io_mux_reg.h"
#include "soc/gpio_struct.h"
#include "soc/gpio_reg.h"

#include "driver/spi_master.h"

// SUPPORT_TRANSACTIONS is mandatory for ESP32 so the hal mutex is toggled
#if !defined (SUPPORT_TRANSACTIONS)
  #define SUPPORT_TRANSACTIONS
#endif

#define TFT_CS   15
#define TFT_DC   27

// Define the DC (TFT Data/Command or Register Select (RS))pin drive code
#if (TFT_DC >= 32)
  #ifdef RPI_DISPLAY_TYPE  // RPi displays need a slower DC change
    #define DC_C GPIO.out1_w1ts.val = (1 << (TFT_DC - 32)); \
                  GPIO.out1_w1tc.val = (1 << (TFT_DC - 32))
    #define DC_D GPIO.out1_w1tc.val = (1 << (TFT_DC - 32)); \
                  GPIO.out1_w1ts.val = (1 << (TFT_DC - 32))
  #else
    #define DC_C GPIO.out1_w1tc.val = (1 << (TFT_DC - 32))//;GPIO.out1_w1tc.val = (1 << (TFT_DC - 32))
    #define DC_D GPIO.out1_w1ts.val = (1 << (TFT_DC - 32))//;GPIO.out1_w1ts.val = (1 << (TFT_DC - 32))
  #endif
#elif (TFT_DC >= 0)
  #if defined (RPI_DISPLAY_TYPE)
    #if defined (ILI9486_DRIVER)
      // RPi ILI9486 display needs a slower DC change
      #define DC_C GPIO.out_w1tc = (1 << TFT_DC); \
                    GPIO.out_w1tc = (1 << TFT_DC)
      #define DC_D GPIO.out_w1tc = (1 << TFT_DC); \
                    GPIO.out_w1ts = (1 << TFT_DC)
    #else
      // Other RPi displays need a slower C->D change
      #define DC_C GPIO.out_w1tc = (1 << TFT_DC)
      #define DC_D GPIO.out_w1tc = (1 << TFT_DC); \
                    GPIO.out_w1ts = (1 << TFT_DC)
    #endif
  #else
    #define DC_C GPIO.out_w1tc = (1 << TFT_DC)//;GPIO.out_w1tc = (1 << TFT_DC)
    #define DC_D GPIO.out_w1ts = (1 << TFT_DC)//;GPIO.out_w1ts = (1 << TFT_DC)
  #endif
#else
  #define DC_C
  #define DC_D
#endif

// Define the CS (TFT chip select) pin drive code
#if (TFT_CS >= 32)
  #ifdef RPI_DISPLAY_TYPE  // RPi display needs a slower CS change
    #define CS_L GPIO.out1_w1ts.val = (1 << (TFT_CS - 32)); \
                  GPIO.out1_w1tc.val = (1 << (TFT_CS - 32))
    #define CS_H GPIO.out1_w1tc.val = (1 << (TFT_CS - 32)); \
                  GPIO.out1_w1ts.val = (1 << (TFT_CS - 32))
  #else
    #define CS_L GPIO.out1_w1tc.val = (1 << (TFT_CS - 32)); GPIO.out1_w1tc.val = (1 << (TFT_CS - 32))
    #define CS_H GPIO.out1_w1ts.val = (1 << (TFT_CS - 32))//;GPIO.out1_w1ts.val = (1 << (TFT_CS - 32))
  #endif
#elif (TFT_CS >= 0)
  #ifdef RPI_DISPLAY_TYPE  // RPi display needs a slower CS change
    #define CS_L GPIO.out_w1ts = (1 << TFT_CS); GPIO.out_w1tc = (1 << TFT_CS)
    #define CS_H GPIO.out_w1tc = (1 << TFT_CS); GPIO.out_w1ts = (1 << TFT_CS)
  #else
    #define CS_L GPIO.out_w1tc = (1 << TFT_CS); GPIO.out_w1tc = (1 << TFT_CS)
    #define CS_H GPIO.out_w1ts = (1 << TFT_CS)//;GPIO.out_w1ts = (1 << TFT_CS)
  #endif
#else
  #define CS_L
  #define CS_H
#endif

  // ESP32 low level SPI writes for 8, 16 and 32 bit values
  // to avoid the function call overhead
  #define TFT_WRITE_BITS(D, B) \
  WRITE_PERI_REG(SPI_MOSI_DLEN_REG(2), B-1); \
  WRITE_PERI_REG(SPI_W0_REG(2), D); \
  SET_PERI_REG_MASK(SPI_CMD_REG(2), (BIT(18))); \
  while (READ_PERI_REG(SPI_CMD_REG(2))&(BIT(18)));

  // Write 8 bits
  #define tft_Write_8(C) TFT_WRITE_BITS(C, 8)

  // Write 16 bits with corrected endianess for 16 bit colours
  #define tft_Write_16(C) TFT_WRITE_BITS((C)<<8 | (C)>>8, 16)

  // Write 16 bits
  #define tft_Write_16S(C) TFT_WRITE_BITS(C, 16)

  // Write 32 bits
  #define tft_Write_32(C) TFT_WRITE_BITS(C, 32)

  // Write two address coordinates
  #define tft_Write_32C(C,D)  TFT_WRITE_BITS((uint16_t)((D)<<8 | (D)>>8)<<16 | (uint16_t)((C)<<8 | (C)>>8), 32)

  // Write same value twice
  #define tft_Write_32D(C) TFT_WRITE_BITS((uint16_t)((C)<<8 | (C)>>8)<<16 | (uint16_t)((C)<<8 | (C)>>8), 32)


#endif // Header end
