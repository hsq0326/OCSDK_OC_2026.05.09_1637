/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Header file declaring messages giving high level view of protocol stack operation
 */
#ifndef PROTO_MESSAGES_H
#define PROTO_MESSAGES_H

#include "stack_types.h"
#include "stack_message.h"

/** Enum defining visualisation messages for protocol stack */
typedef enum {
    PROTO_RRC_STATE_IND = msg_base(PROTO) | msg_verbosity(NORMAL) | MSG_LOG, /*!< Cell info (EARFCN, PCI) and
                                                                                  connection state (searching, idle,
                                                                                  connected, etc) */
    PROTO_UE_STATS_MDL_TPUT_BLER_REPORT = msg_base(PROTO) | msg_verbosity(ERROR) | MSG_LOG,
    PROTO_UE_STATS_MUL_TPUT_BLER_REPORT,
    PROTO_UE_STATS_RDL_TPUT_BLER_REPORT,
    PROTO_UE_STATS_RUL_TPUT_BLER_REPORT,
} proto_state_id_t;

/** Structure to encapsulate the PROTO_RRC_STATE_IND primitive. */
typedef enum {
    PROTO_RRC_DEACT,
    PROTO_RRC_NULL,
    PROTO_RRC_PLMN_SEARCH,
    PROTO_RRC_CELL_SELECTION,
    PROTO_RRC_CELL_RESELECTION,
    PROTO_RRC_IDLE,
    PROTO_RRC_PSM,
    PROTO_RRC_CONNECTING,
    PROTO_RRC_CONNECTED,
    PROTO_RRC_RELEASING,
    PROTO_RRC_REESTABLISHING,
    PROTO_RRC_HANDOVER
} proto_rrc_state_t;

typedef struct {
    stack_message_header_t  header;  /*!< Default message header */

    proto_rrc_state_t state;         /*!< overall RRC state */
    eutra_arfcn       earfcn;        /*!< EARFCN */
    uint16_t          pci;           /*!< physical cell ID */
    bool              anycell;       /*!< Camped normally/ on any cell */
} proto_rrc_state_ind_t;

typedef struct {
    stack_message_header_t header;
    uint64_t rate;
    uint32_t bler;
    uint32_t nack_pdu;
    uint32_t total_pdu;
    uint64_t newtx_data_len;
    uint64_t retx_data_len;
} proto_ue_stats_mdl_tput_bler_report_t;

typedef proto_ue_stats_mdl_tput_bler_report_t proto_ue_stats_mul_tput_bler_report_t;
typedef proto_ue_stats_mdl_tput_bler_report_t proto_ue_stats_rdl_tput_bler_report_t;
typedef proto_ue_stats_mdl_tput_bler_report_t proto_ue_stats_rul_tput_bler_report_t;

#endif /* PROTO_MESSAGES_H */
