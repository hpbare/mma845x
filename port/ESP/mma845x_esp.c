#include "mma845x_esp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static int _mma845x_esp_i2c_write(MMA845x_Handle s, const uint8_t *data, size_t len) {
    MMA845x_ESP_Context *ctx = (MMA845x_ESP_Context *)MMA845x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle) {
        return -1;
    }
    int timeout_ms = (ctx->xfer_timeout_ms == 0) ? MMA845X_ESP_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    return (i2c_master_transmit(ctx->i2c_handle, data, len, timeout_ms) == ESP_OK) ? 0 : -1;
}

static int _mma845x_esp_i2c_write_read(MMA845x_Handle s, const uint8_t *wdata, size_t wdatalen, uint8_t *rdata, size_t rdatalen) {
    MMA845x_ESP_Context *ctx = (MMA845x_ESP_Context *)MMA845x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle) {
        return -1;
    }
    int timeout_ms = (ctx->xfer_timeout_ms == 0) ? MMA845X_ESP_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    return (i2c_master_transmit_receive(ctx->i2c_handle, wdata, wdatalen, rdata, rdatalen, timeout_ms) == ESP_OK) ? 0 : -1;
}

static void _mma845x_esp_delay_ms(uint32_t ms) {
    if (ms > 0) {
        vTaskDelay(pdMS_TO_TICKS(ms) + 1u);
    }
}

MMA845x_Handle MMA845x_ESP_Init(const MMA845x_Config *config, MMA845x_ESP_Context *ctx) {
    if (!config || !ctx || !ctx->i2c_handle) {
        return NULL;
    }

    MMA845x_Config core_cfg = *config;
    core_cfg.i2c_write_read = _mma845x_esp_i2c_write_read;
    core_cfg.i2c_write      = _mma845x_esp_i2c_write;
    core_cfg.delay_ms       = _mma845x_esp_delay_ms;
    core_cfg.user_ctx       = ctx;

    return MMA845x_Init(&core_cfg);
}