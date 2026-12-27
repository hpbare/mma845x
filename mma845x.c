#include "mma845x.h"
#include "mma845x_defs.h"
#include "mma845x_priv.h"
#include "mma845x_types.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef MMA845X_DEBUG
static void mma845x_log_error(MMA845x_Handle s, const char *message) {
    if (s && s->log_error) {
        s->log_error(message);
    }
}
#endif /* MMA845X_DEBUG */

static int mma845x_write_reg(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t val) {
    uint8_t buffer[2] = {reg, val};
    return s->i2c_write(s, buffer, sizeof(buffer));
}

static int mma845x_read_reg(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t *val) {
    if (!val) {
        return -1;
    }
    uint8_t reg_addr = (uint8_t)reg;
    return s->i2c_write_read(s, &reg_addr, sizeof(reg_addr), val, 1);
}

/** @brief Modify selected bits of a register (read-modify-write). */
static int mma845x_update_reg_bits(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t bit_mask, uint8_t val) {
    uint8_t current = 0x00;
    if (mma845x_read_reg(s, reg, &current) != 0) {
        return -1;
    }
    current = (uint8_t)((current & ~bit_mask) | (val & bit_mask));
    return mma845x_write_reg(s, reg, current);
}

/** @brief Set selected bits of a register to 1. */
static int mma845x_set_reg_bits(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t bit_mask) {
    return mma845x_update_reg_bits(s, reg, bit_mask, bit_mask);
}

/** @brief Clear selected bits of a register to 0. */
static int mma845x_clear_reg_bits(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t bit_mask) {
    return mma845x_update_reg_bits(s, reg, bit_mask, 0);
}

/** @brief Configure bits in standby and restore the previous ACTIVE state. */
static MMA845x_Status mma845x_config_reg_bits(MMA845x_Handle s, MMA845x_RegisterAddress reg, uint8_t bit_mask, uint8_t val) {
    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_ERROR_I2C;
    }

    const bool was_active = mode != MMA845X_SYSMODE_STANDBY;
    if (was_active && mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(0)) != 0) {
        return MMA845X_ERROR_I2C;
    }

    int ret = mma845x_update_reg_bits(s, reg, bit_mask, val);

    /* Attempt to restore ACTIVE even when the configuration write failed. */
    if (was_active && mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(0)) != 0) {
        return MMA845X_ERROR_I2C;
    }
    return ret == 0 ? MMA845X_OK : MMA845X_ERROR_I2C;
}

MMA845x_Handle MMA845x_Init(const MMA845x_Config *config) {
    if (!config) {
        return NULL;
    }
    MMA845x_Handle mma845x = (MMA845x_Handle)calloc(1, sizeof(struct MMA845x_PrivateHandle));
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        if (config->log_error) {
            config->log_error("calloc failed.");
        }
#endif /* MMA845X_DEBUG */
        return NULL;
    }
#ifdef MMA845X_DEBUG
    mma845x->log_error = config->log_error;
#endif /* MMA845X_DEBUG */
    mma845x->address        = config->address;
    mma845x->i2c_write_read = config->i2c_write_read;
    mma845x->i2c_write      = config->i2c_write;
    mma845x->delay_ms       = config->delay_ms;
    mma845x->user_ctx       = config->user_ctx;
    if (!mma845x->i2c_write_read || !mma845x->i2c_write || !mma845x->delay_ms) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "i2c_write_read, i2c_write or delay_ms is NULL.");
#endif /* MMA845X_DEBUG */
        free(mma845x);
        return NULL;
    }

    return mma845x;
}

void MMA845x_Destroy(MMA845x_Handle s) {
    if (s) {
        free(s);
    }
}


/*================== MMA845X_REGADDR_SYSMOD ================*/

MMA845x_SystemMode MMA845x_GetSystemMode(MMA845x_Handle s) {
    if (!s) {
        return MMA845X_SYSMODE_INVALID;
    }

    uint8_t sysmod;
    if (mma845x_read_reg(s, MMA845X_REGADDR_SYSMOD, &sysmod) != 0) {
        return MMA845X_SYSMODE_INVALID;
    }

    sysmod &= 0x03;
    return (MMA845x_SystemMode)sysmod;
}

/*================== MMA845X_REGADDR_INT_SOURCE ================*/

/*================== MMA845X_REGADDR_WHO_AM_I ================*/

MMA845x_DeviceId MMA845x_GetDeviceId(MMA845x_Handle s) {
    if (!s || !s->i2c_write_read) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "s or s->i2c_write_read is NULL.");
#endif /* MMA845X_DEBUG */
        return MMA845X_DEVICEID_NONE;
    }

    uint8_t device_id = 0x00;

    if (mma845x_read_reg(s, MMA845X_REGADDR_WHO_AM_I, &device_id) != 0) {
        return MMA845X_DEVICEID_NONE;
    }

    return device_id;
}

/* ===============XYZ_DATA_CFG========== */

/** @brief Set Full-scale range. */
MMA845x_Status MMA845x_SetFullScaleRange(MMA845x_Handle s, MMA845x_FullScaleRange range) {
    if (!s || range > MMA845X_FSRANGE_8G) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_XYZ_DATA_CFG, MMA845X_REGBITMASK_XYZ_CFG_FS, (uint8_t)range);
}

MMA845x_Status MMA845x_EnableHighPassFilter(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBITMASK_XYZ_CFG_HPF_OUT;
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_XYZ_DATA_CFG, mask, enable ? mask : 0);
}

/* ===============HP_FILTER_CUTOFF========== */
/**
 * @brief Bypass high-pass filter for pulse processing function.
 */
MMA845x_Status MMA845x_BypassHighPassFilter(MMA845x_Handle s, bool bypass) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBITMASK_HPF_PULSE_HPF_BYP;
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_HP_FILTER_CUTOFF, mask, bypass ? mask : 0);
}

/**
 * @brief Enable low-pass filter for pulse processing function.
 */
MMA845x_Status MMA845x_EnableLowPassFilter(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBITMASK_HPF_PULSE_LPF_EN;
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_HP_FILTER_CUTOFF, mask, enable ? mask : 0);
}


/** @brief Set High Pass Filter. */
MMA845x_Status MMA845x_SetHighPassFilter(MMA845x_Handle s, MMA845x_HpfCutoff cutoff) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_HP_FILTER_CUTOFF, MMA845X_REGBITMASK_HPF_SEL, cutoff);
}





/*================== MMA845X_REGADDR_CTRL_REG1 =c===============*/

void MMA845x_SetActive(MMA845x_Handle s, bool active) {
    if (!s) {
        return ;
    }

    if (active) {
        mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(0));
    } else {
        mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(0));
    }
}


MMA845x_Status MMA845x_EnableFastRead(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBITMASK_CTRL1_F_READ;
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableLNoise(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(2);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetDataRateSelection(MMA845x_Handle s, MMA845x_DataRateSelection dr) {
    if (!s || dr > MMA845X_DR_7) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_DR_MASK, (uint8_t)(dr << 3));
}

MMA845x_Status MMA845x_SetSleepModeRate(MMA845x_Handle s, MMA845x_SleepModeRate aslp_rate) {
    if (!s || aslp_rate > MMA845X_ASLPRATE_3) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_ASLPRATE_MASK, (uint8_t)(aslp_rate << 6));
}

/*===============CTRL_REG2============= */

MMA845x_Status MMA845x_SetPowerMode(MMA845x_Handle s, MMA845x_PowerMode pmode) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_PMODE_MASK, pmode);
}


MMA845x_Status MMA845x_EnableAutoSleep(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(2);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetSleepPowerMode(MMA845x_Handle s, MMA845x_PowerMode pmode) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_PMODESLEEP_MASK, pmode << 3);
}

/** @brief Software reset. */
MMA845x_Status MMA845x_SoftwareReset(MMA845x_Handle s) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    if (mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(6)) != 0) {
        return MMA845X_FAIL;
    }

    return MMA845X_OK;
}

MMA845x_Status MMA845x_EnableSelfTest(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(7);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, mask, enable ? mask : 0);
}

/**============= CTRL_REG3============== */

MMA845x_Status MMA845x_SetDrainSelection(MMA845x_Handle s, MMA845x_DrainSelection ds) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, MMA845X_BIT_MASK(0), ds);
}

MMA845x_Status MMA845x_SetInterruptPolarity(MMA845x_Handle s, MMA845x_InterruptPolarity polarity) {
    if (!s || polarity > MMA845X_IPOL_ACTIVEHIGH) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, MMA845X_BIT_MASK(1), (uint8_t)(polarity << 1));
}

MMA845x_Status MMA845x_EnableWakeFreefallMotion(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(3);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakePulse(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(4);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakeOrientation(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(5);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakeTransient(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_BIT_MASK(6);
    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

/**============= CTRL_REG4 / CTRL_REG5 ============== */

MMA845x_Status MMA845x_EnableInterrupt(MMA845x_Handle s, uint8_t sources, bool enable) {
    if (!s || sources == 0 || (sources & ~MMA845X_INTSOURCE_ALL_MASK) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG4, sources, enable ? sources : 0);
}

MMA845x_Status MMA845x_SetInterruptPin(MMA845x_Handle s, uint8_t sources, MMA845x_InterruptPin pin) {
    if (!s || sources == 0 || (sources & ~MMA845X_INTSOURCE_ALL_MASK) != 0 || pin > MMA845X_INT_PIN_INT1) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(s, MMA845X_REGADDR_CTRL_REG5, sources, (pin == MMA845X_INT_PIN_INT1) ? sources : 0);
}



/* ======================= STATUS ================*/

/** @brief Read current status register and store value in handle. */
// MMA845x_Status MMA845x_ReadStatusRegister(MMA845x_Handle s) {
//     if (!s) {
//         return MMA845X_ERROR_INVALID_ARG;
//     }

//     if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &s->regs.status) != 0) {
//         return MMA845X_ERROR_I2C;
//     }

//     return MMA845X_OK;
// }

bool MMA845x_IsOverwritten(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_ZYXOW);
}

bool MMA845x_IsXOverwritten(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_XOW);
}

bool MMA845x_IsYOverwritten(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_YOW);
}

bool MMA845x_IsZOverwritten(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_ZOW);
}

bool MMA845x_IsNewDataReady(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_ZYXDR);
}

bool MMA845x_IsNewXDataReady(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_XDR);
}

bool MMA845x_IsNewYDataReady(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_YDR);
}

bool MMA845x_IsNewZDataReady(MMA845x_Handle s) {
    if (!s) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(s, MMA845X_REGADDR_STATUS, &status_reg) != 0) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBITMASK_STATUS_ZDR);
}

MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle s, MMA845x_MeasurementData *d) {
    if (!s || !d) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t xyz_data_cfg = 0;
    uint8_t ctrl_reg1    = 0;
    if (mma845x_read_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, &xyz_data_cfg) != 0 || mma845x_read_reg(s, MMA845X_REGADDR_CTRL_REG1, &ctrl_reg1) != 0) {
        return MMA845X_ERROR_I2C;
    }

    const uint8_t fsrange = xyz_data_cfg & MMA845X_REGBITMASK_XYZ_CFG_FS;
    if (fsrange == MMA845X_FSRANGE_RESERVED) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    /* F_READ skips the LSB registers during auto-increment. */
    const size_t stride = MMA845X_GET_BIT(ctrl_reg1, MMA845X_REGBITMASK_CTRL1_F_READ) ? 1 /*byte*/ : 2 /*byte*/; /* 8-bit or 12-bit data. */
    uint8_t reg = MMA845X_REGADDR_OUT_X_MSB;
    uint8_t data[6];
    if (s->i2c_write_read(s, &reg, 1, data, 3 * stride) != 0) {
        return MMA845X_ERROR_I2C;
    }

    /* Samples are left-aligned, so bit 15 is the sign at every resolution. */
    const float scale = (float)(2 << fsrange) / 32768.0f;
    float xyz[3];
    for (size_t i = 0; i < 3; ++i) {
        int32_t raw = (int32_t)data[i * stride] << 8;
        if (stride == 2) {
            raw |= data[i * stride + 1];
        }
        if (raw >= 0x8000) {
            raw -= 0x10000;
        }
        xyz[i] = (float)raw * scale;
    }

    d->x_g = xyz[0];
    d->y_g = xyz[1];
    d->z_g = xyz[2];
    return MMA845X_OK;
}


/*============= Utility Functions ===================*/

void *MMA845x_GetUserContext(MMA845x_Handle s) {
    return s->user_ctx;
}

void MMA845x_SetI2cAddress(MMA845x_Handle s, MMA845x_I2cAddress addr) {
    s->address = addr;
}

MMA845x_I2cAddress MMA845x_GetI2cAddress(MMA845x_Handle s) {
    return s->address;
}
