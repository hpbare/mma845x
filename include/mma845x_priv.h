#ifndef MMA845X_PRIV_H_
#define MMA845X_PRIV_H_

#include "mma845x_types.h"

struct MMA845x_PrivateHandle {
    MMA845x_I2cAddress   address;
    MMA845x_DeviceId     device_id;
    MMA845x_I2cWriteRead i2c_write_read; /**< Platform I2C write and read callback. */
    MMA845x_I2cWrite     i2c_write;      /**< Platform I2C write callback. */
    MMA845x_DelayMs      delay_ms;       /**< Platform millisecond delay callback. */
    void                 *user_ctx;
#ifdef MMA845X_DEBUG
    void (*log_error)(const char *message); /**< Log error function for debugging */
#endif /* MMA845X_DEBUG */
};

#endif /* MMA845X_PRIV_H_ */