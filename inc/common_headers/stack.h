/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: This file is for declarations needed across multiple layers in the protocol stack
 */
#ifndef SRC_APP_STACK_PUBLIC_STACK_H
#define SRC_APP_STACK_PUBLIC_STACK_H

#if defined(UE_TYPE_NB_IOT)
#define SRB_NUM    2    /* NBIoT: SRB1bis and SRB1, excluding SRB0 */
#define MAX_DRB    2    /* NBIoT: Max 2 DRB */
#else
#define SRB_NUM    2    /* LTE Cat1: SRB1 and SRB2, excluding SRB0 */
#define MAX_DRB    8    /* LTE Cat1: Max 8 DRB */
#endif
/*
 * Defines to limit amount of UL data passed to AS for transmission
 *
 * MAX_NUM_CP_PDU_TO_TRANSMIT
 * - number of UL ESM Data Transport messages sent waiting ack
 * - must be less than 128 to stop proc_id wrapping in EMM. Need small overhead for EMM messages.
 * In user plane, proc_id checked in PDH to stop wrap
 */
#define MAX_NUM_CP_PDU_TO_TRANSMIT        110

/*
 * MAX_SIZE_[C/P]U_DATA_TO_TRANSMIT
 * - max number of bytes of user data passed to lower layers for transmission
 * This does not include extra UL packet overhead bytes
 *
 */
#if defined (ROBOT_TEST)
    #define MAX_SIZE_CP_DATA_TO_TRANSMIT      400          /* limits to UL 11 messages */
    #define MAX_SIZE_UP_DATA_TO_TRANSMIT      400          /* limits to UL 11 messages */
#else
    /* For the throughput test */
    #define MAX_SIZE_CP_DATA_TO_TRANSMIT      (24 * 1024)
    #define MAX_SIZE_UP_DATA_TO_TRANSMIT      (24 * 1024)
#endif

/*
 * Defines to limit number of times an UL PDU is tried to be sent
 */
#if defined (ROBOT_TEST)
/* number of times UL PDU will be tried to be sent on control plane, 2->30 for data success average */
#define CP_DATA_NUM_TX_ATTEMPTS  2
/* number of times UL PDU will be tried to be sent on user plane, 2->30 for data success average */
#define UP_DATA_NUM_TX_ATTEMPTS  2
#else
/* number of times UL PDU will be tried to be sent on control plane, 2->30 for data success average */
#define CP_DATA_NUM_TX_ATTEMPTS  30
/* number of times UL PDU will be tried to be sent on user plane, 2->30 for data success average */
#define UP_DATA_NUM_TX_ATTEMPTS  30
#endif

/* Macro to detect unexpected conditions during testing without adding overhead in production code.
 * Name t_assert is short for TEST ASSERT - i.e. an assert() that is only checked during testing.
 * If argument to t_assert is false, then log a message containing the string representation of the expression,
 * and the file and line number of the call to t_assert that failed.  Note that strings not handled well in UEMonitor,
 * but selecting the top level Transport field will display the strings which are otherwise shown as arrays of ASCII.
 * The lint suppression for 506 and 774 allows t_assert(false)
 * to be used without complaining about constant booleans. */
#if defined(ROBOT_TEST) || defined(CXXTEST)
#define t_assert(exp) if (!(exp))do {tassert(#exp, __FILE__, __LINE__);}while (0)

void tassert(const char *exp, const char *file, uint16_t line);

#else
#define t_assert(exp)
#endif

#endif
