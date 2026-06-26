#include "i2c_shared.h"
#include "device_config.h"
#include "file_clock.h"
#include "um_sys.h"

#define I2C_SHARED_DEV          UM_I2C_DEV_0

static bool g_i2c_opened = false;

int32_t i2c_shared_init(void)
{
    return 0;
}

bool i2c_shared_lock(uint32_t timeout_ms)
{
    (void)timeout_ms;
    iic_clock();
    return true;
}

void i2c_shared_unlock(void)
{
    if (g_i2c_opened) {
        um_i2c_close(I2C_SHARED_DEV);
        g_i2c_opened = false;
    }
    iic_unclock();
}

int32_t i2c_shared_open(const um_i2c_cfg_t *cfg)
{
    int32_t ret;

    if (g_i2c_opened) {
        return 0;
    }

    ret = um_i2c_open(I2C_SHARED_DEV, cfg);
    if (ret == UM_I2C_OK) {
        g_i2c_opened = true;
        return 0;
    }

    /* um_i2c_open 返回负数错误码 */
    if ((ret == -UM_I2C_ERR_ALREADY_OPENED) || (ret == UM_I2C_ERR_ALREADY_OPENED)) {
        /* 可能被其他代码遗留打开，尝试关闭后重开 */
        um_i2c_close(I2C_SHARED_DEV);
        ret = um_i2c_open(I2C_SHARED_DEV, cfg);
        if (ret == UM_I2C_OK) {
            g_i2c_opened = true;
            return 0;
        }

        /* 重开仍失败，可能其他模块正持有总线；
         * 为了兼容这些模块，直接标记为已打开并尝试使用 */
        if ((ret == -UM_I2C_ERR_ALREADY_OPENED) || (ret == UM_I2C_ERR_ALREADY_OPENED)) {
            g_i2c_opened = true;
            return 0;
        }
    }

    UM_DEBUG("i2c_shared_open: failed ret=%d\n", ret);
    return -1;
}

void i2c_shared_close(void)
{
    if (g_i2c_opened) {
        um_i2c_close(I2C_SHARED_DEV);
        g_i2c_opened = false;
    }
}

bool i2c_shared_is_opened(void)
{
    return g_i2c_opened;
}

int32_t i2c_shared_write_read(uint16_t slave_addr,
                              const void *write_data, uint32_t write_len,
                              void *read_data, uint32_t read_len)
{
    if (!g_i2c_opened) {
        return UM_I2C_ERR_NOT_OPENED;
    }
    return um_i2c_write_read(I2C_SHARED_DEV, slave_addr, write_data, write_len, read_data, read_len);
}

int32_t i2c_shared_write(uint16_t slave_addr, const void *data, uint32_t len)
{
    if (!g_i2c_opened) {
        return UM_I2C_ERR_NOT_OPENED;
    }
    return um_i2c_write(I2C_SHARED_DEV, slave_addr, data, len);
}

int32_t i2c_shared_read(uint16_t slave_addr, void *data, uint32_t len)
{
    if (!g_i2c_opened) {
        return UM_I2C_ERR_NOT_OPENED;
    }
    return um_i2c_read(I2C_SHARED_DEV, slave_addr, data, len);
}
