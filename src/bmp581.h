#ifndef __BMP581_H__
#define __BMP581_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

#define BMP581_I2C_ADDR                (0x47)
#define BMP581_SAMPLE_INTERVAL_MS      (5000)

typedef struct {
    float pressure_hpa;
    float temperature_c;
    float altitude_m;
} bmp581_data_t;

int32_t bmp581_init(void);
int32_t bmp581_read(bmp581_data_t *out_data);
void bmp581_task_create(void);

#ifdef __cplusplus
}
#endif

#endif
