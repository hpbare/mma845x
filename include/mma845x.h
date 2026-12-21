#ifndef MMA845X_H_
#define MMA845X_H_

#include "mma845x_types.h"

typedef enum {
    MMA845X_OK = 0x00,
} MMA845x_Status;

typedef struct {
    MMA845x_I2cAddress address;      /**< I2C Address. */

    SHT3x_I2cRead         i2c_read;  /**< Platform I2C read callback. */
    SHT3x_I2cWrite        i2c_write; /**< Platform I2C write callback. */
    SHT3x_DelayMs         delay_ms;  /**< Platform millisecond delay callback. */
} MMA845x_Config;

#endif /* MMA845X_H_ */