/*******************************************************************************
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 HALENG (Switzerland)
 * https://i2c-doctor.com
 ******************************************************************************/

/* Includes */
#include "ota_update.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_image_format.h"
#include "esp_app_desc.h"
#include <stdio.h>
#include <string.h>

/* Defines */
#define OTA_BUF_SIZE     4096
#define OTA_MIN(a, b)    ((a) < (b) ? (a) : (b))
#define APP_HDR_MIN   (sizeof(esp_image_header_t) + sizeof(esp_image_segment_header_t) + sizeof(esp_app_desc_t))

/* Global variables */
static const char *TAG = "OTA_UPDATE";
static httpd_handle_t  s_server   = NULL;
static esp_netif_t    *s_netif_ap = NULL;
static volatile ota_status_t s_status   = OTA_STATUS_IDLE;
static volatile uint8_t      s_progress = 0;

/* Embedded HTML file (see ota_update.html) — EMBED_TXTFILES appends a null terminator */
extern const char ota_html_start[] asm("_binary_ota_update_html_start");
extern const char ota_html_end[]   asm("_binary_ota_update_html_end");

/* Placeholder table entry: {{KEY}} -> value */
typedef struct {
    const char *key;
    const char *value;
} html_var_t;

/* Function prototypes */
static void      start_webserver();
static void      send_html_with_vars(httpd_req_t *req, const html_var_t *vars, size_t count);
static esp_err_t index_get_handler(httpd_req_t *req);
static esp_err_t update_post_handler(httpd_req_t *req);
// static bool    is_version_ok(const char *current, const char *uploaded);
// static void    parse_semver(const char *ver, int *major, int *minor, int *patch);

/* Global functions */
uint8_t ota_get_progress() {
    return s_progress;
}

ota_status_t ota_get_status() {
    return s_status;
}

void ota_start_ap() {
    s_status   = OTA_STATUS_IDLE;
    s_progress = 0;
    esp_err_t ret = esp_netif_init();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) { ESP_LOGE(TAG, "netif init: %s", esp_err_to_name(ret)); return; }
    ret = esp_event_loop_create_default();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE) { ESP_LOGE(TAG, "event loop: %s", esp_err_to_name(ret)); return; }
    s_netif_ap = esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    wifi_config_t ap_cfg = {};
    strncpy((char*)ap_cfg.ap.ssid,     AP_SSID,     sizeof(ap_cfg.ap.ssid));
    strncpy((char*)ap_cfg.ap.password, AP_PASSWORD, sizeof(ap_cfg.ap.password));
    ap_cfg.ap.ssid_len       = (uint8_t)strlen(AP_SSID);
    ap_cfg.ap.authmode       = (strlen(AP_PASSWORD) >= 8) ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN;
    ap_cfg.ap.max_connection = 2;
    ap_cfg.ap.channel        = 1;
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_cfg));
    ESP_ERROR_CHECK(esp_wifi_start());
    start_webserver();
    ESP_LOGI(TAG, "AP started: SSID=%s", AP_SSID);
}

void ota_stop_ap() {
    if (s_server != NULL) {
        httpd_stop(s_server);
        s_server = NULL;
    }
    esp_wifi_stop();
    esp_wifi_deinit();
    if (s_netif_ap != NULL) {
        esp_netif_destroy_default_wifi(s_netif_ap);
        s_netif_ap = NULL;
    }
    s_status   = OTA_STATUS_IDLE;
    s_progress = 0;
    ESP_LOGI(TAG, "AP stopped");
}

/* Static functions */
static void start_webserver() {
    httpd_config_t config     = HTTPD_DEFAULT_CONFIG();
    config.stack_size         = 8192;
    config.recv_wait_timeout  = 60;
    config.send_wait_timeout  = 60;
    if (httpd_start(&s_server, &config) != ESP_OK) { ESP_LOGE(TAG, "HTTP server start failed"); return; }
    httpd_uri_t index_uri = {};
    index_uri.uri     = "/";
    index_uri.method  = HTTP_GET;
    index_uri.handler = index_get_handler;
    httpd_uri_t update_uri = {};
    update_uri.uri     = "/update";
    update_uri.method  = HTTP_POST;
    update_uri.handler = update_post_handler;
    httpd_register_uri_handler(s_server, &index_uri);
    httpd_register_uri_handler(s_server, &update_uri);
}

static void send_html_with_vars(httpd_req_t *req, const html_var_t *vars, size_t count) {
    size_t html_len = (size_t)(ota_html_end - ota_html_start) - 1; /* exclude null terminator */
    const char *cur = ota_html_start;
    const char *end = ota_html_start + html_len;
    while (cur < end) {
        const char *open = strstr(cur, "{{");
        if (open == NULL) { httpd_resp_send_chunk(req, cur, (ssize_t)(end - cur)); break; }
        const char *key_start = open + 2;
        const char *close = strstr(key_start, "}}");
        if (close == NULL) { httpd_resp_send_chunk(req, cur, (ssize_t)(end - cur)); break; }
        /* Send text before placeholder */
        if (open > cur) { httpd_resp_send_chunk(req, cur, (ssize_t)(open - cur)); }
        /* Look up key and send replacement (or original placeholder if not found) */
        size_t key_len = (size_t)(close - key_start);
        const char *replacement = NULL;
        for (size_t i = 0; i < count; i++) {
            if (strlen(vars[i].key) == key_len && memcmp(vars[i].key, key_start, key_len) == 0) { replacement = vars[i].value; break; }
        }
        if (replacement != NULL) { httpd_resp_send_chunk(req, replacement, HTTPD_RESP_USE_STRLEN); }
        else { httpd_resp_send_chunk(req, open, (ssize_t)(close + 2 - open)); }
        cur = close + 2;
    }
    httpd_resp_send_chunk(req, NULL, 0);
}

static esp_err_t index_get_handler(httpd_req_t *req) {
    const html_var_t vars[] = {
        { "FW_VERSION", FW_VERSION },
        { "PRODUCT_ID", PRODUCT_ID },
        { "HW_VERSION", HW_VERSION },
        { "PRODUCT_URL", PRODUCT_URL },
    };
    httpd_resp_set_type(req, "text/html");
    send_html_with_vars(req, vars, sizeof(vars) / sizeof(vars[0]));
    return ESP_OK;
}

// static void parse_semver(const char *ver, int *major, int *minor, int *patch) {
//     *major = 0;
//     *minor = 0;
//     *patch = 0;
//     sscanf(ver, "%d.%d.%d", major, minor, patch);
// }

// static bool is_version_ok(const char *current, const char *uploaded) {
//     int cm, ci, cp, um, ui, up;
//     parse_semver(current, &cm, &ci, &cp);
//     parse_semver(uploaded, &um, &ui, &up);
//     bool ok = (um > cm) || (um == cm && ui > ci) || (um == cm && ui == ci && up >= cp);
//     return ok;
// }

static esp_err_t update_post_handler(httpd_req_t *req) {
    /* Validate */
    if (req->content_len < (int)APP_HDR_MIN) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "File too small");
        return ESP_FAIL;
    }
    const esp_partition_t *part = esp_ota_get_next_update_partition(NULL);
    if (part == NULL) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "No OTA partition found");
        return ESP_FAIL;
    }
    s_status   = OTA_STATUS_IN_PROGRESS;
    s_progress = 0;
    /* First chunk: read and validate firmware header */
    static char buf[OTA_BUF_SIZE];
    int first_len = httpd_req_recv(req, buf, OTA_MIN((int)sizeof(buf), (int)req->content_len));
    if (first_len <= 0) {
        s_status = OTA_STATUS_FAILED;
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Receive error");
        return ESP_FAIL;
    }
    esp_app_desc_t *new_desc = (esp_app_desc_t *)(buf + sizeof(esp_image_header_t) + sizeof(esp_image_segment_header_t));
    if (new_desc->magic_word != ESP_APP_DESC_MAGIC_WORD) {
        s_status = OTA_STATUS_FAILED;
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Not a valid ESP32 firmware file");
        return ESP_FAIL;
    }
    // const esp_app_desc_t *cur_desc = esp_app_get_description();
    // if (!is_version_ok(cur_desc->version, new_desc->version)) {
    //     char msg[100];
    //     snprintf(msg, sizeof(msg), "Version too old: uploading %s, current %s", new_desc->version, cur_desc->version);
    //     s_status = OTA_STATUS_VERSION_ERR;
    //     httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, msg);
    //     return ESP_FAIL;
    // }
    // ESP_LOGI(TAG, "OTA: current=%s new=%s", cur_desc->version, new_desc->version);
    /* Begin OTA, write first chunk */
    esp_ota_handle_t handle = 0;
    bool begun = false;
    int  rx    = 0;
    esp_err_t err = esp_ota_begin(part, OTA_WITH_SEQUENTIAL_WRITES, &handle);
    begun = (err == ESP_OK);
    if (err == ESP_OK) {
        err = esp_ota_write(handle, buf, first_len);
        rx  = first_len;
        s_progress = (uint8_t)(rx * 100 / req->content_len);
    }
    /* Remaining chunks */
    while (err == ESP_OK && rx < (int)req->content_len) {
        int chunk = httpd_req_recv(req, buf, OTA_MIN((int)sizeof(buf), (int)req->content_len - rx));
        if (chunk == HTTPD_SOCK_ERR_TIMEOUT) { continue; }
        if (chunk <= 0) { err = ESP_FAIL; break; }
        err = esp_ota_write(handle, buf, chunk);
        rx += chunk;
        s_progress = (uint8_t)(rx * 100 / req->content_len);
    }
    /* Finalize */
    if (err == ESP_OK) {
        err   = esp_ota_end(handle);
        begun = false;
    }
    if (err == ESP_OK) { err = esp_ota_set_boot_partition(part); }
    if (begun) { esp_ota_abort(handle); }
    if (err == ESP_OK) {
        s_status   = OTA_STATUS_SUCCESS;
        s_progress = 100;
        httpd_resp_sendstr(req, "OK");
        vTaskDelay(pdMS_TO_TICKS(1000));
        esp_deep_sleep(1000); // clean, complete shutdown and wake-up after 1 ms
        //esp_restart();
    } else {
        s_status = OTA_STATUS_FAILED;
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "OTA flash failed");
    }
    return err;
}
