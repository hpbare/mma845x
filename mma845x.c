#include "mma845x.h"
#include "mma845x_defs.h"
#include "mma845x_priv.h"
#include "mma845x_types.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef MMA845X_DEBUG
static void mma845x_log_error(MMA845x_Handle mma845x, const char *message) {
    if (mma845x && mma845x->log_error) {
        mma845x->log_error(message);
    }
}
#endif /* MMA845X_DEBUG */

static MMA845x_Status mma845x_write_reg(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t value) {
    uint8_t buffer[2] = {reg, value};
    return mma845x->i2c_write(mma845x, buffer, sizeof(buffer)) == 0 ? MMA845X_OK : MMA845X_ERROR_I2C;
}

static MMA845x_Status mma845x_read_reg(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t *value) {
    if (!value) {
        return MMA845X_ERROR_INVALID_ARG;
    }
    uint8_t reg_addr = (uint8_t)reg;
    return mma845x->i2c_write_read(mma845x, &reg_addr, sizeof(reg_addr), value, 1) == 0 ? MMA845X_OK : MMA845X_ERROR_I2C;
}

/** @brief Modify selected bits of a register (read-modify-write). */
static MMA845x_Status mma845x_update_reg_bits(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t bitmask, uint8_t value) {
    if (bitmask == UINT8_MAX) {
        return mma845x_write_reg(mma845x, reg, value);
    }

    uint8_t current = 0x00;
    MMA845x_Status s = mma845x_read_reg(mma845x, reg, &current);
    if (s != MMA845X_OK) {
        return s;
    }
    current = (uint8_t)((current & ~bitmask) | (value & bitmask));
    return mma845x_write_reg(mma845x, reg, current);
}

/** @brief Set selected bits of a register to 1. */
static MMA845x_Status mma845x_set_reg_bits(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t bitmask) {
    return mma845x_update_reg_bits(mma845x, reg, bitmask, bitmask);
}

/** @brief Clear selected bits of a register to 0. */
static MMA845x_Status mma845x_clear_reg_bits(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t bitmask) {
    return mma845x_update_reg_bits(mma845x, reg, bitmask, 0);
}

/** @brief Configure bits in standby and restore the previous ACTIVE state. */
static MMA845x_Status mma845x_config_reg_bits(MMA845x_Handle mma845x, MMA845x_RegisterAddress reg, uint8_t bitmask, uint8_t value) {
    uint8_t ctrl_reg1;
    MMA845x_Status s = mma845x_read_reg(mma845x, MMA845X_REGADDR_CTRL_REG1, &ctrl_reg1);
    if (s != MMA845X_OK) {
        return s;
    }

    const uint8_t active_mask = MMA845X_REGBMASK_CTRL_REG1_ACTIVE;
    const bool is_active = MMA845X_GET_BIT(ctrl_reg1, active_mask);
    if (is_active) {
        s = mma845x_write_reg(mma845x, MMA845X_REGADDR_CTRL_REG1, (uint8_t)(ctrl_reg1 & ~active_mask));
        if (s != MMA845X_OK) {
            return s;
        }
    }

    s = mma845x_update_reg_bits(mma845x, reg, bitmask, value);
    if (is_active) {
        MMA845x_Status s2 = mma845x_set_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, active_mask);
        if (s2 != MMA845X_OK) {
            return s2;
        }
    }

    return s;
}

MMA845x_Handle MMA845x_Init(const MMA845x_Config *config) {
    if (!config || ((config->address != MMA845X_I2C_ADDR_SA0_LOW) && (config->address != MMA845X_I2C_ADDR_SA0_HIGH))) {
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
        goto error;
    }
    mma845x->device_id = MMA845x_GetDeviceId(mma845x);
    if ((mma845x->device_id != MMA845X_DEVICEID_MMA8451) && (mma845x->device_id != MMA845X_DEVICEID_MMA8452) && (mma845x->device_id != MMA845X_DEVICEID_MMA8453)) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "Failed to get device ID.");
#endif /* MMA845X_DEBUG */
        goto error;
    }

    return mma845x;

error:
    free(mma845x);
    return NULL;
}

void MMA845x_Destroy(MMA845x_Handle mma845x) {
    if (mma845x) {
        free(mma845x);
    }
}

/*================== MMA845X_REGADDR_SYSMOD ================*/

MMA845x_SystemMode MMA845x_GetSystemMode(MMA845x_Handle mma845x) {
    if (!mma845x) {
        return MMA845X_SYSMODE_INVALID;
    }

    uint8_t sysmod;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_SYSMOD, &sysmod) != MMA845X_OK) {
        return MMA845X_SYSMODE_INVALID;
    }

    sysmod &= MMA845X_REGBMASK_SYSMOD;
    return (MMA845x_SystemMode)sysmod;
}

/*================== MMA845X_REGADDR_INT_SOURCE ================*/

MMA845x_Status MMA845x_GetInterruptSource(MMA845x_Handle mma845x, uint8_t *source) {
    if (!mma845x || !source) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t value = 0x00;
    MMA845x_Status status = mma845x_read_reg(mma845x, MMA845X_REGADDR_INT_SOURCE, &value);
    if (status != MMA845X_OK) {
        return status;
    }

    *source = value;
    return MMA845X_OK;
}

bool MMA845x_IsAutoSleepWakeInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_ASLP);
}

bool MMA845x_IsTransientInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_TRANS);
}

bool MMA845x_IsPortraitLandscapeInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_LNDPRT);
}

bool MMA845x_IsPulseInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_PULSE);
}

bool MMA845x_IsFreefallMotionInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_FF_MT);
}

bool MMA845x_IsDataReadyInterruptPending(MMA845x_Handle mma845x) {
    uint8_t int_source = 0x00;
    if (MMA845x_GetInterruptSource(mma845x, &int_source) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x_GetInterruptSource failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }

    return MMA845X_GET_BIT(int_source, MMA845X_REGBMASK_INT_SRC_DRDY);
}

/*================== MMA845X_REGADDR_WHO_AM_I ================*/

MMA845x_DeviceId MMA845x_GetDeviceId(MMA845x_Handle mma845x) {
    if (!mma845x || !mma845x->i2c_write_read) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x or mma845x->i2c_write_read is NULL.");
#endif /* MMA845X_DEBUG */
        return MMA845X_DEVICEID_NONE;
    }

    uint8_t device_id = 0x00;

    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_WHO_AM_I, &device_id) != MMA845X_OK) {
        return MMA845X_DEVICEID_NONE;
    }

    return device_id;
}

/* ===============XYZ_DATA_CFG========== */

/** @brief Set Full-scale range. */
MMA845x_Status MMA845x_SetFullScaleRange(MMA845x_Handle mma845x, MMA845x_FullScaleRange range) {
    if (!mma845x || range > MMA845X_FSRANGE_8G) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_XYZ_DATA_CFG, MMA845X_REGBMASK_XYZ_CFG_FS, (uint8_t)range);
}

MMA845x_Status MMA845x_EnableHighPassFilter(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_XYZ_CFG_HPF_OUT;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_XYZ_DATA_CFG, mask, enable ? mask : 0);
}

/* ===============HP_FILTER_CUTOFF========== */
/**
 * @brief Bypass high-pass filter for pulse processing function.
 */
MMA845x_Status MMA845x_BypassPulseHighPassFilter(MMA845x_Handle mma845x, bool bypass) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_HPF_PULSE_HPF_BYP;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_HP_FILTER_CUTOFF, mask, bypass ? mask : 0);
}

/**
 * @brief Enable low-pass filter for pulse processing function.
 */
MMA845x_Status MMA845x_EnableLowPassFilter(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_HPF_PULSE_LPF_EN;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_HP_FILTER_CUTOFF, mask, enable ? mask : 0);
}


/** @brief Set High Pass Filter. */
MMA845x_Status MMA845x_SetHighPassFilterCutoff(MMA845x_Handle mma845x, MMA845x_HpfCutoff cutoff) {
    if (!mma845x || cutoff > MMA845X_HPFCUTOFF_3) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_HP_FILTER_CUTOFF, MMA845X_REGBMASK_HPF_SEL, cutoff);
}


/*================== MMA845X_REGADDR_PL_STATUS ================*/

MMA845x_Status MMA845x_GetPortraitLandscapeStatus(MMA845x_Handle mma845x, MMA845x_PortraitLandscape *status) {
    if (!mma845x || !status) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t value = 0x00;
    MMA845x_Status s = mma845x_read_reg(mma845x, MMA845X_REGADDR_PL_STATUS, &value);
    if (s != MMA845X_OK) {
        return s;
    }

    status->NEWLP = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PL_STATUS_NEWLP);
    status->LO    = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PL_STATUS_LO);
    status->LAPO  = MMA845X_GET_BITS(value, MMA845X_REGBMASK_PL_STATUS_LAPO) >> MMA845X_PL_STATUS_LAPO_SHIFT;
    status->BAFRO = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PL_STATUS_BAFRO);

    return MMA845X_OK;
}

/*================== MMA845X_REGADDR_PL_CFG ================*/

MMA845x_Status MMA845x_SetPortraitLandscapeDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode) {
    if (!mma845x || dcmode > MMA845X_DCMODE_CLEAR) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_PL_CFG_DBCNTM;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PL_CFG, mask, (dcmode == MMA845X_DCMODE_CLEAR) ? mask : 0);
}

MMA845x_Status MMA845x_EnablePortraitLandscapeDetection(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_PL_CFG_PL_EN;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PL_CFG, mask, (enable) ? mask : 0);
}

/*================== MMA845X_REGADDR_PL_COUNT ================*/

MMA845x_Status MMA845x_SetPortraitLandscapeDebounceCount(MMA845x_Handle mma845x, uint8_t count) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PL_COUNT, MMA845X_REGBMASK_PL_COUNT, count);
}

/*================== MMA845X_REGADDR_PL_BF_ZCOMP ================*/

/*================== MMA845X_REGADDR_PL_THS_REG ================*/

/*================== MMA845X_REGADDR_FF_MT_CFG ===================*/

MMA845x_Status MMA845x_EnableFreefallMotionEventLatch(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_FF_MT_CFG_ELE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_CFG, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetFreefallMotionDetectionLogic(MMA845x_Handle mma845x, MMA845x_FreefallMotionDetectionLogic dlogic) {
    if (!mma845x || dlogic > MMA845X_FFMT_DLOGIC_MOTION) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_FF_MT_CFG_OAE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_CFG, mask, (dlogic == MMA845X_FFMT_DLOGIC_MOTION) ? mask : 0);
}

MMA845x_Status MMA845x_SetFreefallMotionAxes(MMA845x_Handle mma845x, uint8_t axes) {
    if (!mma845x || (axes & ~MMA845X_AXIS_ALL) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = (uint8_t)(MMA845X_REGBMASK_FF_MT_CFG_XEFE | MMA845X_REGBMASK_FF_MT_CFG_YEFE | MMA845X_REGBMASK_FF_MT_CFG_ZEFE);
    uint8_t value = 0x00;
    if (axes & MMA845X_AXIS_X) {
        value |= MMA845X_REGBMASK_FF_MT_CFG_XEFE;
    }
    if (axes & MMA845X_AXIS_Y) {
        value |= MMA845X_REGBMASK_FF_MT_CFG_YEFE;
    }
    if (axes & MMA845X_AXIS_Z) {
        value |= MMA845X_REGBMASK_FF_MT_CFG_ZEFE;
    }
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_CFG, mask, value);
}

/*================== MMA845X_REGADDR_FF_MT_SRC ===================*/

MMA845x_Status MMA845x_GetFreefallMotionStatus(MMA845x_Handle mma845x, MMA845x_FreefallMotionStatus *fmstatus) {
    if (!mma845x || !fmstatus) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t value;
    MMA845x_Status s = mma845x_read_reg(mma845x, MMA845X_REGADDR_FF_MT_SRC, &value);
    if (s != MMA845X_OK) {
        return s;
    }

    fmstatus->ZHP = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_ZHP);
    fmstatus->ZHE = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_ZHE);
    fmstatus->YHP = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_YHP);
    fmstatus->YHE = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_YHE);
    fmstatus->XHP = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_XHP);
    fmstatus->XHE = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_XHE);
    fmstatus->EA  = MMA845X_GET_BIT(value, MMA845X_REGBMASK_FF_MT_SRC_EA);

    return MMA845X_OK;
}

/*================== MMA845X_REGADDR_FF_MT_THS ================*/

MMA845x_Status MMA845x_SetFreefallMotionDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode) {
    if (!mma845x || dcmode > MMA845X_DCMODE_CLEAR) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_FF_MT_THS_DBCNTM;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_THS, MMA845X_REGBMASK_FF_MT_THS_DBCNTM, (dcmode == MMA845X_DCMODE_CLEAR) ? mask : 0);
}

MMA845x_Status MMA845x_SetFreefallMotionThreshold(MMA845x_Handle mma845x, uint8_t threshold) {
    if (!mma845x || threshold > MMA845X_FFMT_THRESHOLD_MAX) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_THS, MMA845X_REGBMASK_FF_MT_THS, threshold);
}

/*================== MMA845X_REGADDR_FF_MT_COUNT ================*/

MMA845x_Status MMA845x_SetFreefallMotionDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }


    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_FF_MT_COUNT, MMA845X_REGBMASK_FF_MT_COUNT, dscount);
}

/*================== MMA845X_REGADDR_TRANSIENT_CFG ================*/

MMA845x_Status MMA845x_EnableTransientEventLatch(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_TRANSIENT_CFG_ELE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_CFG, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetTransientAxes(MMA845x_Handle mma845x, uint8_t axes) {
    if (!mma845x || (axes & ~MMA845X_AXIS_ALL) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = (uint8_t)(MMA845X_REGBMASK_TRANSIENT_CFG_XTEFE | MMA845X_REGBMASK_TRANSIENT_CFG_YTEFE | MMA845X_REGBMASK_TRANSIENT_CFG_ZTEFE);
    uint8_t value = 0x00;
    if (axes & MMA845X_AXIS_X) {
        value |= MMA845X_REGBMASK_TRANSIENT_CFG_XTEFE;
    }
    if (axes & MMA845X_AXIS_Y) {
        value |= MMA845X_REGBMASK_TRANSIENT_CFG_YTEFE;
    }
    if (axes & MMA845X_AXIS_Z) {
        value |= MMA845X_REGBMASK_TRANSIENT_CFG_ZTEFE;
    }
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_CFG, mask, value);
}

MMA845x_Status MMA845x_BypassTransientHighPassFilter(MMA845x_Handle mma845x, bool bypass) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_TRANSIENT_CFG_HPF_BYP;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_CFG, mask, bypass ? mask : 0);
}

/*================== MMA845X_REGADDR_TRANSIENT_SRC ================*/

MMA845x_Status MMA845x_GetTransientStatus(MMA845x_Handle mma845x, MMA845x_TransientStatus *tstatus) {
    if (!mma845x || !tstatus) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t value;
    MMA845x_Status s = mma845x_read_reg(mma845x, MMA845X_REGADDR_TRANSIENT_SRC, &value);
    if (s != MMA845X_OK) {
        return s;
    }

    tstatus->X_Trans_Pol = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_XPOL);
    tstatus->XTRANSE     = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_XTRANSE);
    tstatus->Y_Trans_Pol = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_YPOL);
    tstatus->YTRANSE     = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_YTRANSE);
    tstatus->Z_Trans_Pol = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_ZPOL);
    tstatus->ZTRANSE     = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_ZTRANSE);
    tstatus->EA          = MMA845X_GET_BIT(value, MMA845X_REGBMASK_TRANSIENT_SRC_EA);

    return MMA845X_OK;
}

/*================== MMA845X_REGADDR_TRANSIENT_THS ================*/

MMA845x_Status MMA845x_SetTransientDebounceCounterMode(MMA845x_Handle mma845x, MMA845x_DebounceCounterMode dcmode) {
    if (!mma845x || dcmode > MMA845X_DCMODE_CLEAR) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_TRANSIENT_THS_DBCNTM;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_THS, MMA845X_REGBMASK_TRANSIENT_THS_DBCNTM, (dcmode == MMA845X_DCMODE_CLEAR) ? mask : 0);
}

MMA845x_Status MMA845x_SetTransientThreshold(MMA845x_Handle mma845x, uint8_t threshold) {
    if (!mma845x || threshold > MMA845X_TRANSIENT_THRESHOLD_MAX) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_THS, MMA845X_REGBMASK_TRANSIENT_THS, threshold);
}

/*================== MMA845X_REGADDR_TRANSIENT_COUNT ================*/

MMA845x_Status MMA845x_SetTransientDebounceSampleCount(MMA845x_Handle mma845x, uint8_t dscount) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }


    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_TRANSIENT_COUNT, MMA845X_REGBMASK_TRANSIENT_COUNT, dscount);
}



/*================== MMA845X_REGADDR_PULSE_CFG ================*/

MMA845x_Status MMA845x_EnableDoublePulseAbort(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_PULSE_CFG_DPA;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_CFG, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnablePulseEventLatch(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_PULSE_CFG_ELE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_CFG, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetSinglePulseAxes(MMA845x_Handle mma845x, uint8_t axes) {
    if (!mma845x || (axes & ~MMA845X_AXIS_ALL) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = (uint8_t)(MMA845X_REGBMASK_PULSE_CFG_XSPEFE | MMA845X_REGBMASK_PULSE_CFG_YSPEFE | MMA845X_REGBMASK_PULSE_CFG_ZSPEFE);
    uint8_t value = 0x00;
    if (axes & MMA845X_AXIS_X) {
        value |= MMA845X_REGBMASK_PULSE_CFG_XSPEFE;
    }
    if (axes & MMA845X_AXIS_Y) {
        value |= MMA845X_REGBMASK_PULSE_CFG_YSPEFE;
    }
    if (axes & MMA845X_AXIS_Z) {
        value |= MMA845X_REGBMASK_PULSE_CFG_ZSPEFE;
    }
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_CFG, mask, value);
}

MMA845x_Status MMA845x_SetDoublePulseAxes(MMA845x_Handle mma845x, uint8_t axes) {
    if (!mma845x || (axes & ~MMA845X_AXIS_ALL) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = (uint8_t)(MMA845X_REGBMASK_PULSE_CFG_XDPEFE | MMA845X_REGBMASK_PULSE_CFG_YDPEFE | MMA845X_REGBMASK_PULSE_CFG_ZDPEFE);
    uint8_t value = 0x00;
    if (axes & MMA845X_AXIS_X) {
        value |= MMA845X_REGBMASK_PULSE_CFG_XDPEFE;
    }
    if (axes & MMA845X_AXIS_Y) {
        value |= MMA845X_REGBMASK_PULSE_CFG_YDPEFE;
    }
    if (axes & MMA845X_AXIS_Z) {
        value |= MMA845X_REGBMASK_PULSE_CFG_ZDPEFE;
    }
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_CFG, mask, value);
}


/*================== MMA845X_REGADDR_PULSE_SRC ================*/

MMA845x_Status MMA845x_GetPulseStatus(MMA845x_Handle mma845x, MMA845x_PulseStatus *pstatus) {
    if (!mma845x || !pstatus) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t value;
    MMA845x_Status s = mma845x_read_reg(mma845x, MMA845X_REGADDR_PULSE_SRC, &value);
    if (s != MMA845X_OK) {
        return s;
    }

    pstatus->PolX = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_POLX);
    pstatus->PolY = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_POLY);
    pstatus->PolZ = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_POLZ);
    pstatus->DPE  = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_DPE);
    pstatus->AxX  = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_AXX);
    pstatus->AxY  = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_AXY);
    pstatus->AxZ  = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_AXZ);
    pstatus->EA   = MMA845X_GET_BIT(value, MMA845X_REGBMASK_PULSE_SRC_EA);

    return MMA845X_OK;
}

/*================== MMA845X_REGADDR_PULSE_THSX ================*/


MMA845x_Status MMA845x_SetPulseXThreshold(MMA845x_Handle mma845x, uint8_t xthreshold) {
    if (!mma845x || xthreshold > MMA845X_PULSE_THRESHOLD_MAX) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_THSX, MMA845X_REGBMASK_PULSE_THS, xthreshold);
}

/*================== MMA845X_REGADDR_PULSE_THSX ================*/


MMA845x_Status MMA845x_SetPulseYThreshold(MMA845x_Handle mma845x, uint8_t ythreshold) {
    if (!mma845x || ythreshold > MMA845X_PULSE_THRESHOLD_MAX) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_THSY, MMA845X_REGBMASK_PULSE_THS, ythreshold);
}

/*================== MMA845X_REGADDR_PULSE_THSX ================*/


MMA845x_Status MMA845x_SetPulseZThreshold(MMA845x_Handle mma845x, uint8_t zthreshold) {
    if (!mma845x || zthreshold > MMA845X_PULSE_THRESHOLD_MAX) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_THSZ, MMA845X_REGBMASK_PULSE_THS, zthreshold);
}

/*================== MMA845X_REGADDR_PULSE_TMLT ================*/

MMA845x_Status MMA845x_SetPulseTimeLimit(MMA845x_Handle mma845x, uint8_t ltime) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_TMLT, MMA845X_REGBMASK_PULSE_TMLT, ltime);
}

/*================== MMA845X_REGADDR_PULSE_LTCY ================*/

MMA845x_Status MMA845x_SetPulseLatencyLimit(MMA845x_Handle mma845x, uint8_t latency) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_LTCY, MMA845X_REGBMASK_PULSE_LTCY, latency);
}

/*================== MMA845X_REGADDR_PULSE_WIND ================*/

MMA845x_Status MMA845x_SetSecondPulseTimeWindow(MMA845x_Handle mma845x, uint8_t sptime) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_PULSE_WIND, MMA845X_REGBMASK_PULSE_WIND, sptime);
}

/*================== MMA845X_REGADDR_ASLP_COUNT ================*/

MMA845x_Status MMA845x_SetAutoSleepCount(MMA845x_Handle mma845x, uint8_t count) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_ASLP_COUNT, MMA845X_REGBMASK_ASLP_COUNT, count);
}

/*================== MMA845X_REGADDR_CTRL_REG1 ================*/

MMA845x_Status MMA845x_SetActive(MMA845x_Handle mma845x, bool active) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    if (active) {
        return mma845x_set_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, MMA845X_REGBMASK_CTRL_REG1_ACTIVE);
    }
    return mma845x_clear_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, MMA845X_REGBMASK_CTRL_REG1_ACTIVE);
}


MMA845x_Status MMA845x_EnableFastRead(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG1_F_READ;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableLNoise(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG1_LNOISE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetDataRateSelection(MMA845x_Handle mma845x, MMA845x_DataRateSelection dr) {
    if (!mma845x || dr > MMA845X_DR_7) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, MMA845X_REGBMASK_CTRL_REG1_DR, (uint8_t)(dr << MMA845X_CTRL_REG1_DR_SHIFT));
}

MMA845x_Status MMA845x_SetSleepModeRate(MMA845x_Handle mma845x, MMA845x_SleepModeRate aslp_rate) {
    if (!mma845x || aslp_rate > MMA845X_ASLPRATE_3) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG1, MMA845X_REGBMASK_CTRL_REG1_ASLP_RATE, (uint8_t)(aslp_rate << MMA845X_CTRL_REG1_ASLP_RATE_SHIFT));
}

/*===============CTRL_REG2============= */

MMA845x_Status MMA845x_SetPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode) {
    if (!mma845x || pmode > MMA845X_PMODE_LOWPOWER) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG2, MMA845X_REGBMASK_CTRL_REG2_MODS, pmode);
}


MMA845x_Status MMA845x_EnableAutoSleep(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG2_SLPE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG2, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_SetSleepPowerMode(MMA845x_Handle mma845x, MMA845x_PowerMode pmode) {
    if (!mma845x || pmode > MMA845X_PMODE_LOWPOWER) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG2, MMA845X_REGBMASK_CTRL_REG2_SMODS, (uint8_t)(pmode << MMA845X_CTRL_REG2_SMODS_SHIFT));
}

/** @brief Software reset. */
MMA845x_Status MMA845x_SoftwareReset(MMA845x_Handle mma845x) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    MMA845x_Status s = mma845x_set_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG2, MMA845X_REGBMASK_CTRL_REG2_RST);
    if (s == MMA845X_OK) {
        mma845x->delay_ms(MMA845X_BOOT_TIME_MS);
    }
    return s;
}

MMA845x_Status MMA845x_EnableSelfTest(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG2_ST;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG2, mask, enable ? mask : 0);
}

/**============= CTRL_REG3============== */

MMA845x_Status MMA845x_SetDrainSelection(MMA845x_Handle mma845x, MMA845x_DrainSelection ds) {
    if (!mma845x || ds > MMA845X_DS_OPENDRAIN) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_PP_OD;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, (ds == MMA845X_DS_OPENDRAIN) ? mask : 0);
}

MMA845x_Status MMA845x_SetInterruptPolarity(MMA845x_Handle mma845x, MMA845x_InterruptPolarity polarity) {
    if (!mma845x || polarity > MMA845X_IPOL_ACTIVEHIGH) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_IPOL;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, (polarity == MMA845X_IPOL_ACTIVEHIGH) ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakeFreefallMotion(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_WAKE_FF_MT;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakePulse(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_WAKE_PULSE;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakePortraitLandscape(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_WAKE_LNDPRT;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

MMA845x_Status MMA845x_EnableWakeTransient(MMA845x_Handle mma845x, bool enable) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    const uint8_t mask = MMA845X_REGBMASK_CTRL_REG3_WAKE_TRANS;
    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG3, mask, enable ? mask : 0);
}

/**============= CTRL_REG4 / CTRL_REG5 ============== */

MMA845x_Status MMA845x_EnableInterrupt(MMA845x_Handle mma845x, uint8_t sources, bool enable) {
    if (!mma845x || sources == 0 || (sources & ~MMA845X_INTSOURCE_ALL_MASK) != 0) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG4, sources, enable ? sources : 0);
}

MMA845x_Status MMA845x_SetInterruptPin(MMA845x_Handle mma845x, uint8_t sources, MMA845x_InterruptPin pin) {
    if (!mma845x || sources == 0 || (sources & ~MMA845X_INTSOURCE_ALL_MASK) != 0 || pin > MMA845X_INT_PIN_INT1) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_CTRL_REG5, sources, (pin == MMA845X_INT_PIN_INT1) ? sources : 0);
}

/* ======================= STATUS ================*/

bool MMA845x_IsOverwritten(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_ZYXOW);
}

bool MMA845x_IsXOverwritten(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_XOW);
}

bool MMA845x_IsYOverwritten(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_YOW);
}

bool MMA845x_IsZOverwritten(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_ZOW);
}

bool MMA845x_IsNewDataReady(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_ZYXDR);
}

bool MMA845x_IsNewXDataReady(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_XDR);
}

bool MMA845x_IsNewYDataReady(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_YDR);
}

bool MMA845x_IsNewZDataReady(MMA845x_Handle mma845x) {
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "MMA845x handle is NULL.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    uint8_t status_reg = 0x00;
    if (mma845x_read_reg(mma845x, MMA845X_REGADDR_STATUS, &status_reg) != MMA845X_OK) {
#ifdef MMA845X_DEBUG
        mma845x_log_error(mma845x, "mma845x_read_reg failed.");
#endif /* MMA845X_DEBUG */
        return false;
    }
    return MMA845X_GET_BIT(status_reg, MMA845X_REGBMASK_STATUS_ZDR);
}

MMA845x_Status MMA845x_ReadMeasurement(MMA845x_Handle mma845x, MMA845x_MeasurementData *d) {
    if (!mma845x || !d) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    uint8_t xyz_data_cfg = 0;
    uint8_t ctrl_reg1    = 0;
    MMA845x_Status s = MMA845X_OK;

    s = mma845x_read_reg(mma845x, MMA845X_REGADDR_XYZ_DATA_CFG, &xyz_data_cfg);
    if (s != MMA845X_OK) {
        return s;
    }

    s = mma845x_read_reg(mma845x, MMA845X_REGADDR_CTRL_REG1, &ctrl_reg1);
    if (s != MMA845X_OK) {
        return s;
    }

    const uint8_t fsrange = xyz_data_cfg & MMA845X_REGBMASK_XYZ_CFG_FS;
    if (fsrange == MMA845X_FSRANGE_RESERVED) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    /* F_READ skips the LSB registers during auto-increment. */
    const size_t stride = MMA845X_GET_BIT(ctrl_reg1, MMA845X_REGBMASK_CTRL_REG1_F_READ) ? 1 /*byte*/ : 2 /*byte*/; /* 8-bit or 12-bit data. */
    uint8_t reg = MMA845X_REGADDR_OUT_X_MSB;
    uint8_t data[6];
    if (mma845x->i2c_write_read(mma845x, &reg, 1, data, 3 * stride) != 0) {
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
    return s;
}

/** USER OFFSET CORRECTION REGISTER. */

MMA845x_Status MMA845x_SetXOffset(MMA845x_Handle mma845x, int8_t offset) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_OFF_X, MMA845X_REGBMASK_OFF_X, offset);
}

MMA845x_Status MMA845x_SetYOffset(MMA845x_Handle mma845x, int8_t offset) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_OFF_Y, MMA845X_REGBMASK_OFF_Y, offset);
}

MMA845x_Status MMA845x_SetZOffset(MMA845x_Handle mma845x, int8_t offset) {
    if (!mma845x) {
        return MMA845X_ERROR_INVALID_ARG;
    }

    return mma845x_config_reg_bits(mma845x, MMA845X_REGADDR_OFF_Z, MMA845X_REGBMASK_OFF_Z, offset);
}


/*============= Utility Functions ===================*/

void *MMA845x_GetUserContext(MMA845x_Handle mma845x) {
    if (!mma845x) {
        return NULL;
    }
    return mma845x->user_ctx;
}

MMA845x_Status MMA845x_SetI2cAddress(MMA845x_Handle mma845x, MMA845x_I2cAddress address) {
    if (!mma845x || ((address != MMA845X_I2C_ADDR_SA0_LOW) && (address != MMA845X_I2C_ADDR_SA0_HIGH))) {
        return MMA845X_ERROR_INVALID_ARG;
    }
    mma845x->address = address;
    return MMA845X_OK;
}

MMA845x_I2cAddress MMA845x_GetI2cAddress(MMA845x_Handle mma845x) {
    return mma845x->address;
}
