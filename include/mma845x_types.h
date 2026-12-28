#ifndef MMA845X_TYPES_H_
#define MMA845X_TYPES_H_

#include <stdint.h>
#include <stddef.h>
#include "mma845x_defs.h"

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

/** @brief Sensor Power Mode. */
typedef enum {
    MMA845X_PMODE_NORMAL        = 0x00,
    MMA845X_PMODE_LOWNOISEPOWER = 0x01,
    MMA845X_PMODE_HIGHRES       = 0x02,
    MMA845X_PMODE_LOWPOWER      = 0x03,
} MMA845x_PowerMode;
#define MMA845X_PMODE_MASK      0x03
#define MMA845X_PMODESLEEP_MASK 0x18

typedef enum {
    MMA845X_DS_PUSHPULL  = 0x00,
    MMA845X_DS_OPENDRAIN = 0x01
} MMA845x_DrainSelection;

typedef enum {
    MMA845X_IPOL_ACTIVELOW  = 0x00,
    MMA845X_IPOL_ACTIVEHIGH = 0x01
} MMA845x_InterruptPolarity;

/** @brief Interrupt source bitmasks (CTRL_REG4, CTRL_REG5, INT_SOURCE). */
typedef enum {
    MMA845X_INTSOURCE_DRDY   = MMA845X_BIT_MASK(0), /**< Data-ready interrupt. */
    MMA845X_INTSOURCE_FF_MT  = MMA845X_BIT_MASK(2), /**< Freefall/motion interrupt. */
    MMA845X_INTSOURCE_PULSE  = MMA845X_BIT_MASK(3), /**< Pulse detection interrupt. */
    MMA845X_INTSOURCE_LNDPRT = MMA845X_BIT_MASK(4), /**< Orientation (portrait/landscape) interrupt. */
    MMA845X_INTSOURCE_TRANS  = MMA845X_BIT_MASK(5), /**< Transient interrupt. */
    MMA845X_INTSOURCE_ASLP   = MMA845X_BIT_MASK(7)  /**< Auto-sleep/wake interrupt. */
} MMA845x_InterruptSource;
#define MMA845X_INTSOURCE_ALL_MASK (MMA845X_INTSOURCE_DRDY | MMA845X_INTSOURCE_FF_MT | MMA845X_INTSOURCE_PULSE | MMA845X_INTSOURCE_LNDPRT | MMA845X_INTSOURCE_TRANS | MMA845X_INTSOURCE_ASLP)

/** @brief Interrupt output pin selection (CTRL_REG5). */
typedef enum {
    MMA845X_INT_PIN_INT2 = 0x00, /**< Route interrupt to INT2 pin (default). */
    MMA845X_INT_PIN_INT1 = 0x01  /**< Route interrupt to INT1 pin. */
} MMA845x_InterruptPin;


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
    // MMA845X_HPFCUTOFF_NONE = 0xFF,
} MMA845x_HpfCutoff;

typedef enum {
    MMA845X_DR_0 = 0x00,    /**< ODR: 800  Hz, Period: 1.25 ms. */
    MMA845X_DR_1 = 0x01,    /**< ODR: 400  Hz, Period: 2.5  ms. */
    MMA845X_DR_2 = 0x02,    /**< ODR: 200  Hz, Period: 5    ms. */
    MMA845X_DR_3 = 0x03,    /**< ODR: 100  Hz, Period: 10   ms. */
    MMA845X_DR_4 = 0x04,    /**< ODR: 50   Hz, Period: 20   ms. */
    MMA845X_DR_5 = 0x05,    /**< ODR: 12.5 Hz, Period: 80   ms. */
    MMA845X_DR_6 = 0x06,    /**< ODR: 6.25 Hz, Period: 160  ms. */
    MMA845X_DR_7 = 0x07     /**< ODR: 1.56 Hz, Period: 640  ms. */
} MMA845x_DataRateSelection;
#define MMA845X_DR_MASK MMA845X_REGBITMASK_CTRL1_DR

/** @brief Auto-wake sample frequency when the device is in sleep mode. */
typedef enum {
    MMA845X_ASLPRATE_0 = 0x00,  /**< Freq: 50Hz.   */
    MMA845X_ASLPRATE_1 = 0x01,  /**< Freq: 12.5Hz. */
    MMA845X_ASLPRATE_2 = 0x02,  /**< Freq: 6.25Hz. */
    MMA845X_ASLPRATE_3 = 0x03   /**< Freq: 1.56Hz. */
} MMA845x_SleepModeRate;
#define MMA845X_ASLPRATE_MASK MMA845X_REGBITMASK_CTRL1_ASLP_RATE

typedef enum {
    MMA845X_DEBOUNCE_DECREMENT = 0x00,
    MMA845X_DEBOUNCE_CLEAR = 0x01
} MMA845x_DebounceMode;

typedef struct {
    uint8_t NEWLP: 1;
    uint8_t LO:    1;
    uint8_t LAPO:  2;
    uint8_t BAFRO: 1;
} MMA845x_Orientation;


/** @brief Sensor Measurement Data. */
typedef struct {
    float x_g;
    float y_g;
    float z_g;
} MMA845x_MeasurementData;

typedef struct MMA845x_PrivateHandle *MMA845x_Handle;

/** @brief Platform I2C write callback. Returns 0 on success. */
typedef int (*MMA845x_I2cWrite)(MMA845x_Handle s, const uint8_t *wdata, size_t wdatalen);

/** @brief Platform I2C write and read callback (Repeated Start). Returns 0 on success. */
typedef int (*MMA845x_I2cWriteRead)(MMA845x_Handle s, const uint8_t *wdata, size_t wdatalen, uint8_t *rdata, size_t rdatalen);

/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*MMA845x_DelayMs)(uint32_t ms);

#endif /* MMA845X_TYPES_H_ */