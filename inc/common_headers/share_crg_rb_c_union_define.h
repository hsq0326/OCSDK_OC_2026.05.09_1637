/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * File name     :  share_crg_rb_c_union_define.h
 * Project line  :
 * Department    :
 * Author        :  Hi2131 SoC
 * Version       :  1.0
 * Date          :
 * Description   :  The description of xxx project
 * Others        :  Generated automatically by nManager V5.1
 * History       :  Hi2131 SoC 2024/03/30 11:39:53 Create file
 */

#ifndef __SHARE_CRG_RB_C_UNION_DEFINE_H__
#define __SHARE_CRG_RB_C_UNION_DEFINE_H__

/*
 * DEFINE REGISTER UNION
 */
/* Define the union share_ctl_id_t */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int share_ctl_id            : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} share_ctl_id_t;
/* Define the union crg_share_clken_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * CRYPTO时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_cipher_clken  : 1;       /* [0] */
        /*
         * DMA时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_dma_clken     : 1;       /* [1] */
        /*
         * LSADC时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_lsadc_clken   : 1;       /* [2] */
        /*
         * PKE时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         * <注意：PKE模块开钟解复位后，需等待100~200个XO时钟供模块自加载，之后再进行初始化配置。>
         */
        unsigned int cfg_share_pke_clken     : 1;       /* [3] */
        /*
         * KM/HASH时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         * <注意：KM/HASH模块开钟解复位后，需等待100~200个XO时钟供模块自加载，之后再进行初始化配置。>
         */
        unsigned int cfg_share_km_hash_clken : 1;       /* [4] */
        /*
         * EFUSE_CTL时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_efuse_clken   : 1;       /* [5] */
        /*
         * TSENSOR时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_tsensor_clken : 1;       /* [6] */
        /*
         * LSADC_APB时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_lsadc_apb_clken : 1;       /* [7] */
        /*
         * IPC时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_ipc_clken     : 1;       /* [8] */
        /*
         * SHARE_CTL时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_ctl_clken     : 1;       /* [9] */
        /*
         * SFC X1时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_sfcx1_clken   : 1;       /* [10] */
        /*
         * SFC X2时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_sfcx2_clken   : 1;       /* [11] */
        /*
         * SFC总线时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_sfc_bus_clken : 1;       /* [12] */
        /*
         * SHARE_RAM时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_sram_clken    : 1;       /* [13] */
        /*
         * CORESIGHT时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_cs_clken      : 1;       /* [14] */
        /*
         * clk_pll_198m时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_foutvco_div4_clken : 1;       /* [15] */
        /*
         * AUDIO_PWM时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_audio_pwm_clken : 1;       /* [16] */
        /*
         * CALI时钟开关使能信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int cfg_share_cali_clken    : 1;       /* [17] */
        /* 保留。 */
        unsigned int reserved_0              : 14;      /* [31:18] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_clken_rb_0_t;
/* Define the union crg_share_div_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 保留。 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * clk_pll_198m时钟分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_foutvco_div4_load_div_en : 1;       /* [1] */
        /* clk_pll_198m时钟分频系数，默认2分频。 */
        unsigned int cfg_share_foutvco_div4_div_num : 3;       /* [4:2] */
        /*
         * TSENSOR 1M时钟分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_tsensor_1m_load_div_en : 1;       /* [5] */
        /* SFC工作时钟分频系数，默认1分频。 */
        unsigned int cfg_share_sfcx_div_num  : 4;       /* [9:6] */
        /*
         * SFC工作时钟分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_sfcx_load_div_en : 1;       /* [10] */
        /* clk_share_apb分频系数，默认2分频。 */
        unsigned int cfg_share_apb_div_num   : 3;       /* [13:11] */
        /*
         * clk_share_apb分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_apb_load_div_en : 1;       /* [14] */
        /*
         * clk_share_bus分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_bus_load_div_en : 1;       /* [15] */
        /* clk_share_bus分频系数，默认1分频。 */
        unsigned int cfg_share_bus_div_num   : 3;       /* [18:16] */
        /* TSENSOR 1M时钟分频系数，默认26分频。 */
        unsigned int cfg_share_tsensor_1m_div_num : 6;       /* [24:19] */
        /*
         * LSADC工作时钟分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_lsadc_load_div_en : 1;       /* [25] */
        /* LSADC工作时钟分频系数，默认3分频。 */
        unsigned int cfg_share_lsadc_div_num : 5;       /* [30:26] */
        /* 保留。 */
        unsigned int reserved_1              : 1;       /* [31] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_div_rb_0_t;
/* Define the union crg_share_sts_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * SFC X2时钟动态切换观测状态信息。
         * 0：MUX未切至clkb；
         * 1：MUX切至clkb。
         */
        unsigned int cfg_share_sfcx_clk2mux_clkb_sts : 1;       /* [0] */
        /*
         * SFC X2时钟动态切换观测状态信息。
         * 0：MUX未切至clka；
         * 1：MUX切至clka。
         */
        unsigned int cfg_share_sfcx_clk2mux_clka_sts : 1;       /* [1] */
        /* 保留。 */
        unsigned int reserved_0              : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_sts_rb_0_t;
/* Define the union crg_share_soft_rst_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * CRYPTO软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_cipher_n : 1;       /* [0] */
        /*
         * DMA软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_dma_n : 1;       /* [1] */
        /*
         * PKE软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_pke_n : 1;       /* [2] */
        /*
         * EFUSE_CTL软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_efuse_n : 1;       /* [3] */
        /*
         * TSENSOR_CTL软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_tsensor_n : 1;       /* [4] */
        /*
         * IPC软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_ipc_n : 1;       /* [5] */
        /*
         * SFC软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_sfc_n : 1;       /* [6] */
        /*
         * CALI软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_cali_n : 1;       /* [7] */
        /*
         * LSADC软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_lsadc_n : 1;       /* [8] */
        /*
         * AUDIO_PWM软复位配置。
         * 0：软复位生效；
         * 1：软复位无效。
         */
        unsigned int cfg_share_soft_rst_audio_pwm_n : 1;       /* [9] */
        /* 保留。 */
        unsigned int reserved_0              : 22;      /* [31:10] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_soft_rst_rb_0_t;
/* Define the union crg_share_sel_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * SFC X2工作时钟动态MUX选择配置。
         * 1：CMU_CLK_FOUTVCO时钟四分频（198M）；
         * 0：DCXO时钟。
         */
        unsigned int cfg_share_sfcx_mux_sel  : 1;       /* [0] */
        /* 保留。 */
        unsigned int reserved_0              : 2;       /* [2:1] */
        /*
         * EFUSE工作时钟静态MUX选择配置。
         * 1：SSI时钟；
         * 0：DCXO时钟。
         */
        unsigned int cfg_share_efuse_mux_sel : 1;       /* [3] */
        /* 保留。 */
        unsigned int reserved_1              : 28;      /* [31:4] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_sel_rb_0_t;
/* Define the union crg_share_div_rb_1_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * AUDIO_PWM工作时钟分频器系数重装填使能，用于分频器分频系数无毛刺切换。
         * 0：重新配置分频系数；
         * 1：使重装填分频系数使能。
         */
        unsigned int cfg_share_audio_pwm_load_div_en : 1;       /* [0] */
        /* AUDIO_PWM工作时钟分频系数，默认1分频。 */
        unsigned int cfg_share_audio_pwm_div_num : 3;       /* [3:1] */
        /* 保留。 */
        unsigned int reserved_0              : 28;      /* [31:4] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_share_div_rb_1_t;
/* Define the union hw_share_fnpll_clken_sts_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * FNPLL FOUT1PH0时钟开关信号状态查询。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_fout1ph0_clken : 1;       /* [0] */
        /*
         * FNPLL FOUTPOSTDIV时钟开关信号状态查询。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutpostdiv_clken : 1;       /* [1] */
        /*
         * FNPLL FOUTVCO时钟开关信号状态查询。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutvco_clken  : 1;       /* [2] */
        /* 保留。 */
        unsigned int reserved_0              : 29;      /* [31:3] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_fnpll_clken_sts_t;
/* Define the union hw_share_bus_mux_sts_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 系统工作时钟第一级动态MUX选择状态查询。
         * 1：CMU_CLK_FOUTVCO时钟四分频（198M）；
         * 0：DCXO_SSI_32K时钟。
         */
        unsigned int hw_share_bus_foutvco_mux_sel : 1;       /* [0] */
        /*
         * 系统工作时钟第二级动态MUX选择状态查询。
         * 1：CMU_CLK_FOUTPOSTDIV（默认264M）；
         * 0：第一级动态MUX时钟结果。
         */
        unsigned int hw_share_bus_mux_sel    : 1;       /* [1] */
        /* 保留。 */
        unsigned int reserved_0              : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_bus_mux_sts_t;
/* Define the union hw_share_fnpll_clken_asys_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * A核投票FNPLL FOUT1PH0时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_fout1ph0_clken_asys : 1;       /* [0] */
        /*
         * A核投票FNPLL FOUTPOSTDIV时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutpostdiv_clken_asys : 1;       /* [1] */
        /*
         * A核投票FNPLL FOUTVCO时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutvco_clken_asys : 1;       /* [2] */
        /* 保留。 */
        unsigned int reserved_0              : 29;      /* [31:3] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_fnpll_clken_asys_t;
/* Define the union hw_share_bus_mux_asys_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * A核投票系统工作时钟源动态MUX选择。
         * 2'b00：DCXO_SSI_32K时钟；
         * 2'b01：CMU_CLK_FOUTVCO时钟四分频（198M）；
         * 2'b10/2'b11：CMU_CLK_FOUTPOSTDIV时钟（264M）。
         */
        unsigned int hw_share_bus_mux_sel_asys : 2;       /* [1:0] */
        /* 保留。 */
        unsigned int reserved_0              : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_bus_mux_asys_t;
/* Define the union hw_share_fnpll_clken_csys_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * C核投票FNPLL FOUT1PH0时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_fout1ph0_clken_csys : 1;       /* [0] */
        /*
         * C核投票FNPLL FOUTPOSTDIV时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutpostdiv_clken_csys : 1;       /* [1] */
        /*
         * C核投票FNPLL FOUTVCO时钟开关信号。
         * 0：时钟关闭；
         * 1：时钟开启。
         */
        unsigned int hw_share_foutvco_clken_csys : 1;       /* [2] */
        /* 保留。 */
        unsigned int reserved_0              : 29;      /* [31:3] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_fnpll_clken_csys_t;
/* Define the union hw_share_bus_mux_csys_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * C核投票系统工作时钟源动态MUX选择。
         * 2'b00：DCXO_SSI_32K时钟；
         * 2'b01：CMU_CLK_FOUTVCO时钟四分频（198M）；
         * 2'b10/2'b11：CMU_CLK_FOUTPOSTDIV时钟（264M）。
         */
        unsigned int hw_share_bus_mux_sel_csys : 2;       /* [1:0] */
        /* 保留。 */
        unsigned int reserved_0              : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} hw_share_bus_mux_csys_t;

/*
 * DEFINE GLOBAL STRUCT
 */
typedef struct {
    volatile share_ctl_id_t                       share_ctl_id;                        /* 0 */
    volatile unsigned int                         reserved0[15];                       /* 2 ~ 1e */
    volatile crg_share_clken_rb_0_t               crg_share_clken_rb_0;                /* 20 */
    volatile unsigned int                         reserved1;                           /* 22 */
    volatile crg_share_div_rb_0_t                 crg_share_div_rb_0;                  /* 24 */
    volatile unsigned int                         reserved2;                           /* 26 */
    volatile crg_share_sts_rb_0_t                 crg_share_sts_rb_0;                  /* 28 */
    volatile unsigned int                         reserved3;                           /* 2a */
    volatile crg_share_soft_rst_rb_0_t            crg_share_soft_rst_rb_0;             /* 2c */
    volatile unsigned int                         reserved4;                           /* 2e */
    volatile crg_share_sel_rb_0_t                 crg_share_sel_rb_0;                  /* 30 */
    volatile unsigned int                         reserved5;                           /* 32 */
    volatile crg_share_div_rb_1_t                 crg_share_div_rb_1;                  /* 34 */
    volatile unsigned int                         reserved6[5];                        /* 36 ~ 3e */
    volatile hw_share_fnpll_clken_sts_t           hw_share_fnpll_clken_sts;            /* 40 */
    volatile unsigned int                         reserved7;                           /* 42 */
    volatile hw_share_bus_mux_sts_t               hw_share_bus_mux_sts;                /* 44 */
    volatile unsigned int                         reserved8[13];                       /* 46 ~ 5e */
    volatile hw_share_fnpll_clken_asys_t          hw_share_fnpll_clken_asys;           /* 60 */
    volatile unsigned int                         reserved9;                           /* 62 */
    volatile hw_share_bus_mux_asys_t              hw_share_bus_mux_asys;               /* 64 */
    volatile unsigned int                         reserved10[13];                      /* 66 ~ 7e */
    volatile hw_share_fnpll_clken_csys_t          hw_share_fnpll_clken_csys;           /* 80 */
    volatile unsigned int                         reserved11;                          /* 82 */
    volatile hw_share_bus_mux_csys_t              hw_share_bus_mux_csys;               /* 84 */
} share_crg_rb_all_reg_t;

#endif /* __SHARE_CRG_RB_C_UNION_DEFINE_H__ */
