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

rsip_ret_t r_rsip_p90 (const uint32_t InData_Cmd[],
                       const uint32_t InData_KeyIndex[],
                       const uint32_t InData_WrappedKeyType[],
                       const uint32_t InData_Text[],
                       uint32_t       OutData_KeyIndex[],
                       const uint32_t WRAPPED_KEY_SIZE,
                       const uint32_t KEY_INDEX_SIZE)
{
    int32_t iLoop = 0U;
    int32_t jLoop = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00900001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000001c7U);
    WR1_PROG(REG_009CH, 0x800200c0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Cmd[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_WrappedKeyType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x00003407U);

    WR1_PROG(REG_0094H, 0x3420a8c0U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x3420a800U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000001U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0x491d2c27U),
                   bswap_32big(0x9b67b085U),
                   bswap_32big(0x6db908d0U),
                   bswap_32big(0xa99449f9U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xdd372205U), bswap_32big(0x49dcadc2U), bswap_32big(0x8d5a1ed9U),
                       bswap_32big(0x5e358ea9U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x00003486U);

        WR1_PROG(REG_0094H, 0x38000c84U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0x2275e599U), bswap_32big(0xe5b3f6deU), bswap_32big(0x5642078fU),
                       bswap_32big(0x43d1d78fU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x0000b4a0U);
            WR1_PROG(REG_0094H, 0x00000005U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000090U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x77349c51U), bswap_32big(0xae73de09U), bswap_32big(0x25079b78U),
                           bswap_32big(0x57ffd125U));
            r_rsip_func440(InData_KeyIndex);

            r_rsip_func100(bswap_32big(0xdc813d17U), bswap_32big(0x728e8ff7U), bswap_32big(0x6aa7dd6fU),
                           bswap_32big(0x9de57098U));
            WR1_PROG(REG_00D0H, 0x08000085U);
            WR1_PROG(REG_00B0H, 0x00000801U);
            WR1_PROG(REG_0000H, 0x00430009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00B0H, 0x00000802U);
            WR1_PROG(REG_0000H, 0x00430009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00D4H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xbdfb67c4U), bswap_32big(0xc3db8de3U), bswap_32big(0xe5596a93U),
                           bswap_32big(0x3efff2b0U));
        }
        else
        {
            WR1_PROG(REG_0094H, 0x0000b4a0U);
            WR1_PROG(REG_0094H, 0x00000007U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000090U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xd5e25310U), bswap_32big(0xfd9eebcbU), bswap_32big(0xb61964d2U),
                           bswap_32big(0x1fc89009U));
            r_rsip_func441(InData_KeyIndex);

            r_rsip_func100(bswap_32big(0x34e9cf71U), bswap_32big(0xb85cc0c1U), bswap_32big(0x2c1c64f7U),
                           bswap_32big(0x24b543b9U));
            WR1_PROG(REG_00D0H, 0x08000085U);
            WR1_PROG(REG_00B0H, 0x0000181eU);
            WR1_PROG(REG_0000H, 0x00430011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func100(bswap_32big(0xc2637537U), bswap_32big(0xf6832a75U), bswap_32big(0x86a930d9U),
                           bswap_32big(0x389b63f3U));
            WR1_PROG(REG_00D0H, 0x08000095U);
            WR1_PROG(REG_0000H, 0x00430011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00D4H, 0x40000000U);

            r_rsip_func101(bswap_32big(0xa2dcc7fdU), bswap_32big(0x376f0278U), bswap_32big(0x3c586075U),
                           bswap_32big(0x2d6c1cc2U));
        }

        r_rsip_func100(bswap_32big(0x62b3e89dU), bswap_32big(0xd089e82cU), bswap_32big(0xecffe656U),
                       bswap_32big(0x574a9244U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0x570b310aU), bswap_32big(0x36081572U), bswap_32big(0x173b5c4eU),
                           bswap_32big(0x371537d0U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_KEY_FAIL;
        }
        else
        {
            r_rsip_func030();

            WR1_PROG(REG_0094H, 0x00002ca0U);

            WR1_PROG(REG_00D0H, 0x08000044U);
            WR1_PROG(REG_009CH, 0x810100c0U);
            WR1_PROG(REG_0000H, 0x00490005U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00D0H, 0x08000054U);
            WR1_PROG(REG_009CH, 0x810100e0U);
            WR1_PROG(REG_0000H, 0x00490005U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0014H, 0x000001c7U);
            WR1_PROG(REG_009CH, 0x80020000U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_Text[0]);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_Text[1]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0094H, 0x00000884U);

            WR1_PROG(REG_0094H, 0x00000863U);
            WR1_PROG(REG_0094H, 0x00002c60U);

            for (iLoop = 2U; iLoop < (int32_t)WRAPPED_KEY_SIZE; )
            {
                WR1_PROG(REG_0014H, 0x000001c7U);
                WR1_PROG(REG_009CH, 0x80820004U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_Text[iLoop]);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_Text[iLoop + 1]);
                WR1_PROG(REG_0024H, 0x00000000U);

                WR1_PROG(REG_0094H, 0x0000a480U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_0094H, 0x00002c60U);

                r_rsip_func101(bswap_32big(0xc797c74aU),
                               bswap_32big(0x921aa45cU),
                               bswap_32big(0x8aca4da0U),
                               bswap_32big(0x0c091ec8U));
                iLoop = iLoop + 2;
            }

            WR1_PROG(REG_0094H, 0x38000865U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x0000a880U);
            WR1_PROG(REG_0094H, 0x00000008U);

            WR1_PROG(REG_00D0H, 0x08000065U);
            WR1_PROG(REG_009CH, 0x81020080U);
            WR1_PROG(REG_0000H, 0x00490009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0000H, 0x00400009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0094H, 0x000034c5U);
            WR1_PROG(REG_0094H, 0x000030c0U);

            WR1_PROG(REG_0094H, 0x00003486U);
            WR1_PROG(REG_0094H, 0x00026c84U);
            WR1_PROG(REG_0094H, 0x00016cc6U);
            WR1_PROG(REG_0094H, 0x00002486U);

            WR1_PROG(REG_0094H, 0x000008a5U);

            for (jLoop = 5; jLoop >= 0; jLoop--)
            {
                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x0c200104U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_009CH, 0x800100e0U);
                WR1_PROG(REG_0000H, 0x03410005U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_009CH, 0x800100c0U);
                WR1_PROG(REG_0000H, 0x03410005U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0000H, 0x00010009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x000030c0U);

                for (iLoop = (int32_t)(WRAPPED_KEY_SIZE / 2) - 1; iLoop >= 1; iLoop--)
                {
                    WR1_PROG(REG_0094H, 0x00000824U);

                    WR1_PROG(REG_00D0H, 0x0a00810dU);
                    WR1_PROG(REG_009CH, 0x81020000U);
                    WR1_PROG(REG_0000H, 0x00490009U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);
                    WR1_PROG(REG_009CH, 0x81820007U);
                    WR1_PROG(REG_0000H, 0x00490009U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_009CH, 0x80040000U);
                    WR1_PROG(REG_0000H, 0x03410011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0094H, 0x00003c47U);
                    WR1_PROG(REG_0094H, 0x0000a4e0U);
                    WR1_PROG(REG_0094H, 0x00000004U);
                    WR1_PROG(REG_0094H, 0x00003c67U);
                    WR1_PROG(REG_0094H, 0x0000a8e0U);
                    WR1_PROG(REG_0094H, 0x0000000cU);

                    WR1_PROG(REG_0094H, 0x00003080U);

                    WR1_PROG(REG_0094H, 0x000030c0U);

                    r_rsip_func101(bswap_32big(0xdc6d207dU),
                                   bswap_32big(0x6bd52b24U),
                                   bswap_32big(0xcb01abe2U),
                                   bswap_32big(0x3680a630U));
                }

                WR1_PROG(REG_0094H, 0x38000cc6U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x00002ca0U);

                r_rsip_func101(bswap_32big(0x9916852fU),
                               bswap_32big(0x75123cedU),
                               bswap_32big(0x235e63b7U),
                               bswap_32big(0xec4384e0U));
            }

            WR1_PROG(REG_0094H, 0x380088a0U);
            WR1_PROG(REG_0094H, 0x00000006U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x38008800U);
            WR1_PROG(REG_0094H, 0xa6a6a6a6U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            WR1_PROG(REG_0094H, 0x38008820U);
            WR1_PROG(REG_0094H, 0xa6a6a6a6U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x08f5a9fdU), bswap_32big(0xeb73931dU), bswap_32big(0x8cb496c6U),
                           bswap_32big(0xe1fe1d3eU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x9194a1c3U),
                               bswap_32big(0x8c2b8e95U),
                               bswap_32big(0x1aeb8489U),
                               bswap_32big(0x3fea927fU));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                WR1_PROG(REG_0094H, 0x00000842U);
                WR1_PROG(REG_009CH, 0x81880002U);
                WR1_PROG(REG_00B0H, 0x00001404U);
                WR1_PROG(REG_0000H, 0x00c90021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x0c100104U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_009CH, 0x80010020U);
                WR1_PROG(REG_0000H, 0x03410005U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0000H, 0x0001000dU);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a820U);
                WR1_PROG(REG_0094H, 0x00000005U);

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x0c000104U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_009CH, 0x80010080U);
                WR1_PROG(REG_0000H, 0x03410005U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0000H, 0x0001000dU);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000090U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x894b7049U), bswap_32big(0xeb4bab3bU), bswap_32big(0xd8821de1U), bswap_32big(0x9336dd78U));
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
                WR1_PROG(REG_002CH, bswap_32big(0x00000090U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x3ef63164U),
                               bswap_32big(0x8ffb6053U),
                               bswap_32big(0xa6fa38caU),
                               bswap_32big(0x42a8a3e4U));
                r_rsip_func243();

                WR1_PROG(REG_0094H, 0x000034c4U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000090U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0xdee6e7ccU),
                               bswap_32big(0xbd287502U),
                               bswap_32big(0xe6f2e66aU),
                               bswap_32big(0x062fa579U));
                r_rsip_func144();

                WR1_PROG(REG_0094H, 0x00000842U);
                WR1_PROG(REG_00B0H, 0x00001804U);
                WR1_PROG(REG_009CH, 0x80880002U);
                WR1_PROG(REG_0000H, 0x03430021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x08000044U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x08000054U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_0094H, 0x00000884U);

                for (iLoop = 0U; iLoop < (int32_t)KEY_INDEX_SIZE - 5; )
                {
                    WR1_PROG(REG_0094H, 0x000008c6U);
                    WR1_PROG(REG_0094H, 0x34202881U);
                    WR1_PROG(REG_0094H, 0x2000d0c0U);

                    WR1_PROG(REG_0094H, 0x00007c06U);
                    WR1_PROG(REG_0040H, 0x00602000U);

                    r_rsip_func100(bswap_32big(0xa2cc78b3U),
                                   bswap_32big(0x8f1efb67U),
                                   bswap_32big(0x00cfc04aU),
                                   bswap_32big(0x04047410U));
                    WR1_PROG(REG_00D4H, 0x40000000U);
                    WR1_PROG(REG_00D0H, 0xe7008d05U);
                    WR1_PROG(REG_009CH, 0x81840007U);
                    WR1_PROG(REG_0000H, 0x00490011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0008H, 0x00001012U);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD4_ADDR(REG_002CH, &OutData_KeyIndex[iLoop + 1]);

                    WR1_PROG(REG_0094H, 0x0000a4e0U);
                    WR1_PROG(REG_0094H, 0x00000010U);

                    WR1_PROG(REG_0094H, 0x0000a480U);
                    WR1_PROG(REG_0094H, 0x00000004U);

                    r_rsip_func101(bswap_32big(0xe2587519U),
                                   bswap_32big(0x80eb5929U),
                                   bswap_32big(0x9fdc084bU),
                                   bswap_32big(0xadd8c5bcU));
                    iLoop = iLoop + 4;
                }

                WR1_PROG(REG_0094H, 0x38000881U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                r_rsip_func100(bswap_32big(0xee551dbfU),
                               bswap_32big(0x837a49e2U),
                               bswap_32big(0x955e080dU),
                               bswap_32big(0xa5a69421U));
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
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[iLoop + 1]);

                r_rsip_func100(bswap_32big(0xb9683f54U),
                               bswap_32big(0x4271f4f2U),
                               bswap_32big(0x30ab064dU),
                               bswap_32big(0xc424380bU));
                WR1_PROG(REG_009CH, 0x81010000U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &OutData_KeyIndex[0]);

                r_rsip_func102(bswap_32big(0x31d17c2aU),
                               bswap_32big(0xf7ec79bbU),
                               bswap_32big(0xbd4406b9U),
                               bswap_32big(0xb8d1d24fU));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_PASS;
            }
        }
    }
}
