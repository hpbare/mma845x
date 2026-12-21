#ifndef MMA845X_TYPES_H_
#define MMA845X_TYPES_H_

#include <stdint.h>

typedef enum {

} MMA845x_I2cAddress;

typedef struct MMA845x_PrivateHandle *MMA845x_Handle;

/** @brief Platform I2C write callback. Returns 0 on success. */
typedef int (*MMA845x_I2cWrite)(MMA845x_Handle s, const uint8_t *data, size_t len);

/** @brief Platform I2C read callback. Returns 0 on success. */
typedef int (*MMA845x_I2cRead)(MMA845x_Handle s, uint8_t *data, size_t len);

/** @brief Platform blocking delay callback, in milliseconds. */
typedef void (*MMA845x_DelayMs)(uint32_t ms);


#endif /* MMA845X_TYPES_H_ */