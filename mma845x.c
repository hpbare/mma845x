#include "mma845x.h"
#include "mma845x_priv.h"
#include "mma845x_types.h"

#ifdef MMA845X_DEBUG
static void mma845x_log_error(MMA845x_Handle s, const char *message) {
    s->log_error(message);
}
#endif /* MMA845X_DEBUG */

MMA845x_Handle MMA845x_Init(const MMA845x_Config *config) {
    if (!config) {
        return NULL;
    }
    MMA845x_Handle mma845x = (MMA845x_Handle)calloc(1, sizeof(struct MMA845x_PrivateHandle));
    if (!mma845x) {
#ifdef MMA845X_DEBUG
        mma845x_log_error("calloc failed.");
#endif /* MMA845X_DEBUG */
        return NULL;
    }
    mma845x->address   = config->address;
    mma845x->i2c_read  = config->i2c_read;
    mma845x->i2c_write = config->i2c_write;
    mma845x->delay_ms  = config->delay_ms;
    mma845x->user_cttx = config->user_ctx;

    if (!mma845x->i2c_read || !mma845x->i2c_write || !mma845x->delay_ms) {
#ifdef MMA845X_DEBUG
        mma845x_log_error("i2c_read, i2c_write or delay_ms is NULL.");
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
