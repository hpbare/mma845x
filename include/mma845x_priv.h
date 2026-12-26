#ifndef MMA845X_PRIV_H_
#define MMA845X_PRIV_H_

#include "mma845x_types.h"

struct MMA845x_PrivateHandle {
    MMA845x_I2cAddress address;
    struct {
        uint8_t status;       /**< Cached STATUS (0x00) register value. */
        uint8_t ctrl_reg1;    /**< Cached CTRL_REG1 (0x2A) register value. */
        uint8_t xyz_data_cfg; /**< Cached XYZ_DATA_CFG (0x0E) register value. */
    } regs;

    MMA845x_I2cWriteRead i2c_write_read; /**< Platform I2C write and read callback. */
    MMA845x_I2cWrite     i2c_write;      /**< Platform I2C write callback. */
    MMA845x_DelayMs      delay_ms;       /**< Platform millisecond delay callback. */
    void                 *user_ctx;
#ifdef MMA845X_DEBUG
    void (*log_error)(const char *message); /**< Log error function for debugging */
#endif /* MMA845X_DEBUG */
};

#endif /* MMA845X_PRIV_H_ */