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


#define MMA845x_STM_Destroy                  MMA845x_Destroy
#define MMA845x_STM_SetI2cAddress            MMA845x_SetI2cAddress
#define MMA845x_STM_GetI2cAddress            MMA845x_GetI2cAddress

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MMA845X_STM_H_ */