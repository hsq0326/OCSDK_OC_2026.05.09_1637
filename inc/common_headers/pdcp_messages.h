/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: L2 PDCP MESSAGES Header
 */
#ifndef INCLUDE_PDCP_MESSAGES_H
#define INCLUDE_PDCP_MESSAGES_H

#include "soc_types.h"
#include "stack_message.h"
#include "stack.h"
#include "l2_common.h"
#if (defined UE_TYPE_LTE)
#include "soc_ue_etypes.h"
#include "lte_timer.h"
#include "soc_security.h"
#elif (defined UE_TYPE_NB_IOT)
#include "nb_iot_security.h"
#include "nb_iot_time.h"
#endif
#include "soc_radio_types.h"

#define PDCP_KEY_SIZE   16  /*!< 128 bit key size */
#define MAX_STATUS_DATA_LEN     10 /*!< 10 bit status data size */
#define PDCP_DISCARD_WINDOW     0x80000000 /* pdcp discard window length */

/* When ROHC compressing is used, the original IP header is logged.  We support IPv4, IPv6, and UDP/IP header
 * compression. Log up to 56 bytes which is enough for 40 byte IPv6 header + 8 byte UDP header + first 8 bytes of
 * payload. Use same size for logging compressed headers.  If we use profile 0 for CID=1 for IPv6/UDP we will get
 * 4 bytes of ROHC header and 4 bytes of payload instead of 8 bytes of payload for uncompressed header logging.
 * For decompressing, Use same sizes for logging headers before and after decompression, as process is
 * reverse of compression.
 */
#define MAX_IP_HDR_BYTES_TO_LOG  56

/** Enum defining all INTER-THREAD (signalling) primitives exported by the PDCP interface. */
typedef enum {
    PDCP_CONFIG_REQ = msg_base(PDCP) | msg_verbosity(NORMAL),
    PDCP_CONFIG_CNF,                /*!< PDCP -> RRC */
    PDCP_RELEASE_REQ,               /*!< RRC -> PDCP */
    PDCP_RELEASE_CNF,               /*!< PDCP -> RRC */
    PDCP_DEACTIVATE_REQ,            /*!< RRC -> PDCP Deactivate REQ */
    PDCP_DEACTIVATE_CNF,            /*!< PDCP -> RRC Deactivate CNF */
    PDCP_REESTABLISH_REQ,           /*!< RRC -> PDCP */
    PDCP_REESTABLISH_CNF,           /*!< PDCP -> RRC */
    PDCP_SECURITY_CONFIG_REQ,       /*!< RRC -> PDCP Cipher and integrity algorithms and keys */
    PDCP_SECURITY_CONFIG_CNF,       /*!< PDCP -> RRC */
    PDCP_ENABLE_CIPHERING_REQ,      /*!< RRC -> PDCP */
    PDCP_ENABLE_CIPHERING_CNF,      /*!< PDCP -> RRC */
    PDCP_ENABLE_INTEGRITY_REQ,      /*!< RRC -> PDCP */
    PDCP_ENABLE_INTEGRITY_CNF,      /*!< PDCP -> RRC */
    PDCP_SUSPEND_REQ,               /*!< RRC -> PDCP */
    PDCP_SUSPEND_CNF,               /*!< PDCP -> RRC */
    PDCP_RESUME_REQ,                /*!< RRC -> PDCP */
    PDCP_RESUME_CNF,                /*!< PDCP -> RRC */
    PDCP_DATA_REQ,                  /*!< RRC/NAS -> PDCP UL data request */
    PDCP_DATA_CNF,                  /*!< PDCP -> RRC/NAS UL data confirmation */
    PDCP_DATA_IND,                  /*!< PDCP -> RRC/NAS DL data indication */
    PDCP_DRB_COUNT_REQ,             /*!< RRC -> PDCP */
    PDCP_DRB_COUNT_CNF,             /*!< PDCP -> RRC */
    PDCP_INTEGRITY_CHECK_REQ,       /*!< RRC -> PDCP request to post-verify SMC */
    PDCP_INTEGRITY_CHECK_CNF,       /*!< PDCP -> RRC Integrity check result */
    PDCP_RAI_REQ,                   /*!< RRC/PDH -> PDCP Release Assistance Indication (RAI) request */
    PDCP_STOP_DATA_IND,             /*!< PDCP->PDH suspend UL data transfer */
    PDCP_START_DATA_IND,            /*!< PDCP->PDH resume UL data transfer */
    PDCP_RELEASE_IND,               /*!< PDCP -> RRC */
#ifdef UE_TYPE_NB_IOT
    PDCP_DATA_HEAD_COMP_BACKUP_IND, /*!< PDCP -> TAF back up origin ip header */
#endif
    /* Timer Handling */
    PDCP_DISCARD_TIMER_DRB_EXPIRY, /*!< Timers -> PDCP Discard Timer expired. */
    PDCP_RB_FAIL_IND,                /*!< PDCP -> RRC Indicates RLC unrecoverable error (max retries) */
    PDCP_DL_STATUS_IND_INFO,        /*!< PDCP STATUS report */
    PDCP_DATA_BACKUP_NTF,           /*!< PDCP -> TAF back up data rollback taf */
} pdcp_message_id_t;

/* PDCP  Release Request message structure.
 * This message is triggered by RRC for releasing PDCP entities on specific or all RBs.
 */
typedef struct {
    stack_message_header_t header;
    uint32_t               bearers; /*!< Bit mask of bearers to release, uses the l2_rb_id
                                         as the offsets into the bit mask */
} pdcp_release_req_t;

typedef stack_empty_message_t pdcp_release_ind_t;

typedef stack_empty_message_t pdcp_release_cnf_t;

/* PDCP RAI Request, no CNF is provided */
typedef stack_empty_message_t pdcp_rai_req_t;

/* PDCP Deactivate signals */
typedef stack_empty_message_t pdcp_deactivate_req_t;
typedef stack_empty_message_t pdcp_deactivate_cnf_t;

typedef enum {
    PDCP_DATA_CNF_SUCCESS,               /*!< Successful completion of PDCP request */
    PDCP_DATA_CNF_MULTI_SUCCESS,         /*!< Successful completion of PDCP request util proc_id */
    PDCP_DATA_CNF_EDT_SUCCESS,           /*!< Successful completion of EDT PDCP request */
    PDCP_DATA_CNF_DISCARDED,             /*!< Packet discarded due to discard timeout */
    PDCP_DATA_CNF_EDT_FALLBACK_NON_EDT,  /*!< Fall back to legacy procedure without transmitting EDT PRACH preamble. */
    PDCP_DATA_CNF_EDT_FALLBACK_LEGACY_GRANT, /*!< eNodeB provided legacy grant in response to EDT access attempt */
    PDCP_DATA_CNF_MAX_RLC_RETRX_ERR,
    PDCP_DATA_CNF_INVALID_SDU,
    PDCP_DATA_CNF_TX_FAILURE,
    PDCP_DATA_CNF_CIPHERING_FAILURE,
    PDCP_DATA_CNF_DATA_REQ_NOT_EXPECTED_IN_THIS_STATE,
    PDCP_DATA_CNF_ILLEGAL_INTEGRITY_CHECK_REQ, /*!< PDCP has received a PDCP_INTEGRITY_CHECK_REQ in an illegal state */
    PDCP_DATA_CNF_MEM_LIMIT_DISCARD,
} pdcp_data_cnf_status_t;

/* PDCP Data Confirmation message structure. */
typedef struct {
    stack_message_header_t  header;
    pdcp_data_cnf_status_t  status;
    uint16_t                proc_id;
    l2_rb_identity          rb_id;
} pdcp_data_cnf_t, pdcp_data_cnf_log_t;

typedef struct {
    stack_message_header_t  header;
    uint32_t   pdu_count;
    uint32_t   pdu_byte;
    uint32_t   cnf_count;
    uint32_t   cnf_byte;
} pdcp_error_invalid_buffer_num_t;

/* PDCP Data Request message structure.
 * This message is triggered by RRC/NAS for transmitting data or signalling.
 */
typedef struct {
    data_node_t             data_node; /*!< Ptr to PDU buffer (owned by pdcp).
                                          SRB0 and SRB1bis: whole buffer is pdcp sdu except user data pre alloc space.
                                          SRB1: RRC over allocates 1 byte at start for pdcp header and
                                                4 bytes at end for MAC-I.
                                          DRB: whole buffer is pdcp sdu. prealloc space PDCP header and rohc protect */
    l2_rb_identity          rb_id;   /*!< Radio Bearer identifier */
    uint16_t                proc_id; /*!< Send back in DATA_CNF */
#ifdef UE_TYPE_NB_IOT
    ciph_int_common_params  emm_secu_params; /*!< security context for NAS data */
#endif
    bool                    zero_copy_data; /*!< data send by up layer containing user data is copied instead zero-copy,
                                                 This data need to be freed by RLC */
    uint8_t                 tx_count; /*!< data backup count */
} pdcp_ul_data_t;

/*
* PDCP Data Request message structure.
* This message is triggered by RRC/NAS for transmitting data or signalling.
*/
typedef struct {
    stack_message_header_t  header;
    uint8_t                 data1_num;  /* Number of data records contained in data1. */
    pdcp_ul_data_t          *data1;
#ifdef FEATURE_SUPPORT_EDT
    pdcp_ul_data_t          *data2;
#endif
    pdcp_ul_data_t          data1_info; /* This only exists for log debug and automative test */
} pdcp_data_req_t;

typedef struct {
    data_node_t             data_node;
    l2_rb_identity          rb_id;
} pdcp_dl_data_t;

/* PDCP DL Data Indication message structure.
 * This message is triggered by PDCP on reception of RLC_DL_DATA_IND.
 */
typedef struct {
    stack_message_header_t header;
    bool                   integrity_failure; /*!< Set if integrity failed on SRB packets */
    uint8_t                data_num;   /* Number of data records contained in data_list. */
    pdcp_dl_data_t         *data_list;
    pdcp_dl_data_t         data_info; /* This only exists for log debug and automative test */
} pdcp_data_ind_t;

/* PDCP RB Fail Indication message structure. */
typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
} pdcp_rb_fail_ind_t;

#ifdef UE_TYPE_NB_IOT
/* PDCP Data Confirmation message structure. */
typedef struct {
    stack_message_header_t  header;
    uint8_t                 *origin_header;     /*!< PDCP malloc origin ip header, used to recover origin ip header
                                           in zero copy */
    uint16_t                origin_header_len; /*!< PDCP malloc origin ip header length */
    l2_rb_identity          rb_id;             /*!< EPS rb_id */
    uint8_t                 proc_id;           /*!< Data proc id */
} pdcp_data_head_comp_backup_ind_t;
#endif

typedef enum {
    PDCP_DRB_SN_LEN_7_BIT  = 7,
    PDCP_DRB_SN_LEN_12_BIT = 12
} pdcp_drb_sn_len_t;

/* See 36.331v14.4.0 IE PDCP-Config-NB-r13 which defines subset of the profiles in 36.323v14.4.0 Table 5.5.1.1. */
#define PDCP_ROHC_PROFILE0X0001 0x01
#define PDCP_ROHC_PROFILE0X0002 0x02
#define PDCP_ROHC_PROFILE0X0003 0x04
#define PDCP_ROHC_PROFILE0X0004 0x08
#define PDCP_ROHC_PROFILE0X0006 0x10
#define PDCP_ROHC_PROFILE0X0101 0x20
#define PDCP_ROHC_PROFILE0X0102 0x40
#define PDCP_ROHC_PROFILE0X0103 0x80
#define PDCP_ROHC_PROFILE0X0104 0x100

#define PDCP_DISCARD_PERIOD_INFINITY    0xFFFFFFFF

typedef struct {
    ms                          discard_period; /*!< Discard time in ms, infinity=0xFFFFFFFF */
    uint16_t                    rohc_max_cid;
    uint8_t                     rohc_profiles;  /*!< Bitmask of allowed ROHC profiles */
    l2_rb_identity              drb_index;      /*!< Enumerated RB_ID mapped by RRC to this DRB */
    uint8_t                     drb_id;         /*!< DRB Identity 1..32 */
    bool                        rohc_present;   /*!< True if ROHC to be used for this bearer */
    rlc_mode                    mode;           /*!< RLC mode to which this drb is mapped. */
    pdcp_drb_sn_len_t           sn_bit_count;
    bool                        sr_required;
} drb_cfg_t;

/* PDCP Config Request message structure.
 * This message is triggered by RRC to (re)configure and activate PDCP sub-layer.
 * In CP solution there are no configurable parameters for PDCP.
 * In CP solution RRC will de-activate PDCP through L2_UL_RELEASE_REQ(pdcp_rel=true).
 * PDCP re-configuration i.e. modify action for SRB1 is not applicable in CP solution.
 */
typedef struct {
    stack_message_header_t  header;
#ifdef UE_TYPE_LTE
    bool                    srb1;
    bool                    srb2;
#endif
    /*! False => ROHC contexts are reset; true => continue using saved ROHC contexts. */
    bool                    continue_rohc;
    uint8_t                 num_drbs;       /*!< Indicates number of valid entries in drb[] */
    drb_cfg_t               drb[MAX_NUM_LOGICAL_DRB_CHANNELS];   /*!< Configuration for DRBs */
} pdcp_config_req_t;
typedef stack_empty_message_t pdcp_config_cnf_t;

/* PDCP Reestablish Request/Confirm */
typedef struct {
    stack_message_header_t  header;
#ifdef UE_TYPE_NB_IOT
    bool                    srb1_bis;               /*!< False, ignored. True if resume needed */
#endif
    bool                    srb1;                   /*!< False, ignored. True if resume needed */
#ifdef UE_TYPE_LTE
    bool                    srb2;                   /*!< False, ignored. True if resume needed */
#endif
    bool                    drbs;                   /*!< False, ignored. True if reestablish needed */
    bool                    stored_ue_as_context;   /*!< True, after RRCConnectionRelease(rrc_suspend) */
} pdcp_reestablish_req_t;

typedef stack_empty_message_t pdcp_reestablish_cnf_t;

/* PDCP Suspend and Resume Request and Confirm. */
typedef struct {
    stack_message_header_t  header;
    bool                    stored_ue_as_context;   /*!< True, after RRCConnectionRelease(rrc_suspend) */
} pdcp_suspend_req_t;

typedef stack_empty_message_t pdcp_suspend_cnf_t;

typedef struct {
    stack_message_header_t  header;
#ifdef UE_TYPE_NB_IOT
    bool                    srb1_bis;               /*!< False, ignored. True if resume needed */
#endif
    bool                    srb1;                   /*!< False, ignored. True if resume needed */
#ifdef UE_TYPE_LTE
    bool                    srb2;                   /*!< False, ignored. True if resume needed */
#endif
    bool                    drbs;                   /*!< False, ignored. True if resume needed */
    bool                    stored_ue_as_context;   /*!< True, after RRCConnectionRelease(rrc_suspend) */
    /*! False => ROHC contexts are reset; true => continue using saved ROHC contexts. */
    bool                    continue_rohc;
} pdcp_resume_req_t;

typedef struct {
    l2_rb_identity  rb_id;                /*!< Which bearers */
    bool            stored_ue_as_context; /*!< True, resume after RRCConnectionRelease(rrc_suspend) */
    bool            drb_continue_rohc;    /*!< True, do NOT reset the header compression,
                                          only applicable if stored_ue_as_context=EXT_TRUE */
} pdcp_fsm_resume_t;

typedef stack_empty_message_t pdcp_resume_cnf_t;

/* Configuration for Integrity and Ciphering */
typedef struct {
    stack_message_header_t      header;
    secu_int_alg_t              integrity_prot_algorithm;   /*!< PDCP Integrity algorithm to use */
    uint8_t                     krrcint[PDCP_KEY_SIZE];     /*!< 128 bit Integrity Key */

    secu_ciph_alg_t             ciphering_algorithm;        /*!< PDCP Ciphering algorithm to use */
    uint8_t                     krrcenc[PDCP_KEY_SIZE];     /*!< 128 bit SRB Key */
    uint8_t                     kupenc[PDCP_KEY_SIZE];      /*!< 128 bit DRB Key */
} pdcp_security_config_req_t;

typedef stack_empty_message_t pdcp_security_config_cnf_t;

typedef struct {
    stack_message_header_t      header;
    uint8_t                     *data;    /*!< Pointer to data that needs integrity checking (PDCP owns passed data) */
    uint16_t                    length;   /*!< Length of data that needs integrity checking */
} pdcp_integrity_check_req_t;

typedef enum {
    PDCP_INTEGRITY_CHECK_SUCCESS,  /*!< Successful completion of PDCP request */
    PDCP_INTEGRITY_CHECK_FAIL,     /*!< PDCP Integrity check failure */
} pdcp_integrity_check_status_t;

typedef struct {
    stack_message_header_t        header;
    pdcp_integrity_check_status_t status;     /*!< Result of integrity check */
} pdcp_integrity_check_cnf_t;

typedef struct {
    stack_message_header_t        header;
    uint8_t                       num_drbs;
    l2_rb_identity                rb_id[MAX_DRB];
    uint8_t                       drb_id[MAX_DRB];
    uint32_t                      count_ul[MAX_DRB];
    uint32_t                      count_dl[MAX_DRB];
} pdcp_drb_count_cnf_t;

typedef stack_empty_message_t pdcp_enable_ciphering_req_t;
typedef stack_empty_message_t pdcp_enable_ciphering_cnf_t;
typedef stack_empty_message_t pdcp_enable_integrity_req_t;
typedef stack_empty_message_t pdcp_enable_integrity_cnf_t;

typedef stack_empty_message_t pdcp_stop_data_ind_t;
typedef stack_empty_message_t pdcp_start_data_ind_t;
typedef stack_empty_message_t pdcp_drb_count_req_t;


/** Enum defining all DEBUG primitives exported by the PDCP interface. */
typedef enum {
    PDCP_DEBUG = msg_base(PDCP) | MSG_LOG | msg_verbosity(VERBOSE),
    PDCP_SRB_FSM_EVENT_LOG,
    PDCP_DRB_FSM_EVENT_LOG,

    /* NORMAL */
    PDCP_SRB_FSM_STATE_TRANS = msg_base(PDCP) | MSG_LOG | msg_verbosity(NORMAL),
    PDCP_DRB_FSM_STATE_TRANS,
    PDCP_DATA_CNF_LOG,

    /* WARNING */
    PDCP_SRB_FSM_UNHANDLED_EVENT_LOG = msg_base(PDCP) | MSG_LOG | msg_verbosity(WARNING),
    PDCP_DRB_FSM_UNHANDLED_EVENT_LOG,
    PDCP_UNHANDLED_MESSAGE,
    PDCP_SRB1BIS_DATA_DISCARDED_AFTER_SA, /*!< Discard data on SRB1 BIS after activation of security. */

    /* ERROR */
    PDCP_ALLOC_FAIL = msg_base(PDCP) | MSG_LOG | msg_verbosity(ERROR),
    PDCP_INVALID_RLC_UL_DATA_CNF_STATUS,
    PDCP_ERROR_FSM_RE_ENTERED,
    PDCP_ERROR_SN_SIZE_CONFIG,
    PDCP_INVALID_L2_RB_ID,
    PDCP_ILLEGAL_DATA_REQ,
    PDCP_ILLEGAL_DATA_IND,
    PDCP_ILLEGAL_STATE_DISCARD_DATA,
    PDCP_ERROR_DL_DATA_SN_WINDOW,
    PDCP_ERROR_SECURITY_FAILURE,
    PDCP_ERROR_PDU_SIZE_INVALID,
    PDCP_ERROR_NULL_DATA_IND,
    PDCP_ERROR_DISCARD_TIMER_FAILED_TO_START,
    PDCP_ERROR_INVALID_BUFFER_NUM,
} pdcp_log_id_t;

/* Debug structures */
typedef stack_empty_message_t pdcp_alloc_fail_t;
typedef stack_empty_message_t pdcp_srb1bis_data_discarded_after_sa_t;

typedef struct {
    stack_message_header_t  header;
    stack_msg_id            unhandled_message_id;
} pdcp_unhandled_message_t;

typedef stack_empty_message_t pdcp_error_fsm_re_entered_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
    uint16_t                proc_id;
} pdcp_error_discard_timer_failed_to_start_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
} pdcp_invalid_l2_rb_id_t;

/* Error messages with RB id */
typedef pdcp_invalid_l2_rb_id_t pdcp_illegal_data_ind_t;
typedef pdcp_invalid_l2_rb_id_t pdcp_illegal_data_req_t;
typedef pdcp_invalid_l2_rb_id_t pdcp_error_pdu_size_invalid_t;
typedef pdcp_invalid_l2_rb_id_t pdcp_error_security_failure_t;
typedef pdcp_invalid_l2_rb_id_t pdcp_error_null_data_ind_t;

typedef enum {
    PDCP_STATUS_REPORT       = 0,
    PDCP_ROHC_FEEDBACK       = 1,
    PDCP_LWA_STATUS_REPORT   = 2,
    PDCP_LWA_END_MARKER      = 3,
    PDCP_PDU_TYPE_RESERVED_4 = 4,
    PDCP_PDU_TYPE_RESERVED_5 = 5,
    PDCP_PDU_TYPE_RESERVED_6 = 6,
    PDCP_PDU_TYPE_RESERVED_7 = 7,
} pdcp_pdu_type_t; /* 36.321v14.5.0, 6.3.8 */

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
    uint8_t                 fms;
    uint8_t                 data[MAX_STATUS_DATA_LEN];
    uint8_t                 data_len;
} pdcp_dl_status_ind_info_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
    uint8_t                 data_num;
    data_node_t             *data_list;
} pdcp_data_backup_ntf_t;
#endif
