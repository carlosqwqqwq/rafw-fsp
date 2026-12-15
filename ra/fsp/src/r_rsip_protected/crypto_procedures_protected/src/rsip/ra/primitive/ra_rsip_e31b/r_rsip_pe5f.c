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

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pe5f (const uint32_t InData_Msg[],
                        const uint32_t InData_EncMsg[],
                        const uint32_t InData_EncMsgLength[],
                        uint32_t       OutData_KDFInfo[],
                        uint32_t       MAX_CNT)
{
    uint32_t iLoop = 0U;

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x800100a0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_EncMsgLength[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x000008e7U);

    WR1_PROG(REG_0094H, 0x300088a0U);
    WR1_PROG(REG_0094H, 0x00000000U);
    WR1_PROG(REG_0094H, 0x00030020U);

    WR1_PROG(REG_0094H, 0x00002ce0U);

    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x300088a0U);
    WR1_PROG(REG_0094H, 0x0000000dU);
    WR1_PROG(REG_0094H, 0x00030020U);

    WR1_PROG(REG_0094H, 0x00002ce0U);

    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x300088a0U);
    WR1_PROG(REG_0094H, 0x00000011U);
    WR1_PROG(REG_0094H, 0x00030020U);

    WR1_PROG(REG_0094H, 0x00002ce0U);

    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x38000ce7U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0x549ccffaU), bswap_32big(0xd2c82803U), bswap_32big(0x02dd2f34U), bswap_32big(0xb1f7684eU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x4cb37807U), bswap_32big(0x7a67dbe0U), bswap_32big(0x3128c006U), bswap_32big(0xa2bf5f53U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x38000ca5U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0x32cda91dU), bswap_32big(0x33d6b1d0U), bswap_32big(0x6852cc6eU), bswap_32big(0xf0ab794cU));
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
            WR1_PROG(REG_002CH, bswap_32big(0x0000e504U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x907e4426U), bswap_32big(0xdd8425aeU), bswap_32big(0x2df92839U), bswap_32big(0x826af11dU));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x0156b7a7U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000e504U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x64836343U), bswap_32big(0x204365bfU), bswap_32big(0xbb686a04U), bswap_32big(0xcf960efeU));
            r_rsip_func144();

            WAIT_STS(REG_0118H, 0, 1);

            r_rsip_func100(bswap_32big(0xb482cb24U), bswap_32big(0xdf8fde33U), bswap_32big(0x871ec7fdU), bswap_32big(0xe519827cU));
            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000054U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_009CH, 0x810100a0U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            WR1_PROG(REG_0094H, 0x0000a8a0U);
            WR1_PROG(REG_0094H, 0x00000002U);
            WR1_PROG(REG_0094H, 0x000268a5U);

            WR1_PROG(REG_0094H, 0x00000821U);

            for (iLoop = 0U; iLoop < S_RAM[0] - 5U; )
            {
                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0xf7008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[1 + iLoop]);

                WR1_PROG(REG_0000H, 0x01410011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x00002c20U);

                r_rsip_func101(bswap_32big(0xa87aed90U), bswap_32big(0xe7c781d0U), bswap_32big(0x63101ae9U), bswap_32big(0x41ad7cf2U));
                iLoop = iLoop + 4U;
            }

            WR1_PROG(REG_0094H, 0x38000825U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);
            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x40000000U);
            WR1_PROG(REG_00D0H, 0x07008d05U);
            WAIT_STS(REG_0014H, 31, 1);
            WR4_ADDR(REG_002CH, &InData_EncMsg[1 + iLoop]);

            WR1_PROG(REG_00D0H, 0x9c100005U);
            WR1_PROG(REG_0000H, 0x00410011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func100(bswap_32big(0x894d77e2U), bswap_32big(0xad9a61ebU), bswap_32big(0xe7081303U), bswap_32big(0xcea32df7U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x1a9dff0aU), bswap_32big(0x6670e7d7U), bswap_32big(0xe2f97a1dU), bswap_32big(0x52c8384fU));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                r_rsip_func101(bswap_32big(0x99653f4eU), bswap_32big(0x73b60773U), bswap_32big(0xf3c4105eU), bswap_32big(0x80146e12U));
            }
        }
        else
        {
            r_rsip_func101(bswap_32big(0x98e97c93U), bswap_32big(0x054e13b0U), bswap_32big(0x182a50f8U), bswap_32big(0x826f9ae9U));
        }

        WAIT_STS(REG_0118H, 0, 1);

        WR1_PROG(REG_0014H, 0x00020064U);

        for (iLoop = 0U; iLoop < MAX_CNT; iLoop++)
        {
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_Msg[iLoop]);
        }

        WR1_PROG(REG_0014H, 0x00000000U);
        WAIT_STS(REG_0118H, 8, 0);
        WR1_PROG(REG_0040H, 0x00001600U);

        WAIT_STS(REG_0118H, 4, 1);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x000000e5U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x126b14f2U), bswap_32big(0x425878d9U), bswap_32big(0xbab26185U), bswap_32big(0xa0069ac4U));
        r_rsip_func103();

        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x0c200104U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_009CH, 0x80010000U);
        WR1_PROG(REG_0000H, 0x03410005U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0000H, 0x0001000dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_0094H, 0x000034c0U);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x0000e505U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x2d591718U), bswap_32big(0x770aa36fU), bswap_32big(0x1093bce9U), bswap_32big(0xd01b5665U));
        r_rsip_func243();

        WR1_PROG(REG_0094H, 0x0000b4c0U);
        WR1_PROG(REG_0094H, 0x0156b7a7U);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x0000e505U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0xb3edee9bU), bswap_32big(0x88c8fa74U), bswap_32big(0xf76c7857U), bswap_32big(0x8f970ba3U));
        r_rsip_func144();

        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x08000044U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x08000054U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_0094H, 0x000008e7U);

        WR1_PROG(REG_0094H, 0x30003080U);
        WR1_PROG(REG_0094H, 0x00070020U);
        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x00000008U);
        WR1_PROG(REG_0094H, 0x00030040U);
        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x0000000cU);
        WR1_PROG(REG_0094H, 0x00000080U);

        r_rsip_func100(bswap_32big(0x1a5b79aeU), bswap_32big(0x4340f658U), bswap_32big(0xc75b46ffU), bswap_32big(0xa6043e9eU));
        WR1_PROG(REG_009CH, 0x810100a0U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        for (iLoop = 0U; iLoop < S_RAM[0]; )
        {
            r_rsip_func100(bswap_32big(0x6c5dfbc8U), bswap_32big(0x71e57c44U), bswap_32big(0x84e65389U), bswap_32big(0xa6fab530U));
            WR1_PROG(REG_00D4H, 0x40000000U);
            WR1_PROG(REG_00D0H, 0xe7008d05U);
            WR1_PROG(REG_0000H, 0x00450011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0008H, 0x00001012U);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KDFInfo[iLoop + 1]);

            WR1_PROG(REG_0094H, 0x0000a4e0U);
            WR1_PROG(REG_0094H, 0x00000004U);

            r_rsip_func101(bswap_32big(0xb7bfc7c8U), bswap_32big(0x816f9e50U), bswap_32big(0x89bff5dbU), bswap_32big(0x9b55f65cU));
            iLoop = iLoop + 4U;
        }

        WR1_PROG(REG_0094H, 0x380008e5U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);
        WR1_PROG(REG_0040H, 0x00402000U);

        r_rsip_func100(bswap_32big(0x8f250c82U), bswap_32big(0x99468f4eU), bswap_32big(0xb801ded7U), bswap_32big(0x8ba26f5aU));
        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x0c000104U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_00D4H, 0x40000000U);
        WR1_PROG(REG_00D0H, 0x09108105U);
        WR1_PROG(REG_0000H, 0x00410011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_0008H, 0x00001012U);
        WAIT_STS(REG_0008H, 30, 1);
        RD4_ADDR(REG_002CH, &OutData_KDFInfo[iLoop + 1]);

        r_rsip_func100(bswap_32big(0x4cbcbc61U), bswap_32big(0x6275a874U), bswap_32big(0x21b4d2a5U), bswap_32big(0x7b6a31e4U));
        WR1_PROG(REG_009CH, 0x81010000U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &OutData_KDFInfo[0]);

        r_rsip_func100(bswap_32big(0xeea06fc4U), bswap_32big(0xc326ae8eU), bswap_32big(0x54389cc2U), bswap_32big(0xcaecbfc8U));
        WR1_PROG(REG_003CH, 0x00000030U);

        r_rsip_func102(bswap_32big(0xc4809970U), bswap_32big(0x85e480eaU), bswap_32big(0xe03fd399U), bswap_32big(0x22156878U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
