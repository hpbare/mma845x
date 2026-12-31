#ifndef MMA845X_DEFS_H_
#define MMA845X_DEFS_H_

#define MMA845X_BOOT_TIME_MS 1 /* Datasheet max value is 0.5ms. */

#define MMA845X_BIT_MASK(n)              (1u << (n))
#define MMA845X_GET_BIT(regvalue, mask)  (((regvalue) & (uint8_t)(mask)) != 0)
#define MMA845X_SET_BIT(regvalue, mask)  ((regvalue) |= (uint8_t)(mask))
#define MMA845X_CLR_BIT(regvalue, mask)  ((regvalue) &= (uint8_t)~(mask))
#define MMA845X_GET_BITS(regvalue, mask) ((regvalue) & (uint8_t)(mask))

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
    MMA845X_REGADDR_PL_COUNT         = 0x12, /**< Landscape/portrait debounce counter.            */    /*R/W*/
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

/*====================== Register Bitmasks ======================*/

/* 0x00: STATUS */
#define MMA845X_REGBMASK_STATUS_XDR        MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_STATUS_YDR        MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_STATUS_ZDR        MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_STATUS_ZYXDR      MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_STATUS_XOW        MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_STATUS_YOW        MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_STATUS_ZOW        MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_STATUS_ZYXOW      MMA845X_BIT_MASK(7)

/* 0x0B: SYSMOD */
#define MMA845X_REGBMASK_SYSMOD            (MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))

/* 0x0C: INT_SOURCE */
#define MMA845X_REGBMASK_INT_SRC_DRDY      MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_INT_SRC_FF_MT     MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_INT_SRC_PULSE     MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_INT_SRC_LNDPRT    MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_INT_SRC_TRANS     MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_INT_SRC_ASLP      MMA845X_BIT_MASK(7)

/* 0x0E: XYZ_DATA_CFG */
#define MMA845X_REGBMASK_XYZ_CFG_FS        (MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))
#define MMA845X_REGBMASK_XYZ_CFG_HPF_OUT   MMA845X_BIT_MASK(4)

/* 0x0F: HP_FILTER_CUTOFF */
#define MMA845X_REGBMASK_HPF_SEL           (MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))
#define MMA845X_REGBMASK_HPF_PULSE_LPF_EN  MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_HPF_PULSE_HPF_BYP MMA845X_BIT_MASK(5)

/* 0x10: PL_STATUS */
#define MMA845X_REGBMASK_PL_STATUS_BAFRO   MMA845X_BIT_MASK(0)
#define MMA845X_PL_STATUS_LAPO_SHIFT         1
#define MMA845X_REGBMASK_PL_STATUS_LAPO    (MMA845X_BIT_MASK(2) | MMA845X_BIT_MASK(1))
#define MMA845X_REGBMASK_PL_STATUS_LO      MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_PL_STATUS_NEWLP   MMA845X_BIT_MASK(7)

/* 0x11: PL_CFG */
#define MMA845X_REGBMASK_PL_CFG_PL_EN      MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_PL_CFG_DBCNTM     MMA845X_BIT_MASK(7)

/* 0x11: PL_CFG */
#define MMA845X_REGBMASK_PL_COUNT          (0xFF)

/* 0x13: PL_BF_ZCOMP */
#define MMA845X_REGBMASK_PL_ZLOCK          (MMA845X_BIT_MASK(2) | MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))
#define MMA845X_PL_BKFR_SHIFT                6
#define MMA845X_REGBMASK_PL_BKFR           (MMA845X_BIT_MASK(7) | MMA845X_BIT_MASK(6))

/* 0x14: P_L_THS_REG */
#define MMA845X_REGBMASK_PL_HYS            (MMA845X_BIT_MASK(2) | MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))
#define MMA845X_PL_THS_SHIFT                 3
#define MMA845X_REGBMASK_PL_THS            ((uint8_t)~(MMA845X_BIT_MASK(2) | MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0)))

/* 0x15: FF_MT_CFG */
#define MMA845X_REGBMASK_FF_MT_CFG_XEFE    MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_FF_MT_CFG_YEFE    MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_FF_MT_CFG_ZEFE    MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_FF_MT_CFG_OAE     MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_FF_MT_CFG_ELE     MMA845X_BIT_MASK(7)

/* 0x16: FF_MT_SRC */
#define MMA845X_REGBMASK_FF_MT_SRC_XHP     MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_FF_MT_SRC_XHE     MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_FF_MT_SRC_YHP     MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_FF_MT_SRC_YHE     MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_FF_MT_SRC_ZHP     MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_FF_MT_SRC_ZHE     MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_FF_MT_SRC_EA      MMA845X_BIT_MASK(7)

/* 0x17: FF_MT_THS */
#define MMA845X_REGBMASK_FF_MT_THS         ((uint8_t)~(MMA845X_BIT_MASK(7)))
#define MMA845X_REGBMASK_FF_MT_THS_DBCNTM  MMA845X_BIT_MASK(7)

/* 0x18: FF_MT_COUNT */
#define MMA845X_REGBMASK_FF_MT_COUNT       (0xFF)

/* 0x1D: TRANSIENT_CFG */
#define MMA845X_REGBMASK_TRANSIENT_CFG_HPF_BYP MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_TRANSIENT_CFG_XTEFE   MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_TRANSIENT_CFG_YTEFE   MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_TRANSIENT_CFG_ZTEFE   MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_TRANSIENT_CFG_ELE     MMA845X_BIT_MASK(4)

/* 0x1E: TRANSIENT_SRC */
#define MMA845X_REGBMASK_TRANSIENT_SRC_XPOL    MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_TRANSIENT_SRC_XTRANSE MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_TRANSIENT_SRC_YPOL    MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_TRANSIENT_SRC_YTRANSE MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_TRANSIENT_SRC_ZPOL    MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_TRANSIENT_SRC_ZTRANSE MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_TRANSIENT_SRC_EA      MMA845X_BIT_MASK(6)

/* 0x1F: TRANSIENT_THS */
#define MMA845X_REGBMASK_TRANSIENT_THS         ((uint8_t)~(MMA845X_BIT_MASK(7)))
#define MMA845X_REGBMASK_TRANSIENT_THS_DBCNTM  MMA845X_BIT_MASK(7)

/* 0x20: TRANSIENT_COUNT */
#define MMA845X_REGBMASK_TRANSIENT_COUNT       (0xFF)

/* 0x21: PULSE_CFG */
#define MMA845X_REGBMASK_PULSE_CFG_XSPEFE  MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_PULSE_CFG_XDPEFE  MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_PULSE_CFG_YSPEFE  MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_PULSE_CFG_YDPEFE  MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_PULSE_CFG_ZSPEFE  MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_PULSE_CFG_ZDPEFE  MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_PULSE_CFG_ELE     MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_PULSE_CFG_DPA     MMA845X_BIT_MASK(7)

/* 0x22: PULSE_SRC */
#define MMA845X_REGBMASK_PULSE_SRC_POLX    MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_PULSE_SRC_POLY    MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_PULSE_SRC_POLZ    MMA845X_BIT_MASK(2)
#define MMA845X_REGBMASK_PULSE_SRC_DPE     MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_PULSE_SRC_AXX     MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_PULSE_SRC_AXY     MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_PULSE_SRC_AXZ     MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_PULSE_SRC_EA      MMA845X_BIT_MASK(7)

/* 0x23-0x25: PULSE_THSX/Y/Z */
#define MMA845X_REGBMASK_PULSE_THS         ((uint8_t)~(MMA845X_BIT_MASK(7)))

/* : PULSE_TMLT */
#define MMA845X_REGBMASK_PULSE_TMLT        (0xFF)
#define MMA845X_REGBMASK_PULSE_LTCY        (0xFF)
#define MMA845X_REGBMASK_PULSE_WIND        (0xFF)

/* ASLP_COUNT */
#define MMA845X_REGBMASK_ASLP_COUNT        (0xFF)

/* 0x2A: CTRL_REG1 */
#define MMA845X_REGBMASK_CTRL_REG1_ACTIVE      MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_CTRL_REG1_F_READ      MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_CTRL_REG1_LNOISE      MMA845X_BIT_MASK(2)
#define MMA845X_CTRL_REG1_DR_SHIFT               3
#define MMA845X_REGBMASK_CTRL_REG1_DR          (MMA845X_BIT_MASK(5) | MMA845X_BIT_MASK(4) | MMA845X_BIT_MASK(3))
#define MMA845X_CTRL_REG1_ASLP_RATE_SHIFT        6
#define MMA845X_REGBMASK_CTRL_REG1_ASLP_RATE   (MMA845X_BIT_MASK(7) | MMA845X_BIT_MASK(6))

/* 0x2B: CTRL_REG2 */
#define MMA845X_REGBMASK_CTRL_REG2_MODS        (MMA845X_BIT_MASK(1) | MMA845X_BIT_MASK(0))
#define MMA845X_REGBMASK_CTRL_REG2_SLPE        MMA845X_BIT_MASK(2)
#define MMA845X_CTRL_REG2_SMODS_SHIFT            3
#define MMA845X_REGBMASK_CTRL_REG2_SMODS       (MMA845X_BIT_MASK(4) | MMA845X_BIT_MASK(3))
#define MMA845X_REGBMASK_CTRL_REG2_RST         MMA845X_BIT_MASK(6)
#define MMA845X_REGBMASK_CTRL_REG2_ST          MMA845X_BIT_MASK(7)

/* 0x2C: CTRL_REG3 */
#define MMA845X_REGBMASK_CTRL_REG3_PP_OD       MMA845X_BIT_MASK(0)
#define MMA845X_REGBMASK_CTRL_REG3_IPOL        MMA845X_BIT_MASK(1)
#define MMA845X_REGBMASK_CTRL_REG3_WAKE_FF_MT  MMA845X_BIT_MASK(3)
#define MMA845X_REGBMASK_CTRL_REG3_WAKE_PULSE  MMA845X_BIT_MASK(4)
#define MMA845X_REGBMASK_CTRL_REG3_WAKE_LNDPRT MMA845X_BIT_MASK(5)
#define MMA845X_REGBMASK_CTRL_REG3_WAKE_TRANS  MMA845X_BIT_MASK(6)

#define MMA845X_REGBMASK_OFF_X             (0xFF)
#define MMA845X_REGBMASK_OFF_Y             (0xFF)
#define MMA845X_REGBMASK_OFF_Z             (0xFF)

#endif /* MMA845X_DEFS_H_ */