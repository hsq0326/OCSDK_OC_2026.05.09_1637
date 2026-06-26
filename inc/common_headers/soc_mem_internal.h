/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description: MEM INTERNAL HEADER,NOT FOR SDK
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */

#ifndef __SOC_MEM_INTERNAL_H__
#define __SOC_MEM_INTERNAL_H__
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "soc_mem.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define EXT_MEM_RETENTION      0x00000000     /* retention memory */
#define EXT_MEM_HW_PD          0x00010000     /* hard power down memory */
#define EXT_MEM_SHARE_PD       0x00020000     /* share memory */
#define EXT_MEM_PKT_PD         0x00040000     /* soft power down memory */
#define EXT_MEM_SW_PD          0x00080000     /* soft power down memory */
#define EXT_MEM_RETENTION_MASK 0x000F0000

#define EXT_MEM_PROTOCAL  0x100  /* protocol */
#define EXT_MEM_REFERENCE 0x400  /* reference */
#define EXT_MEM_PLATFORM  0x800  /* platform */
#define EXT_MEM_SDK       0x1000 /* application */
#define EXT_MEM_DIAG      0x2000 /* application */

/* share AP */
#define EXT_MEM_SHARED_SW_BUF     (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | EXT_MEM_SDK | 0x01)

/* protocol */
#define EXT_MEM_ASN1_BUF     (EXT_MEM_HW_PD | EXT_MEM_PROTOCAL | 0x01)
#define EXT_MEM_CRYPTO_BUF   (EXT_MEM_HW_PD | EXT_MEM_PROTOCAL | 0x02)
#define EXT_MEM_ROHC_BUF     (EXT_MEM_RETENTION | EXT_MEM_PROTOCAL | 0x03)
#define EXT_MEM_STACK_MESSAGE_BUF     (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | 0x0A)

/* application */
#define EXT_MEM_APP_RETENTION_BUF    (EXT_MEM_RETENTION | EXT_MEM_SDK | 0x01)
#define EXT_MEM_APP_SW_BUF           (EXT_MEM_SW_PD | EXT_MEM_SDK | 0x01)
#define EXT_MEM_APP_HW_BUF           (EXT_MEM_HW_PD | EXT_MEM_SDK | 0x01)

/* LL1 layer: 0x04 */
#define EXT_MEM_LL1_RETENTION_BUF     (EXT_MEM_RETENTION | EXT_MEM_PROTOCAL | 0x04)
#define EXT_MEM_LL1_SW_BUF            (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | 0x04)
#define EXT_MEM_LL1_HW_BUF            (EXT_MEM_HW_PD | EXT_MEM_PROTOCAL | 0x04)

/* MAC layer: 0x05 */
#define EXT_MEM_MAC_RETENTION_BUF     (EXT_MEM_RETENTION | EXT_MEM_PROTOCAL | 0x05)
#define EXT_MEM_MAC_SW_BUF            (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | 0x05)
#define EXT_MEM_MAC_HW_BUF            (EXT_MEM_HW_PD | EXT_MEM_PROTOCAL | 0x05)

/* RLC layer: 0x06 */
#define EXT_MEM_RLC_RETENTION_BUF     (EXT_MEM_RETENTION | EXT_MEM_PROTOCAL | 0x06)
#define EXT_MEM_RLC_SW_BUF            (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | 0x06)
#define EXT_MEM_RLC_HW_BUF            (EXT_MEM_HW_PD | EXT_MEM_PROTOCAL | 0x06)

/* PDCP layer: 0x07 */
#define EXT_MEM_PDCP_RETENTION_BUF    (EXT_MEM_RETENTION | EXT_MEM_PROTOCAL | 0x07)
#define EXT_MEM_PDCP_SW_BUF           (EXT_MEM_SW_PD | EXT_MEM_PROTOCAL | 0x07)

void *uapi_malloc_panicking(size_t size);
void *uapi_zalloc(size_t size);
void *uapi_malloc_panicking_pkt_pd(size_t size);
void *uapi_malloc_panicking_shr_pd(size_t size);
void *uapi_malloc_panicking_hw_pd(size_t size);
void *uapi_malloc_panicking_sw_pd(size_t size);
/**
 * @brief malloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_malloc_pd(uint32_t id, size_t size);
/**
 * @brief free ram that can be power down in deepsleep if the internal count is 0.
 */
void uapi_free_pd(uint32_t id, void *ptr);
/**
 * @brief zalloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_zalloc_pd(uint32_t id, size_t size);

/**
 * @brief malloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_malloc_shr_pd(size_t size);

/**
 * @brief zalloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_zalloc_shr_pd(size_t size);

/**
 * @brief malloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_malloc_hw_pd(size_t size);

/**
 * @brief zalloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_zalloc_hw_pd(size_t size);

/**
 * @brief malloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_malloc_sw_pd(size_t size);

/**
 * @brief zalloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_zalloc_sw_pd(size_t size);

/**
 * @brief malloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_malloc_pkt_pd(size_t size);

/**
 * @brief zalloc ram that can be power down in deepsleep if the internal count is 0.
 */
void *uapi_zalloc_pkt_pd(size_t size);

void uapi_mem_register_pd_hook(soc_malloc_pd_hook malloc_hook, soc_free_pd_hook free_hook);

/**
 * @}
 */
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
