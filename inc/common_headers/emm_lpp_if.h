/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_EMM_LPP_IF_H
#define HI2131_L3_NAS_EMM_LPP_IF_H

#if defined (NAS_FEATURE_LPP) || defined (UT_TEST)
#include <stdint.h>
#include "stack_message.h"
#include "emm_interface.h"

#include "emm_interface.h"

/**
 * @brief LPP Data structure
 */
typedef struct {
    uint16_t len;
    uint8_t *ptr;  /*!< allocated memory , must be  freed by Lower layers  */

#if defined (NAS_FEATURE_LPP_ADDITONAL_INFO) || defined (ROBOT_TEST) || defined (IT_TEST)
    /* LPP does not currently use the additional info */
    uint8_t additional_info_len; /*!< length of additional info from MME for LPP */
    uint8_t *additional_info;  /*!< additional info from MME for LPP  */
#endif
} lpp_data_pdu;

/**
 * @brief LPP Requests EMM to send LPP DATA to NW
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint16_t  lpp_trans_id;
    lpp_data_pdu lpp_data; /*!< LPP Data structure to send */
} emm_lpp_data_req_t;

/**
 * @brief  EMM forwards received messages from Network to LPP
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool lcs_data;
    lpp_data_pdu lpp_data; /*!< received LPP Message */
} emm_lpp_data_ind_t;

/**
 * @brief  EMM send the lpp status
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    nas_ul_pdu_status  cause;
} emm_lpp_status_ind_t;

/**
 * @brief  EMM send the lpp data cnf
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint16_t  transport_id;
} emm_lpp_data_cnf_t;

/**
 * @brief  LPP send release to EMM
 */
typedef stack_empty_message_t emm_lpp_rel_req_t;

/**
 * @brief       EMM  sends INIT_REQ  to LPP
 */
typedef stack_empty_message_t emm_lpp_init_req_t;

typedef stack_empty_message_t emm_lpp_cell_change_ind_t;

/**
 * @brief    EMM  sends DEACTIVATE_REQ  to LPP
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    de_activation_type    deactivation_type; /*!< Deactivation scenario */
} emm_lpp_deactivate_req_t;

#endif

#endif /* end of HI2131_L3_NAS_EMM_LPP_IF_H */