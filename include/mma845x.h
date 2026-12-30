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
    MMA845x_I2cAddress address;          /**< I2C Address. */
    // bool               enable_fast_read; /**< Enable Fast Read */
    MMA845x_I2cWrite   i2c_write;        /**< Platform I2C write callback. */
    MMA845x_I2cWriteRead i2c_write_read; /**< Platform I2C write then read callback. */
    MMA845x_DelayMs    delay_ms;         /**< Platform millisecond delay callback. */
    void               *user_ctx;        /**< User context. */
#ifdef MMA845X_DEBUG
    void (*log_error)(const char *message);
#endif /* MMA845X_DEBUG */
} MMA845x_Config;

/** 
 * @brief Initialize sensor handle.
 * @param[in] config sensor configurations.
 */
MMA845x_Handle MMA845x_Init(const MMA845x_Config *config);

void MMA845x_Destroy(MMA845x_Handle mma845x);








MMA845x_Status MMA845x_GetInterruptSource(MMA845x_Handle mma845x, uint8_t *source);

bool MMA845x_IsAutoSleepWakeInterruptPending(MMA845x_Handle mma845x);

bool MMA845x_IsTransientInterruptPending(MMA845x_Handle mma845x);

bool MMA845x_IsOrientationInterruptPending(MMA845x_Handle mma845x);

bool MMA845x_IsPulseInterruptPending(MMA845x_Handle mma845x);

bool MMA845x_IsFreefallMotionInterruptPending(MMA845x_Handle mma845x);

bool MMA845x_IsDataReadyInterruptPending(MMA845x_Handle mma845x);








/**
 * @brief Get MMA845x device ID.
 * @note Register: WHO_AM_I.
 * @param s MMA845x handle.
 * @return MMA845x device ID.
 */
MMA845x_DeviceId MMA845x_GetDeviceId(MMA845x_Handle mma845x);

/*================== MMA845X_REGADDR_SYSMOD ================*/

/**
 * @brief Get current system mode.
 * @note Register: SYSMOD.
 * @param[in] s MMA845x handle.
 * @return MMA845X_SYSMODE_INVALID on fail, other on success.
 */
MMA845x_SystemMode MMA845x_GetSystemMode(MMA845x_Handle mma845x);

/** @brief Set Full-scale range. */
MMA845x_Status MMA845x_SetFullScaleRange(MMA845x_Handle mma845x, MMA845x_FullScaleRange range);

/** @brief Enable or disable high-pass filtered output data. */
MMA845x_Status MMA845x_EnableHighPassFilter(MMA845x_Handle mma845x, bool enable);

/** @brief Bypass high-pass filter for pulse processing function. */
MMA845x_Status MMA845x_BypassPulseHighPassFilter(MMA845x_Handle mma845x, bool bypass);

/** @brief Enable low-pass filter for pulse processing function. */
MMA845x_Status MMA845x_EnableLowPassFilter(MMA845x_Handle mma845x, bool enable);

/** @brief Set High Pass Filter. */
MMA845x_Status MMA845x_SetHighPassFilterCutoff(MMA845x_Handle mma845x, MMA845x_HpfCutoff cutoff);

MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle mma845x, MMA845x_MeasurementData *d);

/*================== MMA845X_REGADDR_PL_STATUS =c===============*/

MMA845x_Status MMA845x_GetOrientationStatus(MMA845x_Handle mma845x, MMA845x_Orientation *status);

/*================== MMA845X_REGADDR_PL_CFG =c===============*/

MMA845x_Status MMA845x_SetOrientationDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode mode);

MMA845x_Status MMA845x_EnableOrientationDetection(MMA845x_Handle mma845x, bool enable);


/*================== MMA845X_REGADDR_PL_COUNT =c===============*/

MMA845x_Status MMA845x_SetOrientationDebounceCount(MMA845x_Handle mma845x, uint8_t count);

/*================== MMA845X_REGADDR_FF_MT_CFG ================*/

MMA845x_Status MMA845x_EnableFreefallMotionEventLatch(MMA845x_Handle mma845x, bool enable);

MMA845x_Status MMA845x_SetFreefallMotionMode(MMA845x_Handle mma845x, MMA845x_FreefallMotionMode fmmode);

MMA845x_Status MMA845x_SetFreefallMotionAxes(MMA845x_Handle mma845x, uint8_t axes);

/*================== MMA845X_REGADDR_FF_MT_SRC ================*/

MMA845x_Status MMA845x_GetFreefallMotionStatus(MMA845x_Handle mma845x, MMA845x_FreefallMotionStatus *fmstatus);

/*================== MMA845X_REGADDR_FF_MT_THS ================*/

MMA845x_Status MMA845x_SetFreefallMotionDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode);

MMA845x_Status MMA845x_SetFreefallMotionThreshold(MMA845x_Handle mma845x, uint8_t threshold);

/*================== MMA845X_REGADDR_FF_MT_COUNT ================*/

MMA845x_Status MMA845x_SetFreefallMotionDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount);


/*================== MMA845X_REGADDR_TRANSIENT_CFG ================*/

MMA845x_Status MMA845x_EnableTransientEventLatch(MMA845x_Handle mma845x, bool enable);

MMA845x_Status MMA845x_SetTransientAxes(MMA845x_Handle mma845x, uint8_t axes);

MMA845x_Status MMA845x_BypassTransientHighPassFilter(MMA845x_Handle mma845x, bool bypass);

/*================== MMA845X_REGADDR_TRANSIENT_SRC ================*/

MMA845x_Status MMA845x_GetTransientStatus(MMA845x_Handle mma845x, MMA845x_TransientStatus *tstatus);

/*================== MMA845X_REGADDR_TRANSIENT_THS ================*/

MMA845x_Status MMA845x_SetTransientDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode);

MMA845x_Status MMA845x_SetTransientThreshold(MMA845x_Handle mma845x, uint8_t threshold);

/*================== MMA845X_REGADDR_TRANSIENT_COUNT ================*/

MMA845x_Status MMA845x_SetTransientDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount);

/*================== MMA845X_REGADDR_PULSE_CFG ================*/

MMA845x_Status MMA845x_EnableDoublePulseAbort(MMA845x_Handle mma845x, bool enable);

MMA845x_Status MMA845x_EnablePulseEventLatch(MMA845x_Handle mma845x, bool enable);

MMA845x_Status MMA845x_SetSinglePulseAxes(MMA845x_Handle mma845x, uint8_t axes);

MMA845x_Status MMA845x_SetDoublePulseAxes(MMA845x_Handle mma845x, uint8_t axes);

/*================== MMA845X_REGADDR_PULSE_SRC ================*/

MMA845x_Status MMA845x_GetPulseStatus(MMA845x_Handle mma845x, MMA845x_PulseStatus *pstatus);

/*================== MMA845X_REGADDR_PULSE_THSX/Y/Z ================*/

MMA845x_Status MMA845x_SetPulseXThreshold(MMA845x_Handle mma845x, uint8_t xthreshold);

MMA845x_Status MMA845x_SetPulseYThreshold(MMA845x_Handle mma845x, uint8_t ythreshold);

MMA845x_Status MMA845x_SetPulseZThreshold(MMA845x_Handle mma845x, uint8_t zthreshold);

/*================== MMA845X_REGADDR_PULSE_TMLT / LTCY / WIND ================*/

MMA845x_Status MMA845x_SetPulseTimeLimit(MMA845x_Handle mma845x, uint8_t ltime);

MMA845x_Status MMA845x_SetPulseLatencyLimit(MMA845x_Handle mma845x, uint8_t latency);

MMA845x_Status MMA845x_SetSecondPulseTimeWindow(MMA845x_Handle mma845x, uint8_t sptime);

/*================== MMA845X_REGADDR_ASLP_COUNT ================*/

MMA845x_Status MMA845x_SetAutoSleepCount(MMA845x_Handle mma845x, uint8_t count);



/*================== MMA845X_REGADDR_STATUS ================*/

bool MMA845x_IsOverwritten(MMA845x_Handle mma845x);

bool MMA845x_IsXOverwritten(MMA845x_Handle mma845x);

bool MMA845x_IsYOverwritten(MMA845x_Handle mma845x);

bool MMA845x_IsZOverwritten(MMA845x_Handle mma845x);

bool MMA845x_IsNewDataReady(MMA845x_Handle mma845x);

bool MMA845x_IsNewXDataReady(MMA845x_Handle mma845x);

bool MMA845x_IsNewYDataReady(MMA845x_Handle mma845x);

bool MMA845x_IsNewZDataReady(MMA845x_Handle mma845x);

/** @brief Enable or disable Active Mode. */
MMA845x_Status MMA845x_SetActive(MMA845x_Handle mma845x, bool active);
/** @brief Enable or disable Fast-read Mode. Fast-read mode: Data format limited to single byte, disable by default.*/
MMA845x_Status MMA845x_EnableFastRead(MMA845x_Handle mma845x, bool enable);
/** @brief Reduced noise reduced maximum range mode. */
MMA845x_Status MMA845x_EnableLNoise(MMA845x_Handle mma845x, bool enable) ;
/** @brief Set Data Rate Selection. */
MMA845x_Status MMA845x_SetDataRateSelection(MMA845x_Handle mma845x, MMA845x_DataRateSelection dr);
/** @brief Configures the auto-wake sample frequency when the device is in sleep mode. */
MMA845x_Status MMA845x_SetSleepModeRate(MMA845x_Handle mma845x, MMA845x_SleepModeRate aslp_rate);

/*================== MMA845X_REGADDR_CTRL_REG2 ================*/

MMA845x_Status MMA845x_SetPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode);

MMA845x_Status MMA845x_EnableAutoSleep(MMA845x_Handle mma845x, bool enable);

MMA845x_Status MMA845x_SetSleepPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode);

MMA845x_Status MMA845x_SoftwareReset(MMA845x_Handle mma845x);

MMA845x_Status MMA845x_EnableSelfTest(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_CTRL_REG3 ================*/

/** @brief Push-pull/open drain selection on interrupt pad. */
MMA845x_Status MMA845x_SetDrainSelection(MMA845x_Handle mma845x, MMA845x_DrainSelection ds);

/** @brief Set interrupt polarity. */
MMA845x_Status MMA845x_SetInterruptPolarity(MMA845x_Handle mma845x, MMA845x_InterruptPolarity polarity);

/** @brief Enable or disable Freefall/Motion interrupt wake-up from sleep. */
MMA845x_Status MMA845x_EnableWakeFreefallMotion(MMA845x_Handle mma845x, bool enable);

/** @brief Enable or disable Pulse interrupt wake-up from sleep. */
MMA845x_Status MMA845x_EnableWakePulse(MMA845x_Handle mma845x, bool enable);

/** @brief Enable or disable Orientation (Portrait/Landscape) interrupt wake-up from sleep. */
MMA845x_Status MMA845x_EnableWakeOrientation(MMA845x_Handle mma845x, bool enable);

/** @brief Enable or disable Transient interrupt wake-up from sleep. */
MMA845x_Status MMA845x_EnableWakeTransient(MMA845x_Handle mma845x, bool enable);

/*================== MMA845X_REGADDR_CTRL_REG4 / CTRL_REG5 ====*/

/** @brief Enable or disable one or more interrupt sources (OR of MMA845x_InterruptSource). */
MMA845x_Status MMA845x_EnableInterrupt(MMA845x_Handle mma845x, uint8_t sources, bool enable);

/** @brief Route one or more interrupt sources to INT1 or INT2 pin. */
MMA845x_Status MMA845x_SetInterruptPin(MMA845x_Handle mma845x, uint8_t sources, MMA845x_InterruptPin pin);

/* ======OFF_X, OFF_Y, OFF_Z ===== */

MMA845x_Status MMA845x_SetXOffsetOffset(MMA845x_Handle mma845x, int8_t offset);

MMA845x_Status MMA845x_SetYOffsetOffset(MMA845x_Handle mma845x, int8_t offset);

MMA845x_Status MMA845x_SetZOffsetOffset(MMA845x_Handle mma845x, int8_t offset);


/*====== Utility APIs ========*/

void *MMA845x_GetUserContext(MMA845x_Handle mma845x);

void MMA845x_SetI2cAddress(MMA845x_Handle mma845x, MMA845x_I2cAddress addr);

MMA845x_I2cAddress MMA845x_GetI2cAddress(MMA845x_Handle mma845x);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MMA845X_H_ */