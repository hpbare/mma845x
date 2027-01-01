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
    MMA845X_PMODE_LOWPOWER      = 0x03
} MMA845x_PowerMode;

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
    MMA845X_INTSOURCE_LNDPRT = MMA845X_BIT_MASK(4), /**< Portrait/landscape interrupt. */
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
    MMA845X_FSRANGE_RESERVED
} MMA845x_FullScaleRange;

/** @brief Sensor High-pass Filter Cutoff. */
typedef enum {
    MMA845X_HPFCUTOFF_0    = 0x00,
    MMA845X_HPFCUTOFF_1    = 0x01,
    MMA845X_HPFCUTOFF_2    = 0x02,
    MMA845X_HPFCUTOFF_3    = 0x03
} MMA845x_HpfCutoff;

typedef enum {
    MMA845X_DR_800HZ  = 0x00,    /**< ODR: 800  Hz, Period: 1.25 ms. */
    MMA845X_DR_400HZ  = 0x01,    /**< ODR: 400  Hz, Period: 2.5  ms. */
    MMA845X_DR_200HZ  = 0x02,    /**< ODR: 200  Hz, Period: 5    ms. */
    MMA845X_DR_100HZ  = 0x03,    /**< ODR: 100  Hz, Period: 10   ms. */
    MMA845X_DR_50HZ   = 0x04,    /**< ODR: 50   Hz, Period: 20   ms. */
    MMA845X_DR_12_5HZ = 0x05,    /**< ODR: 12.5 Hz, Period: 80   ms. */
    MMA845X_DR_6_25HZ = 0x06,    /**< ODR: 6.25 Hz, Period: 160  ms. */
    MMA845X_DR_1_56HZ = 0x07     /**< ODR: 1.56 Hz, Period: 640  ms. */
} MMA845x_DataRateSelection;

/** @brief Auto-wake sample frequency when the device is in sleep mode. */
typedef enum {
    MMA845X_ASLPRATE_50HZ   = 0x00,  /**< Freq: 50Hz.   */
    MMA845X_ASLPRATE_12_5HZ = 0x01,  /**< Freq: 12.5Hz. */
    MMA845X_ASLPRATE_6_25HZ = 0x02,  /**< Freq: 6.25Hz. */
    MMA845X_ASLPRATE_1_56HZ = 0x03   /**< Freq: 1.56Hz. */
} MMA845x_SleepModeRate;

typedef enum {
    MMA845X_DCMODE_DECREMENT = 0x00,
    MMA845X_DCMODE_CLEAR     = 0x01
} MMA845x_DebounceCounterMode;

#define MMA845X_FFMT_THRESHOLD_MIN 0x00
#define MMA845X_FFMT_THRESHOLD_MAX 0x7F
#define MMA845X_TRANSIENT_THRESHOLD_MIN 0x00
#define MMA845X_TRANSIENT_THRESHOLD_MAX 0x7F
#define MMA845X_PULSE_THRESHOLD_MIN 0x00
#define MMA845X_PULSE_THRESHOLD_MAX 0x7F

typedef enum {
    MMA845X_FFMT_DLOGIC_FREEFALL = 0,
    MMA845X_FFMT_DLOGIC_MOTION   = 1
} MMA845x_FreefallMotionDetectionLogic;

/** @brief Portrait/Landscape status flags (PL_STATUS). */
typedef struct {
    uint8_t NEWLP:  1; /**< Landscape/portrait status change flag.                                                         0: No change, 1: BAFRO and/or LAPO and/or Z-tilt lockout value has changed. Default value: 0. */
    uint8_t LO:     1; /**< Z-tilt angle lockout.                                                                          0: Lockout condition has not been detected. 1: Z-tilt lockout trip angle has been exceeded. Lockout has been detected. Default value: 0. */
    uint8_t _res543:3; /**< Reserved. */
    uint8_t LAPO:   2; /**< The default power up state is BAFRO = 0, LAPO = 0, and LO = 0. Landscape/portrait orientation.  00: Portrait up: Equipment standing vertically in the normal orientation. 01: Portrait down: Equipment standing vertically in the inverted orientation. 10: Landscape right: Equipment is in landscape mode to the right. 11: Landscape left: Equipment is in landscape mode to the left. Default value: 00. */
    uint8_t BAFRO:  1; /**< Back or front orientation.                                                                     0: Front: Equipment is in the front facing orientation. 1: Back: Equipment is in the back facing orientation. Default value: 0. */
} MMA845x_PortraitLandscapeStatus;

/** @brief Freefall/Motion event source flags (FF_MT_SRC). */
typedef struct {
    uint8_t EA:    1; /**< Event active flag.      0: No event flag has been asserted; 1: One or more event flag has been asserted.    See the description of the OAE bit to determine the effect of the 3-axis event flags on the EA bit. Default value: 0. */
    uint8_t _res6: 1; /**< Reserved. */
    uint8_t ZHE:   1; /**< Z-motion flag.          0: No Z-motion event detected,      1: Z motion has been detected.  This bit reads always zero if the ZEFE control bit is set to zero. Default value: 0. */
    uint8_t ZHP:   1; /**< Z-motion polarity flag. 0: Z event was positive g,          1: Z event was negative g.      This bit read always zero if the ZEFE control bit is set to zero. Default value: 0. */
    uint8_t YHE:   1; /**< Y-motion flag.          0: No Y-motion event detected,      1: Y motion has been detected.  This bit read always zero if the YEFE control bit is set to zero. Default value: 0. */
    uint8_t YHP:   1; /**< Y-motion polarity flag. 0: Y event detected was positive g, 1: Y event was negative g.      This bit reads always zero if the YEFE control bit is set to zero. Default value: 0. */
    uint8_t XHE:   1; /**< X-motion flag.          0: No X-motion event detected,      1: X motion has been detected.  This bit reads always zero if the XEFE control bit is set to zero. Default value: 0. */
    uint8_t XHP:   1; /**< X-motion polarity flag. 0: X event was positive g,          1: X event was negative g.      This bit reads always zero if the XEFE control bit is set to zero. Default value: 0. */
} MMA845x_FreefallMotionStatus;

/** @brief Transient event source flags (TRANSIENT_SRC). */
typedef struct {
    uint8_t _res7:       1;  /**< Reserved. */
    uint8_t EA:          1;  /**< Event active flag.                                      0: No event flag has been asserted; 1: One or more event flag has been asserted. Default value: 0. */
    uint8_t ZTRANSE:     1;  /**< Z-transient event.                                      0: No interrupt,                    1: Z-transient acceleration greater than the value of TRANSIENT_THS event has occurred. Default value: 0. */
    uint8_t Z_Trans_Pol: 1;  /**< Polarity of Z-transient event that triggered interrupt. 0: Z event was positive g,          1: Z event was negative g. Default value: 0. */
    uint8_t YTRANSE:     1;  /**< Y-transient event.                                      0: no interrupt,                    1: Y-transient acceleration greater than the value of TRANSIENT_THS event has occurred. Default value: 0. */
    uint8_t Y_Trans_Pol: 1;  /**< Polarity of Y-transient event that triggered interrupt. 0: Y event was positive g,          1: Y event was negative g. Default value: 0. */
    uint8_t XTRANSE:     1;  /**< X-transient event.                                      0: No interrupt,                    1: X-transient acceleration greater than the value of TRANSIENT_THS event has occurred. Default value: 0. */
    uint8_t X_Trans_Pol: 1;  /**< Polarity of X-transient event that triggered interrupt. 0: X event was positive g,          1: X event was negative g. Default value: 0. */
} MMA845x_TransientStatus;

/** @brief Pulse event source flags (PULSE_SRC). */
typedef struct {
    uint8_t EA:   1; /**< Event active flag.                 (0: No interrupt has been generated;                   1: One or more interrupt events have been generated). Default value: 0. */
    uint8_t AxZ:  1; /**< Z-axis event.                      (0: No interrupt;                                      1: Z-axis event has occurred). Default value: 0. */
    uint8_t AxY:  1; /**< Y-axis event.                      (0: No interrupt;                                      1: Y-axis event has occurred). Default value: 0. */
    uint8_t AxX:  1; /**< X-axis event.                      (0: No interrupt;                                      1: X-axis event has occurred). Default value: 0. */
    uint8_t DPE:  1; /**< Double pulse on first event.       (0: Single-pulse event triggered interrupt;            1: Double pulse event triggered interrupt). Default value: 0. */
    uint8_t PolZ: 1; /**< Pulse polarity of Z-axis event.    (0: Pulse event that triggered interrupt was positive; 1: Pulse event that triggered interrupt was negative). Default value: 0. */
    uint8_t PolY: 1; /**< Pulse polarity of Y-axis event.    (0: Pulse event that triggered interrupt was positive; 1: Pulse event that triggered interrupt was negative). Default value: 0. */
    uint8_t PolX: 1; /**< Pulse polarity of X-axis event.    (0: Pulse event that triggered interrupt was positive; 1: Pulse event that triggered interrupt was negative). Default value: 0. */
} MMA845x_PulseStatus;


/** @brief Axis selection bitmask. */
typedef enum {
    MMA845X_AXIS_X   = MMA845X_BIT_MASK(0),
    MMA845X_AXIS_Y   = MMA845X_BIT_MASK(1),
    MMA845X_AXIS_Z   = MMA845X_BIT_MASK(2),
    MMA845X_AXIS_ALL = (MMA845X_AXIS_X | MMA845X_AXIS_Y | MMA845X_AXIS_Z)
} MMA845x_Axis;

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