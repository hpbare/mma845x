#ifndef MMA845X_STM_H_
#define MMA845X_STM_H_

#include "mma845x.h"

#ifdef __has_include
#if __has_include("stm32f4xx_hal.h")
#include "stm32f4xx_hal.h"
#elif __has_include("stm32f1xx_hal.h")
#include "stm32f1xx_hal.h"
#elif __has_include("stm32f0xx_hal.h")
#include "stm32f0xx_hal.h"
#elif __has_include("stm32f3xx_hal.h")
#include "stm32f3xx_hal.h"
#elif __has_include("stm32f7xx_hal.h")
#include "stm32f7xx_hal.h"
#elif __has_include("stm32g0xx_hal.h")
#include "stm32g0xx_hal.h"
#elif __has_include("stm32g4xx_hal.h")
#include "stm32g4xx_hal.h"
#elif __has_include("stm32h7xx_hal.h")
#include "stm32h7xx_hal.h"
#elif __has_include("stm32l4xx_hal.h")
#include "stm32l4xx_hal.h"
#else
#include "main.h"
#endif
#else /* __has_include */
#include "main.h"
#endif /* __has_include */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#define MMA845X_STM_DEFAULT_TIMEOUT_MS HAL_MAX_DELAY

typedef struct {
	I2C_HandleTypeDef *i2c_handle;     /**< STM32 HAL I2C master handle. */
    uint32_t	  	  xfer_timeout_ms; /**< Transfer timeout in ms (0 = default). */
} MMA845x_STM_Context;

MMA845x_Handle MMA845x_STM_Init(const MMA845x_Config *config, MMA845x_STM_Context *context);


#define MMA845x_STM_Destroy                                 MMA845x_Destroy
#define MMA845x_STM_SetI2cAddress                           MMA845x_SetI2cAddress
#define MMA845x_STM_GetI2cAddress                           MMA845x_GetI2cAddress

#define MMA845x_STM_GetInterruptSource                      MMA845x_GetInterruptSource
#define MMA845x_STM_IsAutoSleepWakeInterruptPending         MMA845x_IsAutoSleepWakeInterruptPending
#define MMA845x_STM_IsTransientInterruptPending             MMA845x_IsTransientInterruptPending
#define MMA845x_STM_IsPortraitLandscapeInterruptPending     MMA845x_IsPortraitLandscapeInterruptPending
#define MMA845x_STM_IsPulseInterruptPending                 MMA845x_IsPulseInterruptPending
#define MMA845x_STM_IsFreefallMotionInterruptPending        MMA845x_IsFreefallMotionInterruptPending
#define MMA845x_STM_IsDataReadyInterruptPending             MMA845x_IsDataReadyInterruptPending
#define MMA845x_STM_GetDeviceId                             MMA845x_GetDeviceId
#define MMA845x_STM_GetSystemMode                           MMA845x_GetSystemMode
#define MMA845x_STM_SetFullScaleRange                       MMA845x_SetFullScaleRange
#define MMA845x_STM_EnableHighPassFilter                    MMA845x_EnableHighPassFilter
#define MMA845x_STM_BypassPulseHighPassFilter               MMA845x_BypassPulseHighPassFilter
#define MMA845x_STM_EnableLowPassFilter                     MMA845x_EnableLowPassFilter
#define MMA845x_STM_SetHighPassFilterCutoff                 MMA845x_SetHighPassFilterCutoff
#define MMA845x_STM_ReadMeasurement                         MMA845x_ReadMeasurement
#define MMA845x_STM_GetPortraitLandscapeStatus              MMA845x_GetPortraitLandscapeStatus
#define MMA845x_STM_SetPortraitLandscapeDebounceCounterMode MMA845x_SetPortraitLandscapeDebounceCounterMode
#define MMA845x_STM_EnablePortraitLandscapeDetection        MMA845x_EnablePortraitLandscapeDetection
#define MMA845x_STM_SetPortraitLandscapeDebounceCount       MMA845x_SetPortraitLandscapeDebounceCount
#define MMA845x_STM_EnableFreefallMotionEventLatch          MMA845x_EnableFreefallMotionEventLatch
#define MMA845x_STM_SetFreefallMotionDetectionLogic         MMA845x_SetFreefallMotionDetectionLogic
#define MMA845x_STM_SetFreefallMotionAxes                   MMA845x_SetFreefallMotionAxes
#define MMA845x_STM_GetFreefallMotionStatus                 MMA845x_GetFreefallMotionStatus
#define MMA845x_STM_SetFreefallMotionDebounceCounterMode    MMA845x_SetFreefallMotionDebounceCounterMode
#define MMA845x_STM_SetFreefallMotionThreshold              MMA845x_SetFreefallMotionThreshold
#define MMA845x_STM_SetFreefallMotionDebounceSampleCount    MMA845x_SetFreefallMotionDebounceSampleCount
#define MMA845x_STM_EnableTransientEventLatch               MMA845x_EnableTransientEventLatch
#define MMA845x_STM_SetTransientAxes                        MMA845x_SetTransientAxes
#define MMA845x_STM_BypassTransientHighPassFilter           MMA845x_BypassTransientHighPassFilter
#define MMA845x_STM_GetTransientStatus                      MMA845x_GetTransientStatus
#define MMA845x_STM_SetTransientDebounceCounterMode         MMA845x_SetTransientDebounceCounterMode
#define MMA845x_STM_SetTransientThreshold                   MMA845x_SetTransientThreshold
#define MMA845x_STM_SetTransientDebounceSampleCount         MMA845x_SetTransientDebounceSampleCount
#define MMA845x_STM_EnableDoublePulseAbort                  MMA845x_EnableDoublePulseAbort
#define MMA845x_STM_EnablePulseEventLatch                   MMA845x_EnablePulseEventLatch
#define MMA845x_STM_SetSinglePulseAxes                      MMA845x_SetSinglePulseAxes
#define MMA845x_STM_SetDoublePulseAxes                      MMA845x_SetDoublePulseAxes
#define MMA845x_STM_GetPulseStatus                          MMA845x_GetPulseStatus
#define MMA845x_STM_SetPulseXThreshold                      MMA845x_SetPulseXThreshold
#define MMA845x_STM_SetPulseYThreshold                      MMA845x_SetPulseYThreshold
#define MMA845x_STM_SetPulseZThreshold                      MMA845x_SetPulseZThreshold
#define MMA845x_STM_SetPulseTimeLimit                       MMA845x_SetPulseTimeLimit
#define MMA845x_STM_SetPulseLatencyLimit                    MMA845x_SetPulseLatencyLimit
#define MMA845x_STM_SetSecondPulseTimeWindow                MMA845x_SetSecondPulseTimeWindow
#define MMA845x_STM_SetAutoSleepCount                       MMA845x_SetAutoSleepCount
#define MMA845x_STM_IsOverwritten                           MMA845x_IsOverwritten
#define MMA845x_STM_IsXOverwritten                          MMA845x_IsXOverwritten
#define MMA845x_STM_IsYOverwritten                          MMA845x_IsYOverwritten
#define MMA845x_STM_IsZOverwritten                          MMA845x_IsZOverwritten
#define MMA845x_STM_IsNewDataReady                          MMA845x_IsNewDataReady
#define MMA845x_STM_IsNewXDataReady                         MMA845x_IsNewXDataReady
#define MMA845x_STM_IsNewYDataReady                         MMA845x_IsNewYDataReady
#define MMA845x_STM_IsNewZDataReady                         MMA845x_IsNewZDataReady
#define MMA845x_STM_SetActive                               MMA845x_SetActive
#define MMA845x_STM_EnableFastRead                          MMA845x_EnableFastRead
#define MMA845x_STM_EnableLNoise                            MMA845x_EnableLNoise
#define MMA845x_STM_SetDataRateSelection                    MMA845x_SetDataRateSelection
#define MMA845x_STM_SetSleepModeRate                        MMA845x_SetSleepModeRate
#define MMA845x_STM_SetPowerMode                            MMA845x_SetPowerMode
#define MMA845x_STM_EnableAutoSleep                         MMA845x_EnableAutoSleep
#define MMA845x_STM_SetSleepPowerMode                       MMA845x_SetSleepPowerMode
#define MMA845x_STM_SoftwareReset                           MMA845x_SoftwareReset
#define MMA845x_STM_EnableSelfTest                          MMA845x_EnableSelfTest
#define MMA845x_STM_SetDrainSelection                       MMA845x_SetDrainSelection
#define MMA845x_STM_SetInterruptPolarity                    MMA845x_SetInterruptPolarity
#define MMA845x_STM_EnableWakeFreefallMotion                MMA845x_EnableWakeFreefallMotion
#define MMA845x_STM_EnableWakePulse                         MMA845x_EnableWakePulse
#define MMA845x_STM_EnableWakePortraitLandscape             MMA845x_EnableWakePortraitLandscape
#define MMA845x_STM_EnableWakeTransient                     MMA845x_EnableWakeTransient
#define MMA845x_STM_EnableInterrupt                         MMA845x_EnableInterrupt
#define MMA845x_STM_SetInterruptPin                         MMA845x_SetInterruptPin
#define MMA845x_STM_SetXOffset                              MMA845x_SetXOffset
#define MMA845x_STM_SetYOffset                              MMA845x_SetYOffset
#define MMA845x_STM_SetZOffset                              MMA845x_SetZOffset


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MMA845X_STM_H_ */