/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef SOC_OSAL_H
#define SOC_OSAL_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int counter;
} osal_atomic;

int osal_atomic_read(osal_atomic *atomic);
void osal_atomic_set(osal_atomic *atomic, int i);
void osal_atomic_inc(osal_atomic *atomic);
void osal_atomic_dec(osal_atomic *atomic);
#ifdef __cplusplus
};
#endif
#endif /* __SOC_OSAL_H__ */
