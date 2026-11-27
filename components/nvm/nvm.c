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
#include "nvs_flash.h"

#include "nvm.h"

static const char *TAG = "NVM";
static volatile SemaphoreHandle_t nvmSemaphore;

static nvs_handle_t nvs = 0;
static bool isOpen = false;
static bool isWrite = false;

esp_err_t nvm_init() {
  esp_err_t ret = ESP_OK;
  static uint8_t isInit = 0;
  if (!isInit) {
    ESP_LOGI(TAG, "init");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    nvmSemaphore = xSemaphoreCreateBinary(); // creates a taken semaphore
    assert(nvmSemaphore != NULL);
    xSemaphoreGive(nvmSemaphore);
    isInit = 1;
  } else {
    //ESP_LOGW(TAG, "already init");
  }
  return ret;
}

esp_err_t nvm_open(const char *key, bool write) {
  esp_err_t ret = ESP_FAIL;
  assert(strlen(key) <= 15);
  if (!isOpen) {
    nvs_open_mode_t openMode = (write ? NVS_READWRITE : NVS_READONLY);
    xSemaphoreTake(nvmSemaphore, portMAX_DELAY);
    ret = nvs_open(key, openMode, &nvs);
    if (ret == ESP_OK) {
      isOpen = true;
      isWrite = write;
      ESP_LOGD(TAG, "nvm_open(\"%s\")", key);
    } else {
      ESP_LOGE(TAG, "nvm_open(\"%s\") failed!", key);
      xSemaphoreGive(nvmSemaphore); // instantly return semaphore in this case to not block a second nvs_open()
    }
  } else {
    ESP_LOGE(TAG, "nvm_open(\"%s\") failed! Already open", key);
  }
  return ret;
}

esp_err_t nvm_commit() {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_commit(nvs);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_commit()");
    } else {
      ESP_LOGE(TAG, "nvm_commit() failed!");
    }
  } else {
    ESP_LOGE(TAG, "nvm_commit() failed! Not open or not write mode");
  }
  return ret;
}

void nvm_close() {
  nvs_close(nvs);
  ESP_LOGD(TAG, "nvm_close()");
  nvs = 0;
  isOpen = false;
  isWrite = false;
  xSemaphoreGive(nvmSemaphore);
}

esp_err_t nvm_clearAll() {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_erase_all(nvs);
    if (ret == ESP_OK) {
      ESP_LOGI(TAG, "nvm_clearAll()");
    } else {
      ESP_LOGE(TAG, "nvm_clearAll() failed!");
    }
  } else {
    ESP_LOGE(TAG, "nvm_clearAll() failed! Not open or not write mode");
  }
  return ret;
}

esp_err_t nvm_remove(const char *key) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_erase_key(nvs, key);
    if (ret == ESP_OK) {
      ESP_LOGI(TAG, "nvm_remove(\"%s\")", key);
    } else {
      ESP_LOGE(TAG, "nvm_remove(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_remove(\"%s\") failed! Not open or not write mode", key);
  }
  return ret;
}

esp_err_t nvm_setUInt8(const char *key, uint8_t value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_u8(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setUInt8(%s, %u)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setUInt8(%s, %u) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setUInt8(%s, %u) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_setInt16(const char *key, int16_t value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_i16(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setInt16(%s, %d)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setInt16(%s, %d) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setInt16(%s, %d) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_setUInt16(const char *key, uint16_t value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_u16(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setUInt16(%s, %u)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setUInt16(%s, %u) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setUInt16(%s, %u) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_setInt32(const char *key, int32_t value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_i32(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setInt32(%s, %ld)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setInt32(%s, %ld) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setInt32(%s, %ld) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_setUInt32(const char *key, uint32_t value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_u32(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setUInt32(%s, %lu)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setUInt32(%s, %lu) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setUInt32(%s, %lu) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_setString(const char *key, const char *value) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen && isWrite) {
    ret = nvs_set_str(nvs, key, value);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_setString(%s, %s)", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_setString(%s, %s) failed!", key, value);
    }
  } else {
    ESP_LOGE(TAG, "nvm_setString(%s, %s) failed! Not open or not write mode", key, value);
  }
  return ret;
}

esp_err_t nvm_getUInt8(const char *key, uint8_t *valuePtr) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_u8(nvs, key, valuePtr);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getUInt8(\"%s\") = %u", key, *valuePtr);
    } else {
      ESP_LOGE(TAG, "nvm_getUInt8(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getUInt8(\"%s\") failed! Not open", key);
  }
  return ret;
}

esp_err_t nvm_getInt16(const char *key, int16_t *valuePtr) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_i16(nvs, key, valuePtr);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getInt16(\"%s\") = %d", key, *valuePtr);
    } else {
      ESP_LOGE(TAG, "nvm_getInt16(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getInt16(\"%s\") failed! Not open", key);
  }
  return ret;
}

esp_err_t nvm_getUInt16(const char *key, uint16_t *valuePtr) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_u16(nvs, key, valuePtr);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getUInt16(\"%s\") = %u", key, *valuePtr);
    } else {
      ESP_LOGE(TAG, "nvm_getUInt16(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getUInt16(\"%s\") failed! Not open", key);
  }
  return ret;
}

esp_err_t nvm_getInt32(const char *key, int32_t *valuePtr) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_i32(nvs, key, valuePtr);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getInt32(\"%s\") = %ld", key, *valuePtr);
    } else {
      ESP_LOGE(TAG, "nvm_getInt32(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getInt32(\"%s\") failed! Not open", key);
  }
  return ret;
}

esp_err_t nvm_getUInt32(const char *key, uint32_t *valuePtr) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_u32(nvs, key, valuePtr);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getUInt32(\"%s\") = %lu", key, *valuePtr);
    } else {
      ESP_LOGE(TAG, "nvm_getUInt32(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getUInt32(\"%s\") failed! Not open", key);
  }
  return ret;
}

size_t nvs_getStrLength(const char *key) {
  size_t len = 0;
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_str(nvs, key, NULL, &len);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getStrLength(\"%s\") = %d", key, len);
    } else {
      ESP_LOGE(TAG, "nvm_getStrLength(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getStrLength(\"%s\") failed! Not open", key);
  }
  return len;
}

esp_err_t nvm_getString(const char *key, char *value, size_t len) {
  esp_err_t ret = ESP_FAIL;
  if (isOpen) {
    ret = nvs_get_str(nvs, key, value, &len);
    if (ret == ESP_OK) {
      ESP_LOGD(TAG, "nvm_getString(\"%s\") = \"%s\"", key, value);
    } else {
      ESP_LOGE(TAG, "nvm_getString(\"%s\") failed!", key);
    }
  } else {
    ESP_LOGE(TAG, "nvm_getString(\"%s\") failed! Not open", key);
  }
  return len;
}
