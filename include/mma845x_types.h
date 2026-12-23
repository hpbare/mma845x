#ifndef MMA845X_TYPES_H_
#define MMA845X_TYPES_H_

#include <stdint.h>
#include <stddef.h>

/** @brief 7-bit I2C device addresses. */
typedef enum {
    MMA845X_I2C_ADDR_SA0_LOW  = 0x1C, /**< SA0 pin connected to VSS. */
    MMA845X_I2C_ADDR_SA0_HIGH = 0x1D  /**< SA0 pin connected to VDD. */
} MMA845x_I2cAddress;

typedef enum {
    MMA845X_TYPE_
} MMA845x_Type;

typedef enum {
    MMA845X_SYSMOD_STANDBY = 0x00,
    MMA845X_SYSMOD_WAKE    = 0x01,
    MMA845X_SYSMOD_SLEEP   = 0x02
} MMA845x_SystemMode;

typedef struct {
    float x;
    float y;
    float z;
} MMA845x_MeasurementData;

typedef struct MMA845x_PrivateHandle *MMA845x_Handle;

/** @brief Platform I2C write callback. Returns 0 on success. */
typedef int (*MMA845x_I2cWrite)(MMA845x_Handle s, const uint8_t *data, size_t len);

/** @brief Platform I2C read callback. Returns 0 on success. */
typedef int (*MMA845x_I2cRead)(MMA845x_Handle s, uint8_t *data, size_t len);

/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*MMA845x_DelayMs)(uint32_t ms);

#ifdef MMA845X_DEBUG
/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*MMA845x_LogError)(const char *error_message);
#endif /* MMA845X_DEBUG */


#endif /* MMA845X_TYPES_H_ */