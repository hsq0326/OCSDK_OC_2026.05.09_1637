/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * File name     :  fnpll_vote_rb_c_union_define.h
 * Project line  :
 * Department    :
 * Author        :  Hi2131 SoC
 * Version       :  1.0
 * Date          :
 * Description   :  The description of xxx project
 * Others        :  Generated automatically by nManager V5.1
 * History       :  Hi2131 SoC 2024/03/30 11:39:52 Create file
 */

#ifndef __FNPLL_VOTE_RB_C_UNION_DEFINE_H__
#define __FNPLL_VOTE_RB_C_UNION_DEFINE_H__

/*
 * DEFINE REGISTER UNION
 */
/* Define the union fnpll_vote_a_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * fnpll_ldo0p9_en的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo0p9_en_a  : 1;       /* [0] */
        /*
         * fnpll_ldo0p9_en_delay的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         * 1：A核开启FNPLL投票。
         */
        unsigned int vote_fnpll_ldo0p9_en_delay_a : 1;       /* [1] */
        /*
         * fnpll_ldo1p8_en的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo1p8_en_a  : 1;       /* [2] */
        /*
         * fnpll_ldo1p8_en_delay的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo1p8_en_delay_a : 1;       /* [3] */
        /*
         * fnpll_iso_en的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_iso_en_a     : 1;       /* [4] */
        /*
         * fnpll_iso_pd的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_pd_a         : 1;       /* [5] */
        /*
         * fnpll_foutpostdivpd的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_foutpostdivpd_a : 1;       /* [6] */
        /*
         * fnpll_fout2xpd的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_fout2xpd_a   : 1;       /* [7] */
        /*
         * fnpll_fout4phasepd的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_fout4phasepd_a : 1;       /* [8] */
        /*
         * fnpll_iso_bypass的投票寄存器。
         * 0：A核关闭FNPLL投票；
         * 1：A核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_bypass_a     : 1;       /* [9] */
        /* 保留。 */
        unsigned int reserved_0              : 22;      /* [31:10] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} fnpll_vote_a_t;
/* Define the union fnpll_vote_c_t */
typedef union {
    /* Define the struct bits */
    struct {
        /*
         * fnpll_ldo0p9_en的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo0p9_en_c  : 1;       /* [0] */
        /*
         * fnpll_ldo0p9_en_delay的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo0p9_en_delay_c : 1;       /* [1] */
        /*
         * fnpll_ldo1p8_en的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo1p8_en_c  : 1;       /* [2] */
        /*
         * fnpll_ldo1p8_en_delay的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_ldo1p8_en_delay_c : 1;       /* [3] */
        /*
         * fnpll_iso_en的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_iso_en_c     : 1;       /* [4] */
        /*
         * fnpll_iso_pd的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_pd_c         : 1;       /* [5] */
        /*
         * fnpll_foutpostdivpd的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_foutpostdivpd_c : 1;       /* [6] */
        /*
         * fnpll_fout2xpd的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_fout2xpd_c   : 1;       /* [7] */
        /*
         * fnpll_fout4phasepd的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_fout4phasepd_c : 1;       /* [8] */
        /*
         * fnpll_iso_bypass的投票寄存器。
         * 0：C核关闭FNPLL投票；
         * 1：C核开启FNPLL投票。
         * <B>注意：当两个核中的任意一个投票开启时就会开启，当两个核都投票关闭时才能关闭。<B>
         */
        unsigned int vote_fnpll_bypass_c     : 1;       /* [9] */
        /* 保留。 */
        unsigned int reserved_0              : 22;      /* [31:10] */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} fnpll_vote_c_t;

#endif /* __FNPLL_VOTE_RB_C_UNION_DEFINE_H__ */
