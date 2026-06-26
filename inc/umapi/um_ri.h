#ifndef __UM_RI_H__
#define __UM_RI_H__

#include "nv_common.h"
#include "los_typedef.h"

#define RI_GPIO_NUM 15

typedef enum{
    RISIGNALTYPE = 0,
    RI_DELAY_TIME,
    RI_OTHER_TYPERI,
    RI_OTHER_PULSE_DURATION,
    RI_OTHER_PULSE_COUNT,
    RI_RING_TYPE,
    RI_RING_PULSE_DURATION,
    RI_RING_PULSE_COUNT,
}RI_PARAM_E;


typedef enum
{
    UMRITYPE_URC_RI_OTHER = 0,
    UMRITYPE_URC_RI_RING,
}UM_RI_TYPE_E;

typedef enum
{
    QCFG_RESPECTIVE = 0,
    QCFG_PHYSICAL
}QCFG_RI_SIGNAL_TYPE;

typedef struct
{
    UINT8 type_ri;          // 0: "off" 1: "pulse"
    UINT8 pulsecount;      //The count of pulse. This parameter is only meaningful when <typeri> is "pulse".The value ranges from 1 to 5 and the default is 1
    UINT16 reserved;
    UINT32 pulseduration;   // Set the width of pulse. Value ranges from 1 to 2000ms and the default is 120ms
}QCFG_URC_RI_OTHER_S;

typedef struct
{
    UINT8 type_ri;      // 0:"off" 1:"pulse"
    UINT8 pulsecount;      //The count of pulse. This parameter is only meaningful when <typeri> is "pulse".The value ranges from 1 to 5 and the default is 1
    UINT16 reserved;
    UINT32 pulseduration;
}QCFG_URC_RI_RING_S;


void set_ri_param(RI_PARAM_E type, uint16_t value);
uint16_t get_ri_param(RI_PARAM_E type);
void init_ri_func(void);
int get_ri_cfg_from_nv(void);
void um_get_RI_other(uint16_t* other_typeri, uint16_t* other_pulse_duration, uint16_t* other_pulse_count);
void um_get_RI_ring(uint16_t* ring_typeri, uint16_t* ring_pulse_duration, uint16_t* ring_pulse_count);
void urc_send_message_to_ri(void);
void ring_urc_send_message_to_ri(void);
RI_CFG_S* get_ri_cfg_all_param(void);
uint8_t um_get_RI_signal_type(void);
uint8_t um_get_RI_delay_time(void);


#endif
