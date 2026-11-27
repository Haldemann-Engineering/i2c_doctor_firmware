/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#include <string.h>

/* FreeRTOS includes */
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "esp_log.h"

#include "adc.h"

static const char *TAG = "ADC";
static volatile SemaphoreHandle_t adcSemaphore;

static adc_oneshot_unit_handle_t adc = NULL;
static adc_cali_handle_t adc_cali = NULL;

/* Map GPIO → ADC channel */
static adc_channel_t gpio_to_adc_channel(uint8_t gpio) {
    switch (gpio) {
        case 36: return ADC_CHANNEL_0;
        case 37: return ADC_CHANNEL_1;
        case 38: return ADC_CHANNEL_2;
        case 39: return ADC_CHANNEL_3;
        case 32: return ADC_CHANNEL_4;
        case 33: return ADC_CHANNEL_5;
        case 34: return ADC_CHANNEL_6;
        case 35: return ADC_CHANNEL_7;
        default: return ADC_CHANNEL_0;
    }
}

/* Init ADC once */
esp_err_t adc_init_once() {
    esp_err_t ret = ESP_OK;
    static uint8_t isInit = 0;
    if (!isInit) {
        ESP_LOGI(TAG, "init");
        adc_oneshot_unit_init_cfg_t conf = {
            .unit_id = ADC_UNIT_1,
        };
        ret = adc_oneshot_new_unit(&conf, &adc);
        ESP_ERROR_CHECK(ret);
        adc_cali_line_fitting_config_t cali_config = {
            .unit_id = ADC_UNIT_1,
            .atten = ADC_ATTEN_DB_12,
            .bitwidth = ADC_BITWIDTH_DEFAULT,
            .default_vref = 1100,
        };
        ret = adc_cali_create_scheme_line_fitting(&cali_config, &adc_cali);
        ESP_ERROR_CHECK(ret);
        adcSemaphore = xSemaphoreCreateBinary(); // creates a taken semaphore
        assert(adcSemaphore != NULL);
        xSemaphoreGive(adcSemaphore);
        isInit = 1;
    } else {
        //ESP_LOGW(TAG, "already init");
    }
    return ret;
}

/* New ADC read function */
uint16_t adc_read(uint8_t gpio_nr, uint32_t nSamples, adc_atten_t atten) {
    if (nSamples == 0) { return 0; }
    adc_init_once();
    xSemaphoreTake(adcSemaphore, portMAX_DELAY);
    adc_channel_t channel = gpio_to_adc_channel(gpio_nr);
    adc_oneshot_chan_cfg_t cfg = {
        .atten = atten,
        .bitwidth = ADC_BITWIDTH_12
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, channel, &cfg));
    int raw = 0;
    uint32_t sum = 0;
    for (uint32_t i = 0; i < nSamples; i++) {
        ESP_ERROR_CHECK(adc_oneshot_read(adc, channel, &raw));
        sum += raw;
    }
    xSemaphoreGive(adcSemaphore);
    uint16_t avg = sum / nSamples;
    return avg;
}

float adc_readVoltage(uint8_t gpio_nr, uint32_t nSamples) {
    uint16_t raw = adc_read(gpio_nr, nSamples, ADC_ATTEN_DB_12);
    int mv = 0;
    adc_cali_raw_to_voltage(adc_cali, raw, &mv);
    return ((float)(mv) / 1000.0f);
}