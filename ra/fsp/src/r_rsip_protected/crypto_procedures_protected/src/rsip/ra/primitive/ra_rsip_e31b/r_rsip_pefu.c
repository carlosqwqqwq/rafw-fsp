/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_primitive.h"
#include "r_rsip_reg.h"
#include "r_rsip_util.h"
#include "r_rsip_sub_func.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pefu (const uint32_t InData_Msg1[],
                        const uint32_t InData_Msg1Length[],
                        const uint32_t InData_EncMsg[],
                        const uint32_t InData_EncMsgLength[],
                        const uint32_t InData_Msg2[],
                        const uint32_t InData_Msg2Length[])
{
    WR1_PROG(REG_0014H, 0x000002c7U);
    WR1_PROG(REG_009CH, 0x80030060U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Msg1Length[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_EncMsgLength[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Msg2Length[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x38008c60U);
    WR1_PROG(REG_0094H, 0xfffffffeU);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x00000821U);
    WR1_PROG(REG_0094H, 0x00002423U);
    WR1_PROG(REG_0094H, 0x00002424U);
    WR1_PROG(REG_0094H, 0x00002425U);

    r_rsip_func100(bswap_32big(0x20c68649U), bswap_32big(0x2ee54a80U), bswap_32big(0x6b8c6b30U), bswap_32big(0x991629dcU));
    WR1_PROG(REG_0094H, 0x00007c00U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_0094H, 0x38008c80U);
        WR1_PROG(REG_0094H, 0xfffffff7U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        WR1_PROG(REG_0094H, 0x38008c20U);
        WR1_PROG(REG_0094H, 0x0000000fU);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func101(bswap_32big(0x68f0e05aU), bswap_32big(0x48fe6ffcU), bswap_32big(0x0e010955U), bswap_32big(0x54cf7cffU));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_0094H, 0x38008c80U);
        WR1_PROG(REG_0094H, 0xfffffff3U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        WR1_PROG(REG_0094H, 0x38008c20U);
        WR1_PROG(REG_0094H, 0x0000001fU);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func101(bswap_32big(0xcd3d7f6bU), bswap_32big(0xcb17f592U), bswap_32big(0xbc37d587U), bswap_32big(0xd53cfadcU));
    }

    r_rsip_func100(bswap_32big(0x2051e62cU), bswap_32big(0xd787fde3U), bswap_32big(0x2674702aU), bswap_32big(0x2968af68U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x9050282aU), bswap_32big(0xdaf5a511U), bswap_32big(0xb1ac84fbU), bswap_32big(0x7bf19b9bU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x00000821U);

        WR1_PROG(REG_0094H, 0x00003405U);

        WR1_PROG(REG_0094H, 0x38000c84U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0xb1c8b266U), bswap_32big(0xb47a3833U), bswap_32big(0xf14d1ed2U), bswap_32big(0x0d980cacU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0014H, 0x000000c7U);
            WR1_PROG(REG_009CH, 0x800100c0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_EncMsg[0]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef01U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xc48cad69U), bswap_32big(0xe69c9cb9U), bswap_32big(0x5db93c54U), bswap_32big(0x1dadf180U));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x0156b7a7U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef01U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x4e4f3e06U), bswap_32big(0x2e9b3ffaU), bswap_32big(0xdb1966eaU), bswap_32big(0x60b9d225U));
            r_rsip_func144();

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_0094H, 0x000038a7U);

            r_rsip_func100(bswap_32big(0xe2b13254U), bswap_32big(0x69903e88U), bswap_32big(0x11fbbb07U), bswap_32big(0x85daeff3U));

            WR1_PROG(REG_0094H, 0x00007c05U);
            WR1_PROG(REG_0040H, 0x00600000U);

            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
            {
                WR1_PROG(REG_0014H, 0x000007c1U);
                WR1_PROG(REG_00D4H, 0x40000100U);
                WR1_PROG(REG_00D0H, 0xf7009d07U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[1]);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[5]);

                WR1_PROG(REG_00B0H, 0x00001404U);
                WR1_PROG(REG_0000H, 0x00c10021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x07008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[9]);

                r_rsip_func101(bswap_32big(0x6dd87813U), bswap_32big(0x37cd0acdU), bswap_32big(0x2b1f570bU), bswap_32big(0xc76b1883U));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
            {
                WR1_PROG(REG_0014H, 0x00000bc1U);
                WR1_PROG(REG_00D4H, 0x40000200U);
                WR1_PROG(REG_00D0H, 0xf7009d07U);

                r_rsip_func_sub_writeby4words_blocking(&InData_EncMsg[1], 12);

                WR1_PROG(REG_00B0H, 0x00009406U);
                WR1_PROG(REG_0000H, 0x00c10031U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x07008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[13]);

                r_rsip_func101(bswap_32big(0x8a089bfdU), bswap_32big(0x055ff144U), bswap_32big(0xb3d53476U), bswap_32big(0x7d5e2802U));
            }

            WR1_PROG(REG_00D0H, 0x9c100005U);
            WR1_PROG(REG_0000H, 0x00410011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func100(bswap_32big(0x223e7877U), bswap_32big(0xfd141ea8U), bswap_32big(0xaef68457U), bswap_32big(0xcf311211U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0094H, 0x00002c20U);
                r_rsip_func101(bswap_32big(0xf0bf0bdbU), bswap_32big(0x62a4594fU), bswap_32big(0xb2977fb4U), bswap_32big(0x28da4a47U));
            }

            r_rsip_func101(bswap_32big(0x48550549U), bswap_32big(0x194c7364U), bswap_32big(0xbd69b641U), bswap_32big(0x2afc3331U));
        }

        WR1_PROG(REG_0094H, 0x38000c21U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0x6dfa1ba6U), bswap_32big(0x583c4e78U), bswap_32big(0xa08f9d0cU), bswap_32big(0xc2cfb88bU));
        WR1_PROG(REG_0040H, 0x00400000U);
        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0x12a70674U), bswap_32big(0xc03b6957U), bswap_32big(0x67b83946U), bswap_32big(0xcaf30cadU));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            WAIT_STS(REG_0118H, 0, 1);

            WR1_PROG(REG_0094H, 0x38000c63U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x85d3f6a5U), bswap_32big(0xe95e96cbU), bswap_32big(0x31bdc13dU), bswap_32big(0xc4c70a7aU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0014H, 0x000000c4U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_Msg1[0]);

                r_rsip_func101(bswap_32big(0x74b78b08U), bswap_32big(0xa521ee3dU), bswap_32big(0x77ca416fU), bswap_32big(0x10412abcU));
            }

            WR1_PROG(REG_0094H, 0x38000c84U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0xd4d68cc7U), bswap_32big(0xf09286f3U), bswap_32big(0x4927f158U), bswap_32big(0x409ae0e9U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func100(bswap_32big(0x50e0cb8fU), bswap_32big(0x880543e7U), bswap_32big(0x20d4edaeU), bswap_32big(0xdb064aadU));

                WR1_PROG(REG_0094H, 0x00007c05U);
                WR1_PROG(REG_0040H, 0x00600000U);

                if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_00B0H, 0x00001804U);
                    WR1_PROG(REG_0000H, 0x01430021U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func101(bswap_32big(0x4672248bU), bswap_32big(0x44845bf7U), bswap_32big(0xec0a2854U), bswap_32big(0xb071091dU));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                {
                    WR1_PROG(REG_00B0H, 0x00009806U);
                    WR1_PROG(REG_0000H, 0x01430031U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func101(bswap_32big(0x9644f810U), bswap_32big(0xabdba459U), bswap_32big(0x938ec2afU), bswap_32big(0x527d8cf1U));
                }

                r_rsip_func101(bswap_32big(0x30e4c14bU), bswap_32big(0x79c2dd19U), bswap_32big(0x5fb13679U), bswap_32big(0x62ef09faU));
            }

            r_rsip_func100(bswap_32big(0x881be5afU), bswap_32big(0xeb8fad95U), bswap_32big(0x3449bef5U), bswap_32big(0x2cfccca6U));

            WR1_PROG(REG_009CH, 0x81010000U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            WR1_PROG(REG_0014H, 0x00020064U);

            r_rsip_func_sub_writeby16words_withremainder_blocking(InData_Msg2, (const uint64_t)(S_RAM[0]));

            WR1_PROG(REG_0014H, 0x00000000U);
            WAIT_STS(REG_0118H, 8, 0);
            WR1_PROG(REG_0040H, 0x00001600U);

            WR1_PROG(REG_0094H, 0x0000b420U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_0094H, 0x00003801U);

            r_rsip_func101(bswap_32big(0xc03219eeU), bswap_32big(0xec62c7bdU), bswap_32big(0x19553579U), bswap_32big(0xb6b297a6U));

            return RSIP_RET_PASS;
        }
    }
}
