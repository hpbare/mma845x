#include "mma845x_stm.h"
#include "mma845x_defs.h"
#include "mma845x_types.h"

#ifdef __has_include
#if __has_include("FreeRTOS.h") && __has_include("task.h")
#include "FreeRTOS.h"
#include "task.h"
#define MMA845X_STM_USE_FREERTOS 1
#endif
#endif /* __has_include */


static int mma845x_stm_i2c_write(MMA845x_Handle s, const uint8_t *data, size_t len) {
    MMA845x_STM_Context *ctx = (MMA845x_STM_Context *)MMA845x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle) {
        return -1;
    }
    uint32_t timeout_ms = (ctx->xfer_timeout_ms == 0) ? MMA845X_STM_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    MMA845x_I2cAddress address = MMA845x_STM_GetI2cAddress(s);
    uint16_t dev_addr   = (uint16_t)(address << 1);
    return (HAL_I2C_Master_Transmit(ctx->i2c_handle, dev_addr, (uint8_t *)data, (uint16_t)len, timeout_ms) == HAL_OK) ? 0 : -1;
}

static int mma845x_stm_i2c_write_read(MMA845x_Handle s, const uint8_t *wdata, size_t wdatalen, uint8_t *rdata, size_t rdatalen) {
    MMA845x_STM_Context *ctx = (MMA845x_STM_Context *)MMA845x_GetUserContext(s);
    if (!ctx || !ctx->i2c_handle || !wdata || !rdata || wdatalen != 1 || rdatalen == 0) {
        return -1;
    }
    uint32_t timeout_ms = (ctx->xfer_timeout_ms == 0) ? MMA845X_STM_DEFAULT_TIMEOUT_MS : ctx->xfer_timeout_ms;
    MMA845x_I2cAddress address = MMA845x_STM_GetI2cAddress(s);
    uint16_t dev_addr   = (uint16_t)(address << 1);
    return (HAL_I2C_Mem_Read(ctx->i2c_handle, dev_addr, (uint16_t)wdata[0], I2C_MEMADD_SIZE_8BIT, rdata, (uint16_t)rdatalen, timeout_ms) == HAL_OK) ? 0 : -1;
}

static void mma845x_stm_delay_ms(uint32_t ms) {
    if (ms > 0) {
#if defined(MMA845X_STM_USE_FREERTOS)
        if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING) {
            vTaskDelay(pdMS_TO_TICKS(ms) + 1);
            return;
        }
#endif
        HAL_Delay(ms);
    }
}

MMA845x_Handle MMA845x_STM_Init(const MMA845x_Config *config, MMA845x_STM_Context *context) {
    if (!config || !context || !context->i2c_handle) {
        return NULL;
    }

    MMA845x_Config core_cfg = *config;
    core_cfg.i2c_write_read  = mma845x_stm_i2c_write_read;
    core_cfg.i2c_write = mma845x_stm_i2c_write;
    core_cfg.delay_ms  = mma845x_stm_delay_ms;
    core_cfg.user_ctx  = context;
    return MMA845x_Init(&core_cfg);
}