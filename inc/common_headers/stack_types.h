/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: LTE stack common types
 */
#ifndef STACK_TYPES_H
#define STACK_TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include "stack.h"
#include "stack_message.h"

/* does not exist in spec, Use to mark the data of loopback mode G. Note that the MSB can not be zero. */
#define LOOPBACK_MODE_G_PROC_ID 0xfb
/* does not exist in spec, Use to mark the data of loopback mode H. Note that the MSB can not be zero. */
#define LOOPBACK_MODE_H_PROC_ID 0xfc

/** Generic abstraction for the EARFCN. Uses 32 bits to handle 'extended' frequencies. */
typedef uint32_t eutra_arfcn;

/** Duplex mode for all stack layers (LL1/MAC/RRC most likely). */
typedef enum {
    PHY_MODE_FDD = 0,
    PHY_MODE_TDD = 1,
    PHY_MODE_UNKNOWN
} phy_tdd_fdd_sel_enum;

/** Generic containers for all state machine id's */
typedef stack_msg_id fsm_event;
typedef stack_msg_id fsm_state;
typedef stack_msg_id fsm_id;

/** RACH EDT data transfer types for all stack layers. */
typedef enum {
    NO_EDT,
#ifdef FEATURE_SUPPORT_EDT
    CP_EDT,
    UP_EDT,
    NO_EDT_FALLBACK_LEGACY_GRANT,
    NO_EDT_FALLBACK_TBS_NOT_ALLOWED,
#endif
} data_transfer_type;


#endif /* STACK_TYPES_H */
