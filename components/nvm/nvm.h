/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/
#ifndef _LIB_NVM_H_
#define _LIB_NVM_H_

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t nvm_init();
esp_err_t nvm_open(const char *key, bool write);
esp_err_t nvm_commit();
void nvm_close();
esp_err_t nvm_clearAll();
esp_err_t nvm_remove(const char *key);
esp_err_t nvm_setUInt8(const char *key, uint8_t value);
esp_err_t nvm_setInt16(const char *key, int16_t value);
esp_err_t nvm_setUInt16(const char *key, uint16_t value);
esp_err_t nvm_setInt32(const char *key, int32_t value);
esp_err_t nvm_setUInt32(const char *key, uint32_t value);
esp_err_t nvm_setString(const char *key, const char *value);
esp_err_t nvm_getUInt8(const char *key, uint8_t *valuePtr);
esp_err_t nvm_getInt16(const char *key, int16_t *valuePtr);
esp_err_t nvm_getUInt16(const char *key, uint16_t *valuePtr);
esp_err_t nvm_getInt32(const char *key, int32_t *valuePtr);
esp_err_t nvm_getUInt32(const char *key, uint32_t *valuePtr);
size_t nvm_getStrLength(const char *key);
esp_err_t nvm_getString(const char *key, char *value, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* _LIB_NVM_H_ */
