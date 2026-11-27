/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _LIB_ADC_H_
#define _LIB_ADC_H_

#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#ifdef __cplusplus
extern "C" {
#endif

//ADC_ATTEN_DB_0 -> ~800 mV, ADC_ATTEN_DB_2_5 -> ~1100mV, ADC_ATTEN_DB_6 -> ~1350mV, ADC_ATTEN_DB_12 -> ~2600mV
uint16_t adc_read(uint8_t gpio_nr, uint32_t nSamples, adc_atten_t atten);  // 12bit
float adc_readVoltage(uint8_t gpio_nr, uint32_t nSamples);

#ifdef __cplusplus
}
#endif

#endif /* _LIB_ADC_H_ */