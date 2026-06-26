/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: ASUB_CRG Definitions
 * Author: @CompanyNameTag
 * Create:  2024-04-16
 */

#ifndef __ASUB_CRG_RB_C_UNION_DEFINE_H__
#define __ASUB_CRG_RB_C_UNION_DEFINE_H__

/*
 * DEFINE REGISTER UNION
 */
/* Define the union acrg_id_t */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int acrg_id                 : 32;      /* [31:0] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} acrg_id_t;
/* Define the union crg_acrg_clken_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * wdt工作i时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_wdt_clken      : 1;       /* [0] */
        /*
         * wdt总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_wdt_apb_clken  : 1;       /* [1] */
        /*
         * timer工作时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_timer_clken    : 1;       /* [2] */
        /*
         * timer总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_timer_apb_clken : 1;       /* [3] */
        /*
         * pwm0时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_pwm0_clken     : 1;       /* [4] */
        /*
         * pwm1时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_pwm1_clken     : 1;       /* [5] */
        /*
         * vsensor工作时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int reserved_0              : 1;       /* [6] */
        /*
         * vsensor总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int reserved_1              : 1;       /* [7] */
        /*
         * uicc时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_uicc_clken     : 1;       /* [8] */
        /*
         * uart0时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_uart0_clken    : 1;       /* [9] */
        /*
         * uart1时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_uart1_clken    : 1;       /* [10] */
        /*
         * spi1工作时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_spi0_clken     : 1;       /* [11] */
        /*
         * spi0工作时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_spi1_clken     : 1;       /* [12] */
        /*
         * I2S时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_i2s_clken      : 1;       /* [13] */
        /*
         * I2C0总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_i2c_clken      : 1;       /* [14] */
        /*
         * I2C1总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_i2c1_clken     : 1;       /* [15] */
        /*
         * PM工作时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_hpm_clken      : 1;       /* [16] */
        /*
         * PM总线时钟开关使能信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_hpm_apb_clken  : 1;       /* [17] */
        /*
         * ACPU LOCK门控信号。
         * 0 时钟关闭；
         * 1 时钟开启。
         */
        unsigned int cfg_acrg_acpu_lock_clken : 1;       /* [18] */
        /* 保留。 */
        unsigned int reserved_2              : 13;      /* [31:19] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_clken_rb_0_t;
/* Define the union crg_acrg_div_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS系统APB分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_apb_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 2;       /* [3:2] */
        /* ASYS系统APB分频配置，默认2分频 */
        unsigned int cfg_acrg_apb_div_num    : 4;       /* [7:4] */
        /* 保留。 */
        unsigned int reserved_2              : 24;      /* [31:8] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_0_t;
/* Define the union crg_acrg_div_rb_1_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS I2C0工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_i2c_div_en     : 1;       /* [0] */
        /*
         * ASYS I2C0分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_i2c_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS I2C0工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_i2c_div_num    : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_1_t;
/* Define the union crg_acrg_div_rb_2_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS SPI0工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_spi0_div_en    : 1;       /* [0] */
        /*
         * ASYS SPI0分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_spi0_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS SPI0工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_spi0_div_num   : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_2_t;
/* Define the union crg_acrg_div_rb_3_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS SPI1工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_spi1_div_en    : 1;       /* [0] */
        /*
         * ASYS SPI1分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_spi1_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS SPI1工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_spi1_div_num   : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_3_t;
/* Define the union crg_acrg_div_rb_4_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS TIMER分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_timer_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 2;       /* [3:2] */
        /*
         * ASYS TIMER工作时钟分频配置，默认2分频
         * 当XO频点改变时，需要调整改分频比
         */
        unsigned int cfg_acrg_timer_div_num  : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_2              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_4_t;
/* Define the union crg_acrg_div_rb_5_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS WDT分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_wdt_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 2;       /* [3:2] */
        /*
         * ASYS WDT工作时钟分频配置，默认13分频
         * 当XO频点改变时，需要调整改分频比
         */
        unsigned int cfg_acrg_wdt_div_num    : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_2              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_5_t;
/* Define the union crg_acrg_div_rb_6_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS UART0工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_uart0_div_en   : 1;       /* [0] */
        /*
         * ASYS UART0分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_uart0_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS UART0工作时钟分频配置，默认2分频。最小分频为2，不支持配置为1分频 */
        unsigned int cfg_acrg_uart0_div_num  : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_6_t;
/* Define the union crg_acrg_div_rb_7_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS UART1工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_uart1_div_en   : 1;       /* [0] */
        /*
         * ASYS UART1分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_uart1_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS UART1工作时钟分频配置，默认2分频。最小分频为2，不支持配置为1分频 */
        unsigned int cfg_acrg_uart1_div_num  : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_7_t;
/* Define the union crg_acrg_div_rb_8_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS I2C1工作时钟开关：0 时钟关闭；1 时钟开启 */
        unsigned int cfg_acrg_i2c1_div_en    : 1;       /* [0] */
        /*
         * ASYS I2C1分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_i2c1_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_0              : 2;       /* [3:2] */
        /* ASYS I2C1工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_i2c1_div_num   : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_1              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_8_t;
/* Define the union crg_acrg_div_rb_9_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_2              : 2;       /* [3:2] */
        /* 分频器配置参数 */
        unsigned int reserved_3              : 5;       /* [8:4] */
        /* 保留。 */
        unsigned int reserved_4              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_9_t;
/* Define the union crg_acrg_div_rb_10_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS VSENSOR分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int reserved_1              : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_2              : 2;       /* [3:2] */
        /* ASYS VSENSOR工作时钟分频配置，默认1分频 */
        unsigned int reserved_3              : 5;       /* [8:4] */
        /* 分频器配置参数 */
        unsigned int reserved_4              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_10_t;
/* Define the union crg_acrg_div_rb_11_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * 27 步进x2，占空比调整
         * 26:18：第一阶段分频系数，分频能力为512/divcfg[26:18]
         * 17:9: 第二阶段分频系数，分频精度平滑
         * 8:0：第三阶段分频系数，分频精度平滑
         */
        unsigned int cfg_acrg_i2s_div_num    : 28;      /* [27:0] */
        /* 保留。 */
        unsigned int reserved_0              : 3;       /* [30:28] */
        /* I2S分频器分频系数加载使能，当改变分频配制时，需要先将其配置为0，再改变分频配置，再将其配置为1。 */
        unsigned int cfg_acrg_i2s_load_div_en : 1;       /* [31] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_11_t;
/* Define the union crg_acrg_div_rb_12_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS PWM0分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_pwm0_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 2;       /* [3:2] */
        /* ASYS PWM0工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_pwm0_div_num   : 5;       /* [8:4] */
        /* 分频器配置参数 */
        unsigned int reserved_2              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_12_t;
/* Define the union crg_acrg_div_rb_13_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* 分频器配置参数 */
        unsigned int reserved_0              : 1;       /* [0] */
        /*
         * ASYS PWM1分频器系数重装填使能，用于分频器分频系数无毛刺切换
         * 1）拉低该信号开始重新配置分频系数；
         * 2）拉高该信号使重装填分频系数使能；
         */
        unsigned int cfg_acrg_pwm1_load_div_en : 1;       /* [1] */
        /* 分频器配置参数 */
        unsigned int reserved_1              : 2;       /* [3:2] */
        /* ASYS PWM1工作时钟分频配置，默认1分频 */
        unsigned int cfg_acrg_pwm1_div_num   : 5;       /* [8:4] */
        /* 分频器配置参数 */
        unsigned int reserved_2              : 23;      /* [31:9] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_div_rb_13_t;
/* Define the union crg_acrg_soft_rst_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS CPU pulse软复位，解复位延迟周期数，默认63个cycle */
        unsigned int cfg_acrg_soft_rst_cpu_width : 6;       /* [5:0] */
        /* 软复位配置 */
        unsigned int reserved_0              : 2;       /* [7:6] */
        /* ASYS BUS pulse软复位，解复位延迟周期数，默认30个cycle */
        unsigned int cfg_acrg_soft_rst_bus_width : 6;       /* [13:8] */
        /* CRG_ACRG_SOFT_RST_RB_0 */
        unsigned int reserved_1              : 18;      /* [31:14] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_soft_rst_rb_0_t;
/* Define the union crg_acrg_soft_rst_rb_1_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* ASYS CPU软复位配置，脉冲复位，配置1复位 */
        unsigned int cfg_acrg_soft_rst_cpu_pulse : 1;       /* [0] */
        /* ASYS BUS软复位配置，脉冲复位，配置1复位 */
        unsigned int cfg_acrg_soft_rst_bus_pulse : 1;       /* [1] */
        /* CRG_ACRG_SOFT_RST_RB_0 */
        unsigned int reserved_0              : 30;      /* [31:2] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_soft_rst_rb_1_t;
/* Define the union crg_acrg_soft_rst_rb_2_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* WDT软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_wdt_n : 1;       /* [0] */
        /* UICC软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_uicc_n : 1;       /* [1] */
        /* TIMER软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_timer_n : 1;       /* [2] */
        /* VSENSRO软复位配置，低电平有效 */
        unsigned int reserved_0              : 1;       /* [3] */
        /* PWM0软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_pwm0_n : 1;       /* [4] */
        /* PWM1软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_pwm1_n : 1;       /* [5] */
        /* UART0软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_uart0_n : 1;       /* [6] */
        /* UART1软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_uart1_n : 1;       /* [7] */
        /* SPI0软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_spi0_n : 1;       /* [8] */
        /* SPI1软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_spi1_n : 1;       /* [9] */
        /* I2C0软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_i2c_n : 1;       /* [10] */
        /* I2S软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_i2s_n : 1;       /* [11] */
        /* I2C1软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_i2c1_n : 1;       /* [12] */
        /* PM软复位配置，低电平有效 */
        unsigned int cfg_acrg_soft_rst_hpm_n : 1;       /* [13] */
        /* CRG_ACRG_SOFT_RST_RB_0 */
        unsigned int reserved_1              : 18;      /* [31:14] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_soft_rst_rb_2_t;
/* Define the union crg_acrg_sel_rb_0_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* UART0时钟选择配置,0：XO，1：132M分频时钟；默认选择XO */
        unsigned int cfg_acrg_uart1_clkmux_sel : 1;       /* [0] */
        /* UART0时钟选择配置,0：XO，1：132M分频时钟；默认选择XO */
        unsigned int cfg_acrg_uart0_clkmux_sel : 1;       /* [1] */
        /* SPI1时钟选择配置,0：XO，1：198M分频时钟；默认选择XO */
        unsigned int cfg_acrg_spi1_clkmux_sel : 1;       /* [2] */
        /* SPI0时钟选择配置,0：XO，1：198M分频时钟；默认选择XO */
        unsigned int cfg_acrg_spi0_clkmux_sel : 1;       /* [3] */
        /* CRG_ACRG_SEL_RB_0 */
        unsigned int reserved_0              : 28;      /* [31:4] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_sel_rb_0_t;
/* Define the union crg_acrg_sts_rb_1_t */
typedef union {
    /* Define the struct bits */
    struct {
        /* SPI0动态MUX时钟切换状态，1：当前输出b路时钟 */
        unsigned int cfg_acrg_spi0_clk2mux_clkb_sts : 1;       /* [0] */
        /* SPI0动态MUX时钟切换状态，1：当前输出a路时钟 */
        unsigned int cfg_acrg_spi0_clk2mux_clka_sts : 1;       /* [1] */
        /* SPI1动态MUX时钟切换状态，1：当前输出b路时钟 */
        unsigned int cfg_acrg_spi1_clk2mux_clkb_sts : 1;       /* [2] */
        /* SPI1动态MUX时钟切换状态，1：当前输出a路时钟 */
        unsigned int cfg_acrg_spi1_clk2mux_clka_sts : 1;       /* [3] */
        /* UART0动态MUX时钟切换状态，1：当前输出b路时钟 */
        unsigned int cfg_acrg_uart0_clk2mux_clkb_sts : 1;       /* [4] */
        /* UART0动态MUX时钟切换状态，1：当前输出a路时钟 */
        unsigned int cfg_acrg_uart0_clk2mux_clka_sts : 1;       /* [5] */
        /* UART1动态MUX时钟切换状态，1：当前输出b路时钟 */
        unsigned int cfg_acrg_uart1_clk2mux_clkb_sts : 1;       /* [6] */
        /* UART1动态MUX时钟切换状态，1：当前输出a路时钟 */
        unsigned int cfg_acrg_uart1_clk2mux_clka_sts : 1;       /* [7] */
        /* CRG_ACRG_STS_RB_1 */
        unsigned int reserved_0              : 24;      /* [31:8] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} crg_acrg_sts_rb_1_t;

/*
 * DEFINE GLOBAL STRUCT
 */
typedef struct {
    volatile acrg_id_t                            acrg_id;                             /* 0 */
    volatile unsigned int                         reserved0[15];                       /* 2 ~ 1e */
    volatile crg_acrg_clken_rb_0_t                crg_acrg_clken_rb_0;                 /* 20 */
    volatile unsigned int                         reserved1;                           /* 22 */
    volatile crg_acrg_div_rb_0_t                  crg_acrg_div_rb_0;                   /* 24 */
    volatile unsigned int                         reserved2;                           /* 26 */
    volatile crg_acrg_div_rb_1_t                  crg_acrg_div_rb_1;                   /* 28 */
    volatile unsigned int                         reserved3;                           /* 2a */
    volatile crg_acrg_div_rb_2_t                  crg_acrg_div_rb_2;                   /* 2c */
    volatile unsigned int                         reserved4;                           /* 2e */
    volatile crg_acrg_div_rb_3_t                  crg_acrg_div_rb_3;                   /* 30 */
    volatile unsigned int                         reserved5;                           /* 32 */
    volatile crg_acrg_div_rb_4_t                  crg_acrg_div_rb_4;                   /* 34 */
    volatile unsigned int                         reserved6;                           /* 36 */
    volatile crg_acrg_div_rb_5_t                  crg_acrg_div_rb_5;                   /* 38 */
    volatile unsigned int                         reserved7;                           /* 3a */
    volatile crg_acrg_div_rb_6_t                  crg_acrg_div_rb_6;                   /* 3c */
    volatile unsigned int                         reserved8;                           /* 3e */
    volatile crg_acrg_div_rb_7_t                  crg_acrg_div_rb_7;                   /* 40 */
    volatile unsigned int                         reserved9;                           /* 42 */
    volatile crg_acrg_div_rb_8_t                  crg_acrg_div_rb_8;                   /* 44 */
    volatile unsigned int                         reserved10;                          /* 46 */
    volatile crg_acrg_div_rb_9_t                  crg_acrg_div_rb_9;                   /* 48 */
    volatile unsigned int                         reserved11;                          /* 4a */
    volatile crg_acrg_div_rb_10_t                 crg_acrg_div_rb_10;                  /* 4c */
    volatile unsigned int                         reserved12;                          /* 4e */
    volatile crg_acrg_div_rb_11_t                 crg_acrg_div_rb_11;                  /* 50 */
    volatile unsigned int                         reserved13;                          /* 52 */
    volatile crg_acrg_div_rb_12_t                 crg_acrg_div_rb_12;                  /* 54 */
    volatile unsigned int                         reserved14;                          /* 56 */
    volatile crg_acrg_div_rb_13_t                 crg_acrg_div_rb_13;                  /* 58 */
    volatile unsigned int                         reserved15[19];                      /* 5a ~ 7e */
    volatile crg_acrg_soft_rst_rb_0_t             crg_acrg_soft_rst_rb_0;              /* 80 */
    volatile unsigned int                         reserved16;                          /* 82 */
    volatile crg_acrg_soft_rst_rb_1_t             crg_acrg_soft_rst_rb_1;              /* 84 */
    volatile unsigned int                         reserved17;                          /* 86 */
    volatile crg_acrg_soft_rst_rb_2_t             crg_acrg_soft_rst_rb_2;              /* 88 */
    volatile unsigned int                         reserved18;                          /* 8a */
    volatile crg_acrg_sel_rb_0_t                  crg_acrg_sel_rb_0;                   /* 8c */
    volatile unsigned int                         reserved19;                          /* 8e */
    volatile crg_acrg_sts_rb_1_t                  crg_acrg_sts_rb_1;                   /* 90 */
} asub_crg_rb_all_reg_t;

#endif /* __ASUB_CRG_RB_C_UNION_DEFINE_H__ */
