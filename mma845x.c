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

static int mma845x_write_reg(MMA845x_Handle s, uint8_t reg, uint8_t val) {
    uint8_t buffer[2] = {reg, val};
    return s->i2c_write(s, buffer, sizeof(buffer));
}

static int mma845x_read_reg(MMA845x_Handle s, uint8_t reg, uint8_t *val) {
    if (!val) {
        return -1;
    }
    if (s->i2c_write(s, &reg, 1) != 0) {
        return -1;
    }
    return s->i2c_read(s, val, 1);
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

void MMA845x_SetActive(MMA845x_Handle s, bool active) {
    if (!s) {
        return ;
    }

    uint8_t ctrl_reg1_reg;
    if (mma845x_read_reg(s, MMA845X_REGADDR_CTRL_REG1, &ctrl_reg1_reg) != 0) {
        return ;
    }

    /* BIT0 = 1 is ACTIVE. */
    if (active) {
        ctrl_reg1_reg |= 0x01;
    } else {
        ctrl_reg1_reg &= 0xFE;
    }

    if (mma845x_write_reg(s, MMA845X_REGADDR_CTRL_REG1, ctrl_reg1_reg) != 0) {
        return ;
    }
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

    return MMA845X_OK;
}