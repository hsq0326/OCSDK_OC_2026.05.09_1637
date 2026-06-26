/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_MAIN_H
#define HI2131_L3_NAS_ESM_MAIN_H
/*****************************************************************************
  1 Include Headfile
*****************************************************************************/

#include "nas_main.h"
#include "nas_messages.h"
#include "esm_public.h"
#include "nas_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/*****************************************************************************
  2 macro
*****************************************************************************/
#define PCO_CONT_ID_DNS_SERVER_IPV6_ADDR  0x0003
#define PCO_CONT_ID_IP_ADDR_NAS           0x000A
#define PCO_CONT_ID_IPV4_ADDR_DHCP        0x000B
#define PCO_CONT_ID_DNS_SERVER_IPV4_ADDR  0x000D
#define PCO_CONT_ID_IPV4_LINK_MTU         0x0010
#define PCO_CONT_ID_NON_IP_LINK_MTU       0x0015
#define PCO_CONT_ID_APN_RATE_CTRL_PARAM   0x0016
#define PCO_CONT_ID_PS_DATA_OFF_SUPPORT   0x0017
#define PCO_CONT_ID_EXCPTN_APN_RATE_PARAM 0x0019
#define PCO_CONT_ID_P_CSCF_IPV6_ADDR      0x0001
#define PCO_CONT_ID_IM_CN_SINGNALLING     0x0002
#define PCO_CONT_ID_P_CSCF_IPV4_ADDR      0x000C
#define PCO_CONT_ID_MSISDN                0x000E
#define PCO_CONT_ID_IPCP                  0x8021

/*****************************************************************************
  3 Massage Declare
*****************************************************************************/


/*****************************************************************************
  4 Enum
*****************************************************************************/
typedef enum {
    PANIC_ESM_PDN_NO_CAUSE = 0,
    PANIC_ESM_PDN_UNABLE_TO_CREATE_SEMAPHORE,
    PANIC_ESM_PDN_UNABLE_TO_TAKE_SEMAPHORE,
    PANIC_ESM_PDN_UNABLE_TO_GIVE_SEMAPHORE,
    PANIC_ESM_APN_UNABLE_TO_CREATE_SEMAPHORE,
    PANIC_ESM_APN_UNABLE_TO_TAKE_SEMAPHORE,
    PANIC_ESM_APN_UNABLE_TO_GIVE_SEMAPHORE,
} esm_panic_id;

/*****************************************************************************
   5 STRUCT
*****************************************************************************/


/*****************************************************************************
  6 UNION
*****************************************************************************/


/*****************************************************************************
  7 Extern Global Variable
*****************************************************************************/


/*****************************************************************************
  8 Fuction Extern
*****************************************************************************/
void esm_init(void);
void esm_task_dispatcher(void* context, void* wrapper);
void esm_task_entry(void* context, void* wrapper);
void esm_set_esm_available(bool available);
bool esm_get_esm_available(void);
void esm_clear_apn_pdn_type(bool is_rejected);
void esm_start_retrans_pti_timer_instead(esm_pt_info_t *pti_ctx);
esm_apn_adapt_t* esm_get_g_adapt_apn(void);
void esm_set_max_apn_no_response_times(uint8_t times);
uint8_t esm_get_max_apn_no_response_times(void);
void esm_reactive_not_emer_attach_pdn(uint8_t cid);

#ifdef NAS_FEATURE_AUTO_APN
void esm_set_nv_auto_apn_enable(bool enable);
bool esm_get_nv_auto_apn_enable(void);
#endif

#ifdef SUPPORT_VOLTE_IMSA
void esm_set_attach_for_ims(bool enable);
bool esm_get_attach_for_ims(void);
#endif

#ifdef __cplusplus
    #if __cplusplus
                }
    #endif
#endif
        
        
#endif

