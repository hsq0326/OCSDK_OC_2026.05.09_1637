/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: RRC relevant
 */

#ifndef HI2131_L3_NAS_RRC_RELEVANT_H
#define HI2131_L3_NAS_RRC_RELEVANT_H

#include "usim_interface.h"
#include "usim_messages.h"
#include "mmc_interface.h"
#if defined UE_TYPE_NB_IOT
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    uint32_t     *target_cell_id;
} rrc_calc_mac_ind_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool    rsp_valid;     /*!< Indicate whether NAS has valid security context */
    /*! The first 16 bits of NAS-MAC form UL_NAS_MAC and the last 16 bits form XDL_NAS_MAC */
    uint8_t      nas_mac[NAS_MAC_LEN];
    uint32_t     ul_nas_count;
} rrc_calc_mac_rsp_t;
#endif

#endif