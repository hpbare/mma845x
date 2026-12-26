#ifndef MMA845X_PRIV_H_
#define MMA845X_PRIV_H_

#include "mma845x_types.h"

struct MMA845x_PrivateHandle {
    MMA845x_I2cAddress address;
    struct {
        struct {
            uint8_t XDR:       1;
            uint8_t YDR:       1;
            uint8_t ZDR:       1;
            uint8_t ZYXDR:     1;
            uint8_t XOW:       1;
            uint8_t YOW:       1;
            uint8_t ZOW:       1;
            uint8_t ZYXOW:     1;
        } status;

        struct {
            uint8_t ACTIVE:    1;
            uint8_t F_READ:    1;
            uint8_t LNOISE:    1;
            uint8_t DR:        3;
            uint8_t ASLP_RATE: 2;
        } ctrl_reg1;

        struct {
            uint8_t FS:        2; /* Full-scale range. */
            uint8_t OFF_23:    2; /* Bit 2, 3 is off. */
            uint8_t HPF_OUT:   1; /* High-pass filter output. */
        } xyz_data_cfg;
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