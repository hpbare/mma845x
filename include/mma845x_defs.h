#ifndef MMA845X_DEFS_H_
#define MMA845X_DEFS_H_

#define MMA845X_BIT_MASK(n)        (1u << (n))
#define MMA845X_SET_BIT(reg, mask) ((reg) |= (uint8_t)(mask))
#define MMA845X_CLR_BIT(reg, mask) ((reg) &= (uint8_t)~(mask))

/** @brief MMA845x Register Address. */
typedef enum {
    MMA845X_REGADDR_STATUS           = 0x00, /**< Real time status.                               */    /*R  */
    MMA845X_REGADDR_OUT_X_MSB        = 0x01, /**< [7:0] are 8 MSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_OUT_X_LSB        = 0x02, /**< [7:4] are 4 LSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_OUT_Y_MSB        = 0x03, /**< [7:0] are 8 MSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_OUT_Y_LSB        = 0x04, /**< [7:4] are 4 LSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_OUT_Z_MSB        = 0x05, /**< [7:0] are 8 MSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_OUT_Z_LSB        = 0x06, /**< [7:4] are 4 LSBs of 12-bit sample.              */    /*R  */
    MMA845X_REGADDR_SYSMOD           = 0x0B, /**< Current System mode.                            */    /*R  */
    MMA845X_REGADDR_INT_SOURCE       = 0x0C, /**< Interrupt status.                               */    /*R  */
    MMA845X_REGADDR_WHO_AM_I         = 0x0D, /**< Device ID (0x2A).                               */    /*R  */
    MMA845X_REGADDR_XYZ_DATA_CFG     = 0x0E, /**< HPF data out and dynamic range settings.        */    /*R/W*/
    MMA845X_REGADDR_HP_FILTER_CUTOFF = 0x0F, /**< Cutoff frequency is set to 16 Hz @ 800 Hz.      */    /*R/W*/
    MMA845X_REGADDR_PL_STATUS        = 0x10, /**< Landscape/portrait orientation status.          */    /*R  */
    MMA845X_REGADDR_PL_CFG           = 0x11, /**< Landscape/portrait c/onfiguration..             */    /*R/W*/
    MMA845X_REGADDR_PL_COUNT         = 0x12, /**< Landscape/portrait debounce counter.            */    /*R  */
    MMA845X_REGADDR_PL_BF_ZCOMP      = 0x13, /**< Back/front, Z-lock trip threshold.              */    /*R  */
    MMA845X_REGADDR_P_L_THS_REG      = 0x14, /**< Portrait to landscape trip angle is 29°.        */    /*R  */
    MMA845X_REGADDR_FF_MT_CFG        = 0x15, /**< Freefall/motion functional block configuration. */    /*R/W*/
    MMA845X_REGADDR_FF_MT_SRC        = 0x16, /**< Freefall/motion event source register.          */    /*R  */
    MMA845X_REGADDR_FF_MT_THS        = 0x17, /**< Freefall/motion threshold register.             */    /*R/W*/
    MMA845X_REGADDR_FF_MT_COUNT      = 0x18, /**< Freefall/motion debounce counter.               */    /*R/W*/
    MMA845X_REGADDR_TRANSIENT_CFG    = 0x1D, /**< Transient functional block configuration.       */    /*R/W*/
    MMA845X_REGADDR_TRANSIENT_SRC    = 0x1E, /**< Transient event status register.                */    /*R  */
    MMA845X_REGADDR_TRANSIENT_THS    = 0x1F, /**< Transient event threshold.                      */    /*R/W*/
    MMA845X_REGADDR_TRANSIENT_COUNT  = 0x20, /**< Transient debounce counter.                     */    /*R/W*/
    MMA845X_REGADDR_PULSE_CFG        = 0x21, /**< ELE, Double_XYZ or Single_XYZ.                  */    /*R/W*/
    MMA845X_REGADDR_PULSE_SRC        = 0x22, /**< EA, Double_XYZ or Single_XYZ.                   */    /*R  */
    MMA845X_REGADDR_PULSE_THSX       = 0x23, /**< X pulse threshold.                              */    /*R/W*/
    MMA845X_REGADDR_PULSE_THSY       = 0x24, /**< Y pulse threshold.                              */    /*R/W*/
    MMA845X_REGADDR_PULSE_THSZ       = 0x25, /**< Z pulse threshold.                              */    /*R/W*/
    MMA845X_REGADDR_PULSE_TMLT       = 0x26, /**< Time limit for pulse.                           */    /*R/W*/
    MMA845X_REGADDR_PULSE_LTCY       = 0x27, /**< Latency time for 2nd pulse.                     */    /*R/W*/
    MMA845X_REGADDR_PULSE_WIND       = 0x28, /**< Window time for 2nd pulse.                      */    /*R/W*/
    MMA845X_REGADDR_ASLP_COUNT       = 0x29, /**< Counter setting for auto-sleep.                 */    /*R/W*/
    MMA845X_REGADDR_CTRL_REG1        = 0x2A, /**< Data rate, active mode.                         */    /*R/W*/
    MMA845X_REGADDR_CTRL_REG2        = 0x2B, /**< Sleep enable, OS modes, RST, ST.                */    /*R/W*/
    MMA845X_REGADDR_CTRL_REG3        = 0x2C, /**< Wake from sleep, IPOL, PP_OD.                   */    /*R/W*/
    MMA845X_REGADDR_CTRL_REG4        = 0x2D, /**< Interrupt enable register.                      */    /*R/W*/
    MMA845X_REGADDR_CTRL_REG5        = 0x2E, /**< Interrupt pin (INT1/INT2) map.                  */    /*R/W*/
    MMA845X_REGADDR_OFF_X            = 0x2F, /**< X-axis offset adjust.                           */    /*R/W*/
    MMA845X_REGADDR_OFF_Y            = 0x30, /**< Y-axis offset adjust.                           */    /*R/W*/
    MMA845X_REGADDR_OFF_Z            = 0x31, /**< Z-axis offset adjust.                           */    /*R/W*/
} MMA845x_RegisterAddress;

#endif /* MMA845X_DEFS_H_ */