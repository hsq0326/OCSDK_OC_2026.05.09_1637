#ifndef __I2C_SHARED_H__
#define __I2C_SHARED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"
#include "um_i2c.h"
#include "um_os.h"

/* I2C 总线共享锁 */
int32_t i2c_shared_init(void);
bool i2c_shared_lock(uint32_t timeout_ms);
void i2c_shared_unlock(void);

/* 在持有锁期间打开/关闭 I2C 控制器 */
int32_t i2c_shared_open(const um_i2c_cfg_t *cfg);
void i2c_shared_close(void);
bool i2c_shared_is_opened(void);

/* 当前获得锁的任务可使用的底层读写 */
int32_t i2c_shared_write_read(uint16_t slave_addr,
                              const void *write_data, uint32_t write_len,
                              void *read_data, uint32_t read_len);
int32_t i2c_shared_write(uint16_t slave_addr, const void *data, uint32_t len);
int32_t i2c_shared_read(uint16_t slave_addr, void *data, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif
