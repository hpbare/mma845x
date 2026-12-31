#ifndef MMA845X_TYPES_H_
#define MMA845X_TYPES_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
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
    MMA845X_HPFCUTOFF_3    = 0x03,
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

/** @brief Auto-wake sample frequency when the device is in sleep mode. */
typedef enum {
    MMA845X_ASLPRATE_0 = 0x00,  /**< Freq: 50Hz.   */
    MMA845X_ASLPRATE_1 = 0x01,  /**< Freq: 12.5Hz. */
    MMA845X_ASLPRATE_2 = 0x02,  /**< Freq: 6.25Hz. */
    MMA845X_ASLPRATE_3 = 0x03   /**< Freq: 1.56Hz. */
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
    uint8_t NEWLP: 1; /**< Landscape/portrait status change flag.                                                         0: No change, 1: BAFRO and/or LAPO and/or Z-tilt lockout value has changed. Default value: 0. */
    uint8_t LO:    1; /**< Z-tilt angle lockout.                                                                          0: Lockout condition has not been detected. 1: Z-tilt lockout trip angle has been exceeded. Lockout has been detected. Default value: 0. */
    uint8_t LAPO:  2; /**< The default power up state is BAFRO = 0, LAPO = 0, and LO = 0. Landscape/portrait orientation.  00: Portrait up: Equipment standing vertically in the normal orientation. 01: Portrait down: Equipment standing vertically in the inverted orientation. 10: Landscape right: Equipment is in landscape mode to the right. 11: Landscape left: Equipment is in landscape mode to the left. Default value: 00. */
    uint8_t BAFRO: 1; /**< Back or front orientation.                                                                     0: Front: Equipment is in the front facing orientation. 1: Back: Equipment is in the back facing orientation. Default value: 0. */
} MMA845x_PortraitLandscape;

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

// Just overthinking..
// /** @brief Register bitfield layout. */
// typedef struct {
//     union {
//         uint8_t raw;

//         struct {
//             uint8_t XDR   : 1;
//             uint8_t YDR   : 1;
//             uint8_t ZDR   : 1;
//             uint8_t ZYXDR : 1;
//             uint8_t XOW   : 1;
//             uint8_t YOW   : 1;
//             uint8_t ZOW   : 1;
//             uint8_t ZYXOW : 1;
//         } STATUS; /* 0x00 */

//         uint8_t OUT_X_MSB; /* 0x01 */

//         struct {
//             uint8_t _res0 : 4;
//             uint8_t XD    : 4;
//         } OUT_X_LSB; /* 0x02 */

//         uint8_t OUT_Y_MSB; /* 0x03 */

//         struct {
//             uint8_t _res0 : 4;
//             uint8_t YD    : 4;
//         } OUT_Y_LSB; /* 0x04 */

//         uint8_t OUT_Z_MSB; /* 0x05 */

//         struct {
//             uint8_t _res0 : 4;
//             uint8_t ZD    : 4;
//         } OUT_Z_LSB; /* 0x06 */

//         struct {
//             uint8_t SYSMOD : 2;
//             uint8_t _res2  : 6;
//         } SYSMOD; /* 0x0B */

//         struct {
//             uint8_t SRC_DRDY   : 1;
//             uint8_t _res1      : 1;
//             uint8_t SRC_FF_MT  : 1;
//             uint8_t SRC_PULSE  : 1;
//             uint8_t SRC_LNDPRT : 1;
//             uint8_t SRC_TRANS  : 1;
//             uint8_t _res6      : 1;
//             uint8_t SRC_ASLP   : 1;
//         } INT_SOURCE; /* 0x0C */

//         uint8_t WHO_AM_I; /* 0x0D */

//         struct {
//             uint8_t FS      : 2;
//             uint8_t _res2   : 2;
//             uint8_t HPF_OUT : 1;
//             uint8_t _res5   : 3;
//         } XYZ_DATA_CFG; /* 0x0E */

//         struct {
//             uint8_t SEL           : 2;
//             uint8_t _res2         : 2;
//             uint8_t PULSE_LPF_EN  : 1;
//             uint8_t PULSE_HPF_BYP : 1;
//             uint8_t _res6         : 2;
//         } HP_FILTER_CUTOFF; /* 0x0F */

//         struct {
//             uint8_t BAFRO : 1;
//             uint8_t LAPO  : 2;
//             uint8_t _res3 : 3;
//             uint8_t LO    : 1;
//             uint8_t NEWLP : 1;
//         } PL_STATUS; /* 0x10 */

//         struct {
//             uint8_t _res0  : 6;
//             uint8_t PL_EN  : 1;
//             uint8_t DBCNTM : 1;
//         } PL_CFG; /* 0x11 */

//         uint8_t PL_COUNT; /* 0x12 */

//         struct {
//             uint8_t ZLOCK : 3;
//             uint8_t _res3 : 3;
//             uint8_t BKFR  : 2;
//         } PL_BF_ZCOMP; /* 0x13 */

//         struct {
//             uint8_t HYS    : 3;
//             uint8_t PL_THS : 5;
//         } P_L_THS_REG; /* 0x14 */

//         struct {
//             uint8_t _res0 : 3;
//             uint8_t XEFE  : 1;
//             uint8_t YEFE  : 1;
//             uint8_t ZEFE  : 1;
//             uint8_t OAE   : 1;
//             uint8_t ELE   : 1;
//         } FF_MT_CFG; /* 0x15 */

//         struct {
//             uint8_t XHP   : 1;
//             uint8_t XHE   : 1;
//             uint8_t YHP   : 1;
//             uint8_t YHE   : 1;
//             uint8_t ZHP   : 1;
//             uint8_t ZHE   : 1;
//             uint8_t _res6 : 1;
//             uint8_t EA    : 1;
//         } FF_MT_SRC; /* 0x16 */

//         struct {
//             uint8_t THS    : 7;
//             uint8_t DBCNTM : 1;
//         } FF_MT_THS; /* 0x17 */

//         uint8_t FF_MT_COUNT; /* 0x18 */

//         struct {
//             uint8_t HPF_BYP : 1;
//             uint8_t XTEFE   : 1;
//             uint8_t YTEFE   : 1;
//             uint8_t ZTEFE   : 1;
//             uint8_t ELE     : 1;
//             uint8_t _res5   : 3;
//         } TRANSIENT_CFG; /* 0x1D */

//         struct {
//             uint8_t X_TRANS_POL : 1;
//             uint8_t XTRANSE     : 1;
//             uint8_t Y_TRANS_POL : 1;
//             uint8_t YTRANSE     : 1;
//             uint8_t Z_TRANS_POL : 1;
//             uint8_t ZTRANSE     : 1;
//             uint8_t EA          : 1;
//             uint8_t _res7       : 1;
//         } TRANSIENT_SRC; /* 0x1E */

//         struct {
//             uint8_t THS    : 7;
//             uint8_t DBCNTM : 1;
//         } TRANSIENT_THS; /* 0x1F */

//         uint8_t TRANSIENT_COUNT; /* 0x20 */

//         struct {
//             uint8_t XSPEFE : 1;
//             uint8_t XDPEFE : 1;
//             uint8_t YSPEFE : 1;
//             uint8_t YDPEFE : 1;
//             uint8_t ZSPEFE : 1;
//             uint8_t ZDPEFE : 1;
//             uint8_t ELE    : 1;
//             uint8_t DPA    : 1;
//         } PULSE_CFG; /* 0x21 */

//         struct {
//             uint8_t POL_X : 1;
//             uint8_t POL_Y : 1;
//             uint8_t POL_Z : 1;
//             uint8_t DPE   : 1;
//             uint8_t AX_X  : 1;
//             uint8_t AX_Y  : 1;
//             uint8_t AX_Z  : 1;
//             uint8_t EA    : 1;
//         } PULSE_SRC; /* 0x22 */

//         struct {
//             uint8_t THSX  : 7;
//             uint8_t _res7 : 1;
//         } PULSE_THSX; /* 0x23 */

//         struct {
//             uint8_t THSY  : 7;
//             uint8_t _res7 : 1;
//         } PULSE_THSY; /* 0x24 */

//         struct {
//             uint8_t THSZ  : 7;
//             uint8_t _res7 : 1;
//         } PULSE_THSZ; /* 0x25 */

//         uint8_t PULSE_TMLT; /* 0x26 */
//         uint8_t PULSE_LTCY; /* 0x27 */
//         uint8_t PULSE_WIND; /* 0x28 */
//         uint8_t ASLP_COUNT; /* 0x29 */

//         struct {
//             uint8_t ACTIVE    : 1;
//             uint8_t F_READ    : 1;
//             uint8_t LNOISE    : 1;
//             uint8_t DR        : 3;
//             uint8_t ASLP_RATE : 2;
//         } CTRL_REG1; /* 0x2A */

//         struct {
//             uint8_t MODS  : 2;
//             uint8_t SLPE  : 1;
//             uint8_t SMODS : 2;
//             uint8_t _res5 : 1;
//             uint8_t RST   : 1;
//             uint8_t ST    : 1;
//         } CTRL_REG2; /* 0x2B */

//         struct {
//             uint8_t PP_OD       : 1;
//             uint8_t IPOL        : 1;
//             uint8_t _res2       : 1;
//             uint8_t WAKE_FF_MT  : 1;
//             uint8_t WAKE_PULSE  : 1;
//             uint8_t WAKE_LNDPRT : 1;
//             uint8_t WAKE_TRANS  : 1;
//             uint8_t _res7       : 1;
//         } CTRL_REG3; /* 0x2C */

//         struct {
//             uint8_t INT_EN_DRDY   : 1;
//             uint8_t _res1         : 1;
//             uint8_t INT_EN_FF_MT  : 1;
//             uint8_t INT_EN_PULSE  : 1;
//             uint8_t INT_EN_LNDPRT : 1;
//             uint8_t INT_EN_TRANS  : 1;
//             uint8_t _res6         : 1;
//             uint8_t INT_EN_ASLP   : 1;
//         } CTRL_REG4; /* 0x2D */

//         struct {
//             uint8_t INT_CFG_DRDY   : 1;
//             uint8_t _res1          : 1;
//             uint8_t INT_CFG_FF_MT  : 1;
//             uint8_t INT_CFG_PULSE  : 1;
//             uint8_t INT_CFG_LNDPRT : 1;
//             uint8_t INT_CFG_TRANS  : 1;
//             uint8_t _res6          : 1;
//             uint8_t INT_CFG_ASLP   : 1;
//         } CTRL_REG5; /* 0x2E */

//         uint8_t OFF_X; /* 0x2F */
//         uint8_t OFF_Y; /* 0x30 */
//         uint8_t OFF_Z; /* 0x31 */
//     };
// } MMA845x_RegisterBitMask;









#endif /* MMA845X_TYPES_H_ */