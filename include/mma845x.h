#ifndef MMA845X_H_
#define MMA845X_H_

#include "mma845x_types.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Status code. */
typedef enum {
    MMA845X_OK                = 0,
    MMA845X_ERROR_I2C         = -1,
    MMA845X_ERROR_INVALID_ARG = -2,
    MMA845X_FAIL              = -3
} MMA845x_Status;

/** @brief Sensor configurations. */
typedef struct {
    MMA845x_I2cAddress  address;          /**< I2C Address. */
    MMA845x_I2cWrite    i2c_write;        /**< Platform I2C write callback. */
    MMA845x_I2cWriteRead i2c_write_read; /**< Platform I2C write then read callback. */
    MMA845x_DelayMs     delay_ms;         /**< Platform millisecond delay callback. */
    void                *user_ctx;        /**< User context. */
#ifdef MMA845X_DEBUG
    void (*log_error)(const char *message);
#endif /* MMA845X_DEBUG */
} MMA845x_Config;

/** 
 * @brief Initialize sensor handle.
 * @param[in] config sensor configurations.
 */
MMA845x_Handle MMA845x_Init(const MMA845x_Config *config);

/** @brief Free resources associated with a sensor handle. */
void MMA845x_Destroy(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_INT_SOURCE ================*/

/**
 * @brief Read pending interrupt source flags.
 * @note Register: INT_SOURCE.
 */
MMA845x_Status MMA845x_GetInterruptSource(MMA845x_Handle mma845x, uint8_t *source);

/**
 * @brief Check whether the Auto-Sleep/Wake interrupt is pending.
 * @note Register: INT_SOURCE.SRC_ASLP.
 */
bool MMA845x_IsAutoSleepWakeInterruptPending(MMA845x_Handle mma845x);

/**
 * @brief Check whether the Transient interrupt is pending.
 * @note Register: INT_SOURCE.SRC_TRANS.
 */
bool MMA845x_IsTransientInterruptPending(MMA845x_Handle mma845x);

/**
 * @brief Check whether the Portrait/Landscape interrupt is pending.
 * @note Register: INT_SOURCE.SRC_LNDPRT.
 */
bool MMA845x_IsPortraitLandscapeInterruptPending(MMA845x_Handle mma845x);

/**
 * @brief Check whether the Pulse detection interrupt is pending.
 * @note Register: INT_SOURCE.SRC_PULSE.
 */
bool MMA845x_IsPulseInterruptPending(MMA845x_Handle mma845x);

/**
 * @brief Check whether the Freefall/Motion interrupt is pending.
 * @note Register: INT_SOURCE.SRC_FF_MT.
 */
bool MMA845x_IsFreefallMotionInterruptPending(MMA845x_Handle mma845x);

/**
 * @brief Check whether the Data-Ready interrupt is pending.
 * @note Register: INT_SOURCE.SRC_DRDY.
 */
bool MMA845x_IsDataReadyInterruptPending(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_WHO_AM_I ================*/

/**
 * @brief Read device ID (returns MMA845X_DEVICEID_NONE on error).
 * @note Register: WHO_AM_I.
 */
MMA845x_DeviceId MMA845x_GetDeviceId(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_SYSMOD ================*/

/**
 * @brief Read current system mode.
 * @note Register: SYSMOD. Reading clears the SRC_ASLP interrupt flag.
 */
MMA845x_SystemMode MMA845x_GetSystemMode(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_XYZ_DATA_CFG ================*/

/**
 * @brief Set full-scale measurement range (±2g, ±4g, or ±8g).
 * @note Register: XYZ_DATA_CFG.FS.
 */
MMA845x_Status MMA845x_SetFullScaleRange(MMA845x_Handle mma845x, MMA845x_FullScaleRange range);

/**
 * @brief Enable or disable high-pass filtered output data.
 * @note Register: XYZ_DATA_CFG.HPF_OUT.
 */
MMA845x_Status MMA845x_EnableHighPassFilter(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_HP_FILTER_CUTOFF ================*/

/**
 * @brief Bypass or enable the high-pass filter for pulse processing.
 * @note Register: HP_FILTER_CUTOFF.PULSE_HPF_BYP.
 */
MMA845x_Status MMA845x_BypassPulseHighPassFilter(MMA845x_Handle mma845x, bool bypass);

/**
 * @brief Enable or disable the low-pass filter for pulse processing.
 * @note Register: HP_FILTER_CUTOFF.PULSE_LPF_EN.
 */
MMA845x_Status MMA845x_EnableLowPassFilter(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Set high-pass filter cutoff frequency selection.
 * @note Register: HP_FILTER_CUTOFF.SEL.
 */
MMA845x_Status MMA845x_SetHighPassFilterCutoff(MMA845x_Handle mma845x, MMA845x_HpfCutoff cutoff);

/*================== Acceleration Data ================*/

/**
 * @brief Read 3-axis acceleration measurement in g (12-bit or 8-bit Fast-Read).
 * @note Registers: OUT_X_MSB..OUT_Z_LSB.
 */
MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle mma845x, MMA845x_MeasurementData *d);

/*================== MMA845X_REGADDR_PL_STATUS ================*/

/**
 * @brief Read Portrait/Landscape orientation status.
 * @note Register: PL_STATUS. Reading clears NEWLP and the SRC_LNDPRT interrupt.
 */
MMA845x_Status MMA845x_GetPortraitLandscapeStatus(MMA845x_Handle mma845x, MMA845x_PortraitLandscapeStatus *status);

/*================== MMA845X_REGADDR_PL_CFG ================*/

/**
 * @brief Set Portrait/Landscape debounce counter mode (decrement or clear).
 * @note Register: PL_CFG.DBCNTM.
 */
MMA845x_Status MMA845x_SetPortraitLandscapeDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode mode);

/**
 * @brief Enable or disable Portrait/Landscape orientation detection.
 * @note Register: PL_CFG.PL_EN.
 */
MMA845x_Status MMA845x_EnablePortraitLandscapeDetection(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_PL_COUNT ================*/

/**
 * @brief Set Portrait/Landscape debounce sample count (0..255).
 * @note Register: PL_COUNT.
 */
MMA845x_Status MMA845x_SetPortraitLandscapeDebounceCount(MMA845x_Handle mma845x, uint8_t count);

/*================== MMA845X_REGADDR_FF_MT_CFG ================*/

/**
 * @brief Enable or disable event flag latching for Freefall/Motion detection.
 * @note Register: FF_MT_CFG.ELE.
 */
MMA845x_Status MMA845x_EnableFreefallMotionEventLatch(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Select Freefall (AND logic) or Motion (OR logic) detection.
 * @note Register: FF_MT_CFG.OAE.
 */
MMA845x_Status MMA845x_SetFreefallMotionDetectionLogic(MMA845x_Handle mma845x, MMA845x_FreefallMotionDetectionLogic dlogic);

/**
 * @brief Select enabled axes for Freefall/Motion detection (OR of MMA845x_Axis).
 * @note Register: FF_MT_CFG (XEFE, YEFE, ZEFE).
 */
MMA845x_Status MMA845x_SetFreefallMotionAxes(MMA845x_Handle mma845x, uint8_t axes);

/*================== MMA845X_REGADDR_FF_MT_SRC ================*/

/**
 * @brief Read Freefall/Motion event source flags.
 * @note Register: FF_MT_SRC. Reading clears EA and latched flags when ELE is enabled.
 */
MMA845x_Status MMA845x_GetFreefallMotionStatus(MMA845x_Handle mma845x, MMA845x_FreefallMotionStatus *fmstatus);

/*================== MMA845X_REGADDR_FF_MT_THS ================*/

/**
 * @brief Set Freefall/Motion debounce counter mode (decrement or clear).
 * @note Register: FF_MT_THS.DBCNTM.
 */
MMA845x_Status MMA845x_SetFreefallMotionDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode);

/**
 * @brief Set Freefall/Motion threshold (0..127, 0.063 g/LSB).
 * @note Register: FF_MT_THS.THS.
 */
MMA845x_Status MMA845x_SetFreefallMotionThreshold(MMA845x_Handle mma845x, uint8_t threshold);

/*================== MMA845X_REGADDR_FF_MT_COUNT ================*/

/**
 * @brief Set Freefall/Motion debounce sample count (0..255).
 * @note Register: FF_MT_COUNT.
 */
MMA845x_Status MMA845x_SetFreefallMotionDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount);

/*================== MMA845X_REGADDR_TRANSIENT_CFG ================*/

/**
 * @brief Enable or disable event flag latching for Transient detection.
 * @note Register: TRANSIENT_CFG.ELE.
 */
MMA845x_Status MMA845x_EnableTransientEventLatch(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Select enabled axes for Transient detection (OR of MMA845x_Axis).
 * @note Register: TRANSIENT_CFG (XTEFE, YTEFE, ZTEFE).
 */
MMA845x_Status MMA845x_SetTransientAxes(MMA845x_Handle mma845x, uint8_t axes);

/**
 * @brief Bypass or enable the high-pass filter for Transient detection.
 * @note Register: TRANSIENT_CFG.HPF_BYP.
 */
MMA845x_Status MMA845x_BypassTransientHighPassFilter(MMA845x_Handle mma845x, bool bypass);

/*================== MMA845X_REGADDR_TRANSIENT_SRC ================*/

/**
 * @brief Read Transient event source flags.
 * @note Register: TRANSIENT_SRC. Reading clears EA and latched flags when ELE is enabled.
 */
MMA845x_Status MMA845x_GetTransientStatus(MMA845x_Handle mma845x, MMA845x_TransientStatus *tstatus);

/*================== MMA845X_REGADDR_TRANSIENT_THS ================*/

/**
 * @brief Set Transient debounce counter mode (decrement or clear).
 * @note Register: TRANSIENT_THS.DBCNTM.
 */
MMA845x_Status MMA845x_SetTransientDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode);

/**
 * @brief Set Transient threshold (0..127, 0.063 g/LSB).
 * @note Register: TRANSIENT_THS.THS.
 */
MMA845x_Status MMA845x_SetTransientThreshold(MMA845x_Handle mma845x, uint8_t threshold);

/*================== MMA845X_REGADDR_TRANSIENT_COUNT ================*/

/**
 * @brief Set Transient debounce sample count (0..255).
 * @note Register: TRANSIENT_COUNT.
 */
MMA845x_Status MMA845x_SetTransientDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount);

/*================== MMA845X_REGADDR_PULSE_CFG ================*/

/**
 * @brief Enable or disable double-pulse abort when a pulse occurs during latency.
 * @note Register: PULSE_CFG.DPA.
 */
MMA845x_Status MMA845x_EnableDoublePulseAbort(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Enable or disable event flag latching for Pulse detection.
 * @note Register: PULSE_CFG.ELE.
 */
MMA845x_Status MMA845x_EnablePulseEventLatch(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Select enabled axes for single-pulse detection (OR of MMA845x_Axis).
 * @note Register: PULSE_CFG (XSPEFE, YSPEFE, ZSPEFE).
 */
MMA845x_Status MMA845x_SetSinglePulseAxes(MMA845x_Handle mma845x, uint8_t axes);

/**
 * @brief Select enabled axes for double-pulse detection (OR of MMA845x_Axis).
 * @note Register: PULSE_CFG (XDPEFE, YDPEFE, ZDPEFE).
 */
MMA845x_Status MMA845x_SetDoublePulseAxes(MMA845x_Handle mma845x, uint8_t axes);

/*================== MMA845X_REGADDR_PULSE_SRC ================*/

/**
 * @brief Read Pulse event source flags.
 * @note Register: PULSE_SRC. Reading clears EA and latched flags when ELE is enabled.
 */
MMA845x_Status MMA845x_GetPulseStatus(MMA845x_Handle mma845x, MMA845x_PulseStatus *pstatus);

/*================== MMA845X_REGADDR_PULSE_THSX/Y/Z ================*/

/**
 * @brief Set X-axis pulse threshold (0..127, 0.063 g/LSB).
 * @note Register: PULSE_THSX.
 */
MMA845x_Status MMA845x_SetPulseXThreshold(MMA845x_Handle mma845x, uint8_t xthreshold);

/**
 * @brief Set Y-axis pulse threshold (0..127, 0.063 g/LSB).
 * @note Register: PULSE_THSY.
 */
MMA845x_Status MMA845x_SetPulseYThreshold(MMA845x_Handle mma845x, uint8_t ythreshold);

/**
 * @brief Set Z-axis pulse threshold (0..127, 0.063 g/LSB).
 * @note Register: PULSE_THSZ.
 */
MMA845x_Status MMA845x_SetPulseZThreshold(MMA845x_Handle mma845x, uint8_t zthreshold);

/*================== MMA845X_REGADDR_PULSE_TMLT / LTCY / WIND ================*/

/**
 * @brief Set maximum pulse duration time limit (0..255).
 * @note Register: PULSE_TMLT.
 */
MMA845x_Status MMA845x_SetPulseTimeLimit(MMA845x_Handle mma845x, uint8_t ltime);

/**
 * @brief Set latency time after first pulse before detecting a second pulse (0..255).
 * @note Register: PULSE_LTCY.
 */
MMA845x_Status MMA845x_SetPulseLatencyLimit(MMA845x_Handle mma845x, uint8_t latency);

/**
 * @brief Set maximum time window for second pulse detection (0..255).
 * @note Register: PULSE_WIND.
 */
MMA845x_Status MMA845x_SetSecondPulseTimeWindow(MMA845x_Handle mma845x, uint8_t sptime);

/*================== MMA845X_REGADDR_ASLP_COUNT ================*/

/**
 * @brief Set inactivity timeout count before entering Auto-Sleep (320 ms/LSB).
 * @note Register: ASLP_COUNT.
 */
MMA845x_Status MMA845x_SetAutoSleepCount(MMA845x_Handle mma845x, uint8_t count);

/*================== MMA845X_REGADDR_STATUS ================*/

/**
 * @brief Check whether any axis data was overwritten before being read.
 * @note Register: STATUS.ZYXOW.
 */
bool MMA845x_IsOverwritten(MMA845x_Handle mma845x);

/**
 * @brief Check whether X-axis data was overwritten before being read.
 * @note Register: STATUS.XOW.
 */
bool MMA845x_IsXOverwritten(MMA845x_Handle mma845x);

/**
 * @brief Check whether Y-axis data was overwritten before being read.
 * @note Register: STATUS.YOW.
 */
bool MMA845x_IsYOverwritten(MMA845x_Handle mma845x);

/**
 * @brief Check whether Z-axis data was overwritten before being read.
 * @note Register: STATUS.ZOW.
 */
bool MMA845x_IsZOverwritten(MMA845x_Handle mma845x);

/**
 * @brief Check whether new data is ready on all axes.
 * @note Register: STATUS.ZYXDR.
 */
bool MMA845x_IsNewDataReady(MMA845x_Handle mma845x);

/**
 * @brief Check whether new X-axis data is ready.
 * @note Register: STATUS.XDR.
 */
bool MMA845x_IsNewXDataReady(MMA845x_Handle mma845x);

/**
 * @brief Check whether new Y-axis data is ready.
 * @note Register: STATUS.YDR.
 */
bool MMA845x_IsNewYDataReady(MMA845x_Handle mma845x);

/**
 * @brief Check whether new Z-axis data is ready.
 * @note Register: STATUS.ZDR.
 */
bool MMA845x_IsNewZDataReady(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_CTRL_REG1 ================*/

/**
 * @brief Switch device between Active mode (true) and Standby mode (false).
 * @note Register: CTRL_REG1.ACTIVE.
 */
MMA845x_Status MMA845x_SetActive(MMA845x_Handle mma845x, bool active);

/**
 * @brief Enable or disable 8-bit Fast-Read mode (skips LSB registers on burst read).
 * @note Register: CTRL_REG1.F_READ.
 */
MMA845x_Status MMA845x_EnableFastRead(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Enable or disable Low-Noise mode.
 * @note Register: CTRL_REG1.LNOISE. When enabled, maximum measurable range and all event thresholds are limited to ±4g.
 */
MMA845x_Status MMA845x_EnableLNoise(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Set output data rate (ODR) in Active/Wake mode.
 * @note Register: CTRL_REG1.DR.
 */
MMA845x_Status MMA845x_SetDataRateSelection(MMA845x_Handle mma845x, MMA845x_DataRateSelection dr);

/**
 * @brief Set auto-wake sample frequency in Sleep mode.
 * @note Register: CTRL_REG1.ASLP_RATE.
 */
MMA845x_Status MMA845x_SetSleepModeRate(MMA845x_Handle mma845x, MMA845x_SleepModeRate aslp_rate);

/*================== MMA845X_REGADDR_CTRL_REG2 ================*/

/**
 * @brief Set oversampling power mode in Active/Wake mode.
 * @note Register: CTRL_REG2.MODS.
 */
MMA845x_Status MMA845x_SetPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode);

/**
 * @brief Enable or disable Auto-Sleep mode.
 * @note Register: CTRL_REG2.SLPE.
 */
MMA845x_Status MMA845x_EnableAutoSleep(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Set oversampling power mode in Sleep mode.
 * @note Register: CTRL_REG2.SMODS.
 */
MMA845x_Status MMA845x_SetSleepPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode);

/**
 * @brief Trigger software reset and wait for device boot time.
 * @note Register: CTRL_REG2.RST.
 */
MMA845x_Status MMA845x_SoftwareReset(MMA845x_Handle mma845x);

/**
 * @brief Enable or disable electrostatic self-test force.
 * @note Register: CTRL_REG2.ST.
 */
MMA845x_Status MMA845x_EnableSelfTest(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_CTRL_REG3 ================*/

/**
 * @brief Select push-pull or open-drain output for interrupt pins.
 * @note Register: CTRL_REG3.PP_OD.
 */
MMA845x_Status MMA845x_SetDrainSelection(MMA845x_Handle mma845x, MMA845x_DrainSelection ds);

/**
 * @brief Set interrupt output polarity (active-low or active-high).
 * @note Register: CTRL_REG3.IPOL.
 */
MMA845x_Status MMA845x_SetInterruptPolarity(MMA845x_Handle mma845x, MMA845x_InterruptPolarity polarity);

/**
 * @brief Enable or disable Freefall/Motion interrupt wake-up from sleep.
 * @note Register: CTRL_REG3.WAKE_FF_MT.
 */
MMA845x_Status MMA845x_EnableWakeFreefallMotion(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Enable or disable Pulse interrupt wake-up from sleep.
 * @note Register: CTRL_REG3.WAKE_PULSE.
 */
MMA845x_Status MMA845x_EnableWakePulse(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Enable or disable Portrait/Landscape interrupt wake-up from sleep.
 * @note Register: CTRL_REG3.WAKE_LNDPRT.
 */
MMA845x_Status MMA845x_EnableWakePortraitLandscape(MMA845x_Handle mma845x, bool enable);

/**
 * @brief Enable or disable Transient interrupt wake-up from sleep.
 * @note Register: CTRL_REG3.WAKE_TRANS.
 */
MMA845x_Status MMA845x_EnableWakeTransient(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_CTRL_REG4 / CTRL_REG5 ====*/

/**
 * @brief Enable or disable one or more interrupt sources (OR of MMA845x_InterruptSource).
 * @note Register: CTRL_REG4.
 */
MMA845x_Status MMA845x_EnableInterrupt(MMA845x_Handle mma845x, uint8_t sources, bool enable);

/**
 * @brief Route one or more interrupt sources to INT1 or INT2 pin.
 * @note Register: CTRL_REG5.
 */
MMA845x_Status MMA845x_SetInterruptPin(MMA845x_Handle mma845x, uint8_t sources, MMA845x_InterruptPin pin);

/*================== OFF_X / OFF_Y / OFF_Z ================*/

/**
 * @brief Set X-axis user offset correction (signed 8-bit, 2 mg/LSB, ±256 mg).
 * @note Register: OFF_X.
 */
MMA845x_Status MMA845x_SetXOffset(MMA845x_Handle mma845x, int8_t offset);

/**
 * @brief Set Y-axis user offset correction (signed 8-bit, 2 mg/LSB, ±256 mg).
 * @note Register: OFF_Y.
 */
MMA845x_Status MMA845x_SetYOffset(MMA845x_Handle mma845x, int8_t offset);

/**
 * @brief Set Z-axis user offset correction (signed 8-bit, 2 mg/LSB, ±256 mg).
 * @note Register: OFF_Z.
 */
MMA845x_Status MMA845x_SetZOffset(MMA845x_Handle mma845x, int8_t offset);

/*================== Utility APIs ================*/

/** @brief Get user context pointer stored in the sensor handle. */
void *MMA845x_GetUserContext(MMA845x_Handle mma845x);

/** @brief Update the 7-bit I2C address stored in the sensor handle. */
MMA845x_Status MMA845x_SetI2cAddress(MMA845x_Handle mma845x, MMA845x_I2cAddress address);

/** @brief Get the 7-bit I2C address stored in the sensor handle. */
MMA845x_I2cAddress MMA845x_GetI2cAddress(MMA845x_Handle mma845x);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MMA845X_H_ */