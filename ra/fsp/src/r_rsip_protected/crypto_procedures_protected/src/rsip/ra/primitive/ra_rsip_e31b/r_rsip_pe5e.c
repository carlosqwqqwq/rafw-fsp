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

rsip_ret_t r_rsip_pe5e (const uint32_t InData_EncMsg[], const uint32_t InData_EncMsgLength[])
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
            WR1_PROG(REG_002CH, bswap_32big(0x0000e503U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x50acedf9U), bswap_32big(0xbc7d9bbfU), bswap_32big(0x19f8bd10U), bswap_32big(0x4dccd83dU));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x0156b7a7U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000e503U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x07237a52U), bswap_32big(0x21775e4bU), bswap_32big(0x755ecfa6U), bswap_32big(0xd6f5980dU));
            r_rsip_func144();

            WAIT_STS(REG_0118H, 0, 1);

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000054U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            r_rsip_func100(bswap_32big(0x6383a08dU), bswap_32big(0x2505d3daU), bswap_32big(0xda7f2d3dU), bswap_32big(0x9ee7a6d0U));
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

                r_rsip_func101(bswap_32big(0x0cd1c542U), bswap_32big(0x75959d6aU), bswap_32big(0xaf7f470eU), bswap_32big(0x83417671U));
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

            r_rsip_func100(bswap_32big(0xba4dac35U), bswap_32big(0x54fc41eaU), bswap_32big(0x575ac99eU), bswap_32big(0x97d15ee3U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func101(bswap_32big(0x30860bb0U), bswap_32big(0xb2746f6dU), bswap_32big(0xe09feb8cU), bswap_32big(0x2dc35e91U));

                return RSIP_RET_FAIL;
            }
            else
            {
                r_rsip_func101(bswap_32big(0x67a3f3e7U), bswap_32big(0xad3d86d7U), bswap_32big(0x0639b60cU), bswap_32big(0x77cef6a7U));

                return RSIP_RET_PASS;
            }
        }
        else
        {
            r_rsip_func101(bswap_32big(0xf8f0097eU), bswap_32big(0xa367c207U), bswap_32big(0x84dd8e72U), bswap_32big(0xb0da756aU));

            return RSIP_RET_PASS;
        }
    }
}
