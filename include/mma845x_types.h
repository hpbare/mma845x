#ifndef MMA845X_TYPES_H_
#define MMA845X_TYPES_H_

#include <stdint.h>
#include <stddef.h>

#define MMA845X_ACCEL_G(raw)

/** @brief 7-bit I2C device addresses. */
typedef enum {
    MMA845X_I2C_ADDR_SA0_LOW  = 0x1C, /**< SA0 pin connected to VSS. */
    MMA845X_I2C_ADDR_SA0_HIGH = 0x1D  /**< SA0 pin connected to VDD. */
} MMA845x_I2cAddress;

/** @brief Sensor System Mode. */
typedef enum {
    MMA845X_SYSMODE_STANDBY = 0x00,
    MMA845X_SYSMODE_WAKE    = 0x01,
    MMA845X_SYSMODE_SLEEP   = 0x02,
    MMA845X_SYSMODE_INVALID
} MMA845x_SystemMode;

/** @brief Sensor Measurement Mode. */
typedef enum {
    MMA845X_MEASMODE_LOWPOWER = 0x00,
    MMA845X_MEASMODE_HIGHRES  = 0x01,
} MMA845x_MeasurementMode;

/** @brief MMA845X device ID. */
typedef enum {
    MMA845X_DEVICEID_MMA8451 = 0x1A,
    MMA845X_DEVICEID_MMA8452 = 0x2A,
    MMA845X_DEVICEID_MMA8453 = 0x3A,
    MMA845X_DEVICEID_NONE
} MMA845x_DeviceId;

/** @brief Sensor Full-scale Range. */
typedef enum {
    MMA845X_FSRANGE_2G = 0x00,
    MMA845X_FSRANGE_4G = 0x01,
    MMA845X_FSRANGE_8G = 0x02,
    MMA845X_FSRANGE_RESERVED = 0x03
} MMA845x_FullScaleRange;

/** @brief Sensor High-pass Filter Cutoff. */
typedef enum {
    MMA845X_HPFCUTOFF_0    = 0x00,
    MMA845X_HPFCUTOFF_1    = 0x01,
    MMA845X_HPFCUTOFF_2    = 0x02,
    MMA845X_HPFCUTOFF_3    = 0x03,
    MMA845X_HPFCUTOFF_NONE = 0xFF,
} MMA845x_HpfCutoff;

/** @brief Sensor Measurement Data. */
typedef struct {
    float x_g;
    float y_g;
    float z_g;
} MMA845x_MeasurementData;

typedef struct MMA845x_PrivateHandle *MMA845x_Handle;

/** @brief Platform I2C write callback. Returns 0 on success. */
typedef int (*MMA845x_I2cWrite)(MMA845x_Handle s, const uint8_t *data, size_t len);

/** @brief Platform I2C read callback. Returns 0 on success. */
typedef int (*MMA845x_I2cRead)(MMA845x_Handle s, uint8_t *data, size_t len);

/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*MMA845x_DelayMs)(uint32_t ms);

#endif /* MMA845X_TYPES_H_ */