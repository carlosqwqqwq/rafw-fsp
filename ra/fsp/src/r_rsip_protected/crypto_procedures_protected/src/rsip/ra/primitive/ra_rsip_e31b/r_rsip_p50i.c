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

rsip_ret_t r_rsip_p50i (const uint32_t InData_Cmd[],
                        const uint32_t InData_KeyIndex[],
                        const uint32_t InData_IVType[],
                        const uint32_t InData_IV[])
{
    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00500001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010080U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Cmd[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x0000b4a0U);
    WR1_PROG(REG_0094H, 0x00000007U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000050U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x4c431ea3U), bswap_32big(0x9f5e166fU), bswap_32big(0xdbff17fdU), bswap_32big(0x1f0a4280U));
    r_rsip_func441(InData_KeyIndex);

    r_rsip_func100(bswap_32big(0xc72b953fU),
                   bswap_32big(0xf44f3f40U),
                   bswap_32big(0xf6bf8ef1U),
                   bswap_32big(0x44454824U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xb3b35697U), bswap_32big(0x4bc69215U), bswap_32big(0x4d3e90edU),
                       bswap_32big(0x96ad2322U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_KEY_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x3c00a880U);
        WR1_PROG(REG_0094H, 0x00000002U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0x20b692c5U), bswap_32big(0xe356f1adU), bswap_32big(0xfb4fb5deU),
                       bswap_32big(0xd06d7220U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x000008a5U);

            WR1_PROG(REG_0094H, 0x3c00a880U);
            WR1_PROG(REG_0094H, 0x00000004U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x1b1507a6U), bswap_32big(0x98ea00e8U), bswap_32big(0xa0800948U),
                           bswap_32big(0x0093ac3eU));
            WR1_PROG(REG_0040H, 0x00400000U);
            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0014H, 0x000000c7U);
                WR1_PROG(REG_009CH, 0x800100a0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_IVType[0]);
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x3c143e0dU), bswap_32big(0x826c3a61U), bswap_32big(0xafe406f1U), bswap_32big(0x9f8452caU));
            }

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000050U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x74cb01eaU), bswap_32big(0x49fdafa2U), bswap_32big(0x2e63b2d3U), bswap_32big(0xbf79bc07U));
            r_rsip_func510(InData_IV);

            r_rsip_func100(bswap_32big(0xcf7f90e6U), bswap_32big(0x58e56d89U), bswap_32big(0x41b784e7U), bswap_32big(0x9e7ef1b9U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0xd950c0d9U),
                               bswap_32big(0x50e1397dU),
                               bswap_32big(0xe20e392bU),
                               bswap_32big(0x01b8fc82U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                WR1_PROG(REG_00D0H, 0x08000045U);
                WR1_PROG(REG_00B0H, 0x00000801U);
                WR1_PROG(REG_0000H, 0x00430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_00B0H, 0x00000802U);
                WR1_PROG(REG_0000H, 0x00430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0x37822453U),
                               bswap_32big(0xd4941e43U),
                               bswap_32big(0x82bf20ddU),
                               bswap_32big(0x3fd3307bU));
            }
        }

        r_rsip_func100(bswap_32big(0x613c7850U), bswap_32big(0x34d36d40U), bswap_32big(0x61378852U), bswap_32big(0x4534a65eU));
        WR1_PROG(REG_00D0H, 0x08000085U);
        WR1_PROG(REG_00B0H, 0x0000181eU);
        WR1_PROG(REG_0000H, 0x00430011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        r_rsip_func100(bswap_32big(0x921d0200U), bswap_32big(0xb4f5e286U), bswap_32big(0xfee53ac8U), bswap_32big(0x8a37efb3U));
        WR1_PROG(REG_00D0H, 0x08000095U);
        WR1_PROG(REG_0000H, 0x00430011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_0094H, 0x0c003080U);
        WR1_PROG(REG_0094H, 0x2000b4e0U);
        WR1_PROG(REG_0094H, 0x0a000100U);

        WR1_PROG(REG_0094H, 0x0c003080U);
        WR1_PROG(REG_0094H, 0x2000b4e0U);
        WR1_PROG(REG_0094H, 0x0a000108U);

        WR1_PROG(REG_0094H, 0x0c003080U);
        WR1_PROG(REG_0094H, 0x2000b4e0U);
        WR1_PROG(REG_0094H, 0x0e000500U);

        WR1_PROG(REG_0094H, 0x0c003080U);
        WR1_PROG(REG_0094H, 0x2000b4e0U);
        WR1_PROG(REG_0094H, 0x09000908U);

        WR1_PROG(REG_0094H, 0x0c00a880U);
        WR1_PROG(REG_0094H, 0xfffffffcU);
        WR1_PROG(REG_0094H, 0x2000b4e0U);
        WR1_PROG(REG_0094H, 0x07000d00U);

        r_rsip_func101(bswap_32big(0xbe281db0U), bswap_32big(0xe40611fcU), bswap_32big(0x3b865cd2U),
                       bswap_32big(0xd4708c95U));

        return RSIP_RET_PASS;
    }
}
