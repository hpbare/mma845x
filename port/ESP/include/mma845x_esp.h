#ifndef MMA845X_ESP_H_
#define MMA845X_ESP_H_

#include "mma845x.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#define MMA845X_ESP_DEFAULT_TIMEOUT_MS 1000

typedef struct {
	i2c_master_dev_handle_t i2c_handle;      /**< I2C master device handle. */
    int	  	                xfer_timeout_ms; /**< Transfer timeout in ms (0 = default, -1 = forever). */
} MMA845x_ESP_Context;

MMA845x_Handle MMA845x_ESP_Init(const MMA845x_Config *config, MMA845x_ESP_Context *context);


#define MMA845x_ESP_Destroy                                 MMA845x_Destroy
#define MMA845x_ESP_GetI2cAddress                           MMA845x_GetI2cAddress

#define MMA845x_ESP_GetInterruptSource                      MMA845x_GetInterruptSource
#define MMA845x_ESP_IsAutoSleepWakeInterruptPending         MMA845x_IsAutoSleepWakeInterruptPending
#define MMA845x_ESP_IsTransientInterruptPending             MMA845x_IsTransientInterruptPending
#define MMA845x_ESP_IsPortraitLandscapeInterruptPending     MMA845x_IsPortraitLandscapeInterruptPending
#define MMA845x_ESP_IsPulseInterruptPending                 MMA845x_IsPulseInterruptPending
#define MMA845x_ESP_IsFreefallMotionInterruptPending        MMA845x_IsFreefallMotionInterruptPending
#define MMA845x_ESP_IsDataReadyInterruptPending             MMA845x_IsDataReadyInterruptPending
#define MMA845x_ESP_GetDeviceId                             MMA845x_GetDeviceId
#define MMA845x_ESP_GetSystemMode                           MMA845x_GetSystemMode
#define MMA845x_ESP_SetFullScaleRange                       MMA845x_SetFullScaleRange
#define MMA845x_ESP_EnableHighPassFilter                    MMA845x_EnableHighPassFilter
#define MMA845x_ESP_BypassPulseHighPassFilter               MMA845x_BypassPulseHighPassFilter
#define MMA845x_ESP_EnableLowPassFilter                     MMA845x_EnableLowPassFilter
#define MMA845x_ESP_SetHighPassFilterCutoff                 MMA845x_SetHighPassFilterCutoff
#define MMA845x_ESP_ReadMeasurement                         MMA845x_ReadMeasurement
#define MMA845x_ESP_GetPortraitLandscapeStatus              MMA845x_GetPortraitLandscapeStatus
#define MMA845x_ESP_SetPortraitLandscapeDebounceCounterMode MMA845x_SetPortraitLandscapeDebounceCounterMode
#define MMA845x_ESP_EnablePortraitLandscapeDetection        MMA845x_EnablePortraitLandscapeDetection
#define MMA845x_ESP_SetPortraitLandscapeDebounceCount       MMA845x_SetPortraitLandscapeDebounceCount
#define MMA845x_ESP_EnableFreefallMotionEventLatch          MMA845x_EnableFreefallMotionEventLatch
#define MMA845x_ESP_SetFreefallMotionDetectionLogic         MMA845x_SetFreefallMotionDetectionLogic
#define MMA845x_ESP_SetFreefallMotionAxes                   MMA845x_SetFreefallMotionAxes
#define MMA845x_ESP_GetFreefallMotionStatus                 MMA845x_GetFreefallMotionStatus
#define MMA845x_ESP_SetFreefallMotionDebounceCounterMode    MMA845x_SetFreefallMotionDebounceCounterMode
#define MMA845x_ESP_SetFreefallMotionThreshold              MMA845x_SetFreefallMotionThreshold
#define MMA845x_ESP_SetFreefallMotionDebounceSampleCount    MMA845x_SetFreefallMotionDebounceSampleCount
#define MMA845x_ESP_EnableTransientEventLatch               MMA845x_EnableTransientEventLatch
#define MMA845x_ESP_SetTransientAxes                        MMA845x_SetTransientAxes
#define MMA845x_ESP_BypassTransientHighPassFilter           MMA845x_BypassTransientHighPassFilter
#define MMA845x_ESP_GetTransientStatus                      MMA845x_GetTransientStatus
#define MMA845x_ESP_SetTransientDebounceCounterMode         MMA845x_SetTransientDebounceCounterMode
#define MMA845x_ESP_SetTransientThreshold                   MMA845x_SetTransientThreshold
#define MMA845x_ESP_SetTransientDebounceSampleCount         MMA845x_SetTransientDebounceSampleCount
#define MMA845x_ESP_EnableDoublePulseAbort                  MMA845x_EnableDoublePulseAbort
#define MMA845x_ESP_EnablePulseEventLatch                   MMA845x_EnablePulseEventLatch
#define MMA845x_ESP_SetSinglePulseAxes                      MMA845x_SetSinglePulseAxes
#define MMA845x_ESP_SetDoublePulseAxes                      MMA845x_SetDoublePulseAxes
#define MMA845x_ESP_GetPulseStatus                          MMA845x_GetPulseStatus
#define MMA845x_ESP_SetPulseXThreshold                      MMA845x_SetPulseXThreshold
#define MMA845x_ESP_SetPulseYThreshold                      MMA845x_SetPulseYThreshold
#define MMA845x_ESP_SetPulseZThreshold                      MMA845x_SetPulseZThreshold
#define MMA845x_ESP_SetPulseTimeLimit                       MMA845x_SetPulseTimeLimit
#define MMA845x_ESP_SetPulseLatencyLimit                    MMA845x_SetPulseLatencyLimit
#define MMA845x_ESP_SetSecondPulseTimeWindow                MMA845x_SetSecondPulseTimeWindow
#define MMA845x_ESP_SetAutoSleepCount                       MMA845x_SetAutoSleepCount
#define MMA845x_ESP_IsOverwritten                           MMA845x_IsOverwritten
#define MMA845x_ESP_IsXOverwritten                          MMA845x_IsXOverwritten
#define MMA845x_ESP_IsYOverwritten                          MMA845x_IsYOverwritten
#define MMA845x_ESP_IsZOverwritten                          MMA845x_IsZOverwritten
#define MMA845x_ESP_IsNewDataReady                          MMA845x_IsNewDataReady
#define MMA845x_ESP_IsNewXDataReady                         MMA845x_IsNewXDataReady
#define MMA845x_ESP_IsNewYDataReady                         MMA845x_IsNewYDataReady
#define MMA845x_ESP_IsNewZDataReady                         MMA845x_IsNewZDataReady
#define MMA845x_ESP_SetActive                               MMA845x_SetActive
#define MMA845x_ESP_EnableFastRead                          MMA845x_EnableFastRead
#define MMA845x_ESP_EnableLNoise                            MMA845x_EnableLNoise
#define MMA845x_ESP_SetDataRateSelection                    MMA845x_SetDataRateSelection
#define MMA845x_ESP_SetSleepModeRate                        MMA845x_SetSleepModeRate
#define MMA845x_ESP_SetPowerMode                            MMA845x_SetPowerMode
#define MMA845x_ESP_EnableAutoSleep                         MMA845x_EnableAutoSleep
#define MMA845x_ESP_SetSleepPowerMode                       MMA845x_SetSleepPowerMode
#define MMA845x_ESP_SoftwareReset                           MMA845x_SoftwareReset
#define MMA845x_ESP_EnableSelfTest                          MMA845x_EnableSelfTest
#define MMA845x_ESP_SetDrainSelection                       MMA845x_SetDrainSelection
#define MMA845x_ESP_SetInterruptPolarity                    MMA845x_SetInterruptPolarity
#define MMA845x_ESP_EnableWakeFreefallMotion                MMA845x_EnableWakeFreefallMotion
#define MMA845x_ESP_EnableWakePulse                         MMA845x_EnableWakePulse
#define MMA845x_ESP_EnableWakePortraitLandscape             MMA845x_EnableWakePortraitLandscape
#define MMA845x_ESP_EnableWakeTransient                     MMA845x_EnableWakeTransient
#define MMA845x_ESP_EnableInterrupt                         MMA845x_EnableInterrupt
#define MMA845x_ESP_SetInterruptPin                         MMA845x_SetInterruptPin
#define MMA845x_ESP_SetXOffset                              MMA845x_SetXOffset
#define MMA845x_ESP_SetYOffset                              MMA845x_SetYOffset
#define MMA845x_ESP_SetZOffset                              MMA845x_SetZOffset

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MMA845X_ESP_H_ */