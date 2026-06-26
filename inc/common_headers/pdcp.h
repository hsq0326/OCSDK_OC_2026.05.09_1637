/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: L2 PDCP Header
 */
#ifndef L2_PDCP_H
#define L2_PDCP_H

#include "soc_types.h"
#include "stack_message.h"
#include "pdcp_messages.h"
#include "rlc_ul_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#ifdef UT_TEST
#undef ext_assert
#define ext_assert(x)
#endif

/* The PDCP header is 1 byte see 36.323, however the ROHC compressor (UL) accesses memory using uint16_t and uint32_t
 * quantities, meaning that adding a single byte will cause HARD_FAULTS due to attempts to load or store to  unaligned
 * addresses. Hence the over allocation needs to be 4 bytes and the PDCP header is put in data[3] , leaving the
 * first 3 bytes 0..2 empty.
 */
#define PDCP_DRB_HEADER_LEN                         1
#define PDCP_DRB_UL_HEADER_POSITION_WORD_ALIGNED    3
#define PDCP_DRB_UL_DATA_START                      PDCP_DRB_HEADER_LEN /*!< data start relative to pdcp header start */

/* DL traffic does not have this restriction so RLC provides a pointer to the odd aligned PDCP header. */
#define PDCP_DRB_DL_HEADER_POSITION_BYTE_ALIGNED    0

#define PDCP_DRB_SR_FMS_LEN                         2
#define PDCP_DRB_SR_HIGH_BYTE                       0
#define PDCP_DRB_SR_LOW_BYTE                        1
#define PDCP_DRB_SR_HIGH_BYTE_MASK                  0x0F
#define PDCP_DRB_SR_HIGH_BYTE_SHIFT                 8
#define PDCP_DRB_SR_BITMAP_CNT                      8

#define PDCP_SRB1_HEADER_LEN                        1 /*!< 36.323 */
#define PDCP_SRB1_MACI_LEN                          4 /*!< 36.323 */

#define PDCP_SDU_MAX_SIZE                           1600 /*!< Max PDCP SDU size - see 36.323 s4.3.1 */

void pdcp_message_wrapper_handle(void* context, void* wrapper);
void pdcp_handle_queue_receive(const stack_message_header_t *msg);
void pdcp_init(void);
uint32_t pdcp_get_buffer_pdu_count(void);
uint32_t pdcp_get_buffer_pdu_byte(void);
void send_pdcp_release_ind(void);
void pdcp_send_data_backup_ntf(l2_rb_identity rb_id, l3pdu_queue *l3pdu_que);

#ifdef USE_DIAG
soc_errno diag_report_pdcp_stat(osal_u16 cmd_id, osal_pvoid in_param, osal_u16 in_param_size,
    osal_pvoid *out_param, osal_u16 *out_param_size);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
