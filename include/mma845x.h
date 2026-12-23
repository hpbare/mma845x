#ifndef MMA845X_H_
#define MMA845X_H_

#include "mma845x_types.h"

typedef enum {
    MMA845X_OK                = 0,
    MMA845X_ERROR_INVALID_ARG = -1
} MMA845x_Status;

typedef struct {
    MMA845x_I2cAddress address;      /**< I2C Address. */

    MMA845x_I2cRead  i2c_read;  /**< Platform I2C read callback. */
    MMA845x_I2cWrite i2c_write; /**< Platform I2C write callback. */
    MMA845x_DelayMs  delay_ms;  /**< Platform millisecond delay callback. */
    void *user_ctx;
#ifdef MMA845X_DEBUG
    void *log_error;
#endif /* MMA845X_DEBUG */
} MMA845x_Config;

/** 
 * @brief Initialize sensor handle.
 * @param[in] config sensor configurations.
 */
MMA845x_Handle MMA845x_Init(const MMA845x_Config *config);
void MMA845x_Destroy(MMA845x_Handle s);
MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle s, MMA845x_MeasurementData *d);

#endif /* MMA845X_H_ */