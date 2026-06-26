/*
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * File name     :  ipc_c_union_define.h
 * Author        :  IPC
 * Version       :  95NL
 * Description   :  项目描述信息
 * Others        :  Generated automatically by nManager V5.1
 * Create        :  IPC 2023-06-119
 */

#ifndef __IPC_C_UNION_DEFINE_H__
#define __IPC_C_UNION_DEFINE_H__

#include <stdint.h>

#define MAX_DATABUF_NUM                   8
/*
 * DEFINE REGISTER UNION
 */
/* Define the union mbx_source_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道占用源处理器配置，可配置多个处理器共同占用此邮箱通道，每一bit对应一个占用通道的处理器；
         * 配置后写相同值释放该通道邮箱，该邮箱除数据寄存器、模式寄存器之外的寄存器均清0，配置后写其他值无意义。
         * 位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t source                  : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_source_t;
/* Define the union mbx_dset_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道目的处理器配置寄存器，即通信中断的接收处理器设置，可配置多个处理器同时接收中断，每一bit对应一个处理器。
         * 0：无影响；
         * 1：设置为目的处理器。
         * 位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t dset                    : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_dset_t;
/* Define the union mbx_dclear_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道目的处理器清除寄存器，每一bit对应一个处理器。
         * 0：无影响；
         * 1：清除。
         * 位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t dclear                  : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_dclear_t;
/* Define the union mbx_dstatus_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 邮箱通道目的处理器状态寄存器，每一bit对应一个处理器。      位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3) */
        uint32_t dstatus                 : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_dstatus_t;
/* Define the union mbx_mode_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * Mailbox自动应答使能。
         * 自动应答，即当目的处理器中断被清除0后，mailbox自动发出一个回复中断给源处理器。
         * 0：禁止；
         * 1：使能。
         */
        uint32_t auto_answer             : 1;       /* [0] */
        /*
         * Mailbox自动链接使能。
         * 自动链接，将几个临近的Mailboxes链接在一起，从而可以将多个消息连续的发送出去，而不需要在消息与消息
           之间发送中断给源处理器。当所有信息都已经传递完毕，应答中断可以由一个目的处理器配置产生，也可以通过自动
            应答模式来产生。链的顺序是固定的，Mailbox 0 链接到 Mailbox 1 ，依次最高到最后一个邮箱，最后一个邮箱的
            自动链接功能配置无效。
         * 0：禁止；
         * 1：使能。
         */
        uint32_t auto_link               : 1;       /* [1] */
        uint32_t reserved0               : 2;       /* [3:2] */
        /*
         * 状态机状态；
         * 4'b0001 空闲状态，邮箱空闲；
         * 4'b0010 源状态，此状态下，邮箱通道已占用，还未发中断给目的处理器；
         * 4'b0100 目的状态，此状态下，目的处理器收到源发中断，未全部清除或返回应答中断。
         * 4'b1000 应答状态，此状态下，源收到应答中断未清除完毕。
         * 其他：异常值
         */
        uint32_t state_status            : 4;       /* [7:4] */
        uint32_t reserved1               : 24;      /* [31:8] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_mode_t;
/* Define the union mbx_imask_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道到处理器的中断屏蔽设置，每一bit对应一个处理器。
         * 0：不屏蔽；
         * 1：屏蔽。
         * 位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t int_mask                : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_imask_t;
/* Define the union mbx_iclr_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道到处理器屏蔽后中断状态，每一bit对应一个处理器，写1清除。
         * 0：无中断；
         * 1：有中断。
         * 位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t int_clear               : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_iclr_t;
/* Define the union mbx_send_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 中断发送寄存器，每一bit对应一个处理器。通信过程中，配置此寄存器，只置位bit有效。
         * 当源发中断给目的时，send寄存器配置值与源寄存器值相等时发中断给目的处理器；当目的发应答中断给源时
           send寄存器配置值与目的相等时发应答中断给源。自动链接时，被链接邮箱此寄存器不须配置；自动应答时，目
           的清除中断后，此寄存器自动置位，不须配置。位宽与宏定义IPC_CPU_NUM一致。(SDRV200为3)
         */
        uint32_t send                    : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_send_t;
/* Define the union mbx_data0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 邮箱通道数据寄存器0 */
        uint32_t data0                   : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_data0_t;
/* Define the union mbx_data1_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 邮箱通道数据寄存器1 */
        uint32_t data1                   : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_data1_t;
/* Define the union mbx_data2_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 邮箱通道数据寄存器2 */
        uint32_t data2                   : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_data2_t;
/* Define the union mbx_data3_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 邮箱通道数据寄存器3 */
        uint32_t data3                   : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} mbx_data3_t;
/* Define the union cpu_imst_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 处理器j屏蔽后的中断状态寄存器，每个bit对应一个邮箱通道。
         * 0：无中断；
         * 1：有中断。
         * 位宽与宏定义IPC_MBX_NUM一致(SDRV200为16)
         */
        uint32_t int_mask_status         : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} cpu_imst_t;
/* Define the union cpu_irst_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 处理器j原始中断状态寄存器，每个bit对应一个邮箱通道。
         * 0：无中断；
         * 1：有中断。
         * 位宽与宏定义IPC_MBX_NUM一致(SDRV200为16)
         */
        uint32_t int_raw_status          : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} cpu_irst_t;
/* Define the union ipc_mbx_active_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 邮箱通道有效状态，每个bit对应一个邮箱通道。
         * 0：空闲；
         * 1：有效。
         * 位宽与宏定义IPC_MBX_NUM一致(SDRV200为16)
         */
        uint32_t mbx_active_status       : 2;       /* [1:0] */
        uint32_t reserved                : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} ipc_mbx_active_t;
/* Define the union ipc_lp_state_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 低功耗状态机状态；
         * 000：空闲状态，模块复位状态；
         * 001：工作状态，此状态表明功能模块处于工作状态；
         * 010：低功耗请求状态，此状态表明外部有低功耗请求，模块需要做进入低功耗前的准备工作；
         * 011：低功耗确认状态，此状态表明功能模块处于空闲，可以进入低功耗；
         * 100：低功耗拒绝状态，此状态表明功能模块正忙无法进入低功耗；
         * 101：等待退出低功耗状态，此状态等待外部送入低功耗退出请求（csysreq_sync为高）；
         * 110：等待确认退出低功耗状态，此状态等待功能模块给出退出低功耗响应（exit_ack）信号。
         */
        uint32_t lp_state                : 3;       /* [2:0] */
        uint32_t reserved                : 29;      /* [31:3] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} ipc_lp_state_t;
/* Define the union ipc_lock_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * IPC寄存器锁定寄存器，复位值为0，向此寄存器写入32'h5A5A5A5A，可解锁，写入其他值则锁定；
         * 0：未锁定；
         * 1：锁定。
         */
        uint32_t ipc_lock                : 1;       /* [0] */
        uint32_t reserved                : 31;      /* [31:1] */
    } bits;

    /* Define an unsigned member */
    uint32_t u32;
} ipc_lock_t;

typedef struct {
    mbx_source_t                         mbx_source;
    mbx_dset_t                           mbx_dset;
    mbx_dclear_t                         mbx_dclear;
    mbx_dstatus_t                        mbx_dstatus;
    mbx_mode_t                           mbx_mode;
    mbx_imask_t                          mbx_imask;
    mbx_iclr_t                           mbx_iclr;
    mbx_send_t                           mbx_send;
    uint32_t                             mbx_data[MAX_DATABUF_NUM];
} regs_mbx_source_to_mbx_data_t;

typedef struct {
    cpu_imst_t                           cpu_imst;
    cpu_irst_t                           cpu_irst;
} regs_cpu_imst_to_cpu_irst_t;

/*
 * DEFINE GLOBAL STRUCT
 */
typedef struct {
    volatile regs_mbx_source_to_mbx_data_t    mbx_source[2];                       /* 0 ~ 7c */
    volatile uint32_t                         reserved0[480];                      /* 80 ~ 7fc */
    volatile regs_cpu_imst_to_cpu_irst_t      cpu_imst[2];                         /* 800 ~ 80c */
    volatile uint32_t                         reserved1[60];                       /* 810 ~ 8fc */
    volatile ipc_mbx_active_t                 ipc_mbx_active;                      /* 900 */
    volatile ipc_lp_state_t                   ipc_lp_state;                        /* 904 */
    volatile uint32_t                         reserved2[62];                       /* 908 ~ 9fc */
    volatile ipc_lock_t                       ipc_lock;                            /* a00 */
} ipc_all_reg_t;

#endif /* __IPC_C_UNION_DEFINE_H__ */
