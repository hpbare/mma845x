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
    uint8_t addr = (uint8_t)reg;
    if (s->i2c_write(s, &reg, 1) != 0) {
        return -1;
    }
    return s->i2c_read(s, val, 1);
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

MMA845x_Handle MMA845x_Init(const MMA845x_Config *config) {
    if (!config) {
        return NULL;
    }
    MMA845x_Handle mma845x = (MMA845x_Handle)calloc(1, sizeof(struct MMA845x_PrivateHandle));
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "calloc failed.");
#endif /* MMA845X_DEBUG */
        return NULL;
    }
    mma845x->address   = config->address;
    mma845x->i2c_read  = config->i2c_read;
    mma845x->i2c_write = config->i2c_write;
    mma845x->delay_ms  = config->delay_ms;
    mma845x->user_cttx = config->user_ctx;
#ifdef MMA845X_DEBUG
    mma845x->log_error = config->log_error;
#endif /* MMA845X_DEBUG */

    if (!mma845x->i2c_read || !mma845x->i2c_write || !mma845x->delay_ms) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "i2c_read, i2c_write or delay_ms is NULL.");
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

MMA845x_DeviceId MMA845x_GetDeviceId(MMA845x_Handle s) {
    if (!s || !s->i2c_read) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(s, "s or s->i2c_read is NULL.");
#endif /* MMA845X_DEBUG */
        return MMA845X_DEVICEID_NONE;
    }

    uint8_t device_id = 0x00;

    if (mma845x_read_reg(s, MMA845X_REGADDR_WHO_AM_I, &device_id) != 0) {
        return MMA845X_DEVICEID_NONE;
    }

    return device_id;
}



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

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (enable) {
        if (mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(1)) != 0) {
            return MMA845X_FAIL;
        }
    } else {
        if (mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(1)) != 0) {
            return MMA845X_FAIL;
        }
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

MMA845x_Status MMA845x_EnableLNoise(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (enable) {
        if (mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(2)) != 0) {
            return MMA845X_FAIL;
        }
    } else {
        if (mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_BIT_MASK(2)) != 0) {
            return MMA845X_FAIL;
        }
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

MMA845x_Status MMA845x_SetDataRateSelection(MMA845x_Handle s, MMA845x_DataRateSelection dr) {
    if (!s || dr > MMA845X_DR_7) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (mma845x_update_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_DR_MASK, (dr << 3)) != 0) {
        return MMA845X_FAIL;
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

MMA845x_Status MMA845x_SetSleepModeRate(MMA845x_Handle s, MMA845x_SleepModeRate aslp_rate) {
    if (!s || aslp_rate > MMA845X_ASLPRATE_3) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (mma845x_update_reg_bits(s, MMA845X_REGADDR_CTRL_REG1, MMA845X_ASLPRATE_MASK, (aslp_rate << 6)) != 0) {
        return MMA845X_FAIL;
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

/*===============CTRL_REG2============= */

MMA845x_Status MMA845x_SetPowerMode(MMA845x_Handle s, MMA845x_PowerMode pmode) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    MMA845x_Status s = mma845x_update_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_PMODE_MASK, pmode) == 0 ? MMA845X_OK :MMA845X_FAIL;
    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return s;
}


MMA845x_Status MMA845x_EnableAutoSleep(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (enable) {
        if (mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(2)) != 0) {
            return MMA845X_FAIL;
        }
    } else {
        if (mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(2)) != 0) {
            return MMA845X_FAIL;
        }
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

MMA845x_Status MMA845x_SetSleepPowerMode(MMA845x_Handle s, MMA845x_PowerMode pmode) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (mma845x_update_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_PMODESLEEP_MASK, (pmode << 3)) != 0) {
        return MMA845X_FAIL;
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

/** @brief Software reset. */
MMA845x_Status MMA845x_SoftwareReset(MMA845x_Handle s) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(6)) == 0 ? MMA845X_OK : MMA845X_FAIL; 
}

MMA845x_Status MMA845x_EnableSelfTest(MMA845x_Handle s, bool enable) {
    if (!s) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_FAIL;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    if (enable) {
        if (mma845x_set_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(7)) != 0) {
            return MMA845X_FAIL;
        }
    } else {
        if (mma845x_clear_reg_bits(s, MMA845X_REGADDR_CTRL_REG2, MMA845X_BIT_MASK(7)) != 0) {
            return MMA845X_FAIL;
        }
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}


/** @brief Set Full-scale range. */
MMA845x_Status MMA845x_SetFullScaleRange(MMA845x_Handle s, MMA845x_FullScaleRange range) {
    if (!s || range > MMA845X_FSRANGE_8G) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_ERROR_I2C;
    } else if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    uint8_t xyz_data_config_reg;
    if (mma845x_read_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, &xyz_data_config_reg) != 0) {
        return MMA845X_ERROR_I2C;
    }

    if (mma845x_write_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, ((xyz_data_config_reg & 0xFC/*11111100*/) | range)) != MMA845X_OK) {
        return MMA845X_ERROR_I2C;
    }

    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return MMA845X_OK;
}

/** @brief Set High Pass Filter. */
MMA845x_Status MMA845x_SetHighPassFilter(MMA845x_Handle s, MMA845x_HpfCutoff cutoff) {
    if (!s || (cutoff != MMA845X_HPFCUTOFF_NONE && cutoff > MMA845X_HPFCUTOFF_3)) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_SystemMode mode = MMA845x_GetSystemMode(s);
    if (mode == MMA845X_SYSMODE_INVALID) {
        return MMA845X_ERROR_I2C;
    }
    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, false);
    }

    MMA845x_Status status = MMA845X_OK;
    uint8_t xyz_data_cfg = 0;
    if (mma845x_read_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, &xyz_data_cfg) != 0) {
        status = MMA845X_ERROR_I2C;
        goto restore;
    }

    if (cutoff == MMA845X_HPFCUTOFF_NONE) {
        xyz_data_cfg &= (uint8_t)~0x10u;
    } else {
        uint8_t hpf_cutoff = 0;
        if (mma845x_read_reg(s, MMA845X_REGADDR_HP_FILTER_CUTOFF, &hpf_cutoff) != 0) {
            status = MMA845X_ERROR_I2C;
            goto restore;
        }
        hpf_cutoff = (uint8_t)((hpf_cutoff & ~0x03u) | ((uint8_t)cutoff & 0x03u));
        if (mma845x_write_reg(s, MMA845X_REGADDR_HP_FILTER_CUTOFF, hpf_cutoff) != 0) {
            status = MMA845X_ERROR_I2C;
            goto restore;
        }
        xyz_data_cfg |= 0x10u;
    }

    if (mma845x_write_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, xyz_data_cfg) != 0) {
        status = MMA845X_ERROR_I2C;
    }

restore:
    if (mode != MMA845X_SYSMODE_STANDBY) {
        MMA845x_SetActive(s, true);
    }
    return status;
}

MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle s, MMA845x_MeasurementData *d) {
    if (!s || !d) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t cfg, ctrl;
    if (mma845x_read_reg(s, MMA845X_REGADDR_XYZ_DATA_CFG, &cfg) != 0 || mma845x_read_reg(s, MMA845X_REGADDR_CTRL_REG1, &ctrl) != 0) {
        return MMA845X_ERROR_I2C;
    }

    const uint8_t range = cfg & 0x03u;
    if (range == MMA845X_FSRANGE_RESERVED) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    /* F_READ skips the LSB registers during auto-increment. */
    const size_t stride = (ctrl & 0x02u) ? 1u : 2u;
    uint8_t reg = MMA845X_REGADDR_OUT_X_MSB;
    uint8_t data[6];
    if (s->i2c_write(s, &reg, 1) != 0 ||
        s->i2c_read(s, data, 3u * stride) != 0) {
        return MMA845X_ERROR_I2C;
    }

    /* Samples are left-aligned, so bit 15 is the sign at every resolution. */
    const float scale = (float)(2u << range) / 32768.0f;
    float xyz[3];
    for (size_t i = 0; i < 3; ++i) {
        int32_t raw = (int32_t)data[i * stride] << 8;
        if (stride == 2u) {
            raw |= data[i * stride + 1u];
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
