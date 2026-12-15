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

void r_rsip_func273 (const uint32_t ARG1[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;
    uint32_t kLoop = 0U;

    r_rsip_func070(ARG1);

    WR1_PROG(REG_00A0H, 0x20010000U);

    WR1_PROG(REG_00B8H, 0x0000000aU);

    WR1_PROG(REG_00A4H, 0x04040010U);

    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B0H, 0x0000141eU);
    WR1_PROG(REG_0000H, 0x00c0001dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x001e000aU);
    WR1_PROG(REG_00B8H, 0x00140000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00690014U);
    WR1_PROG(REG_00B8H, 0x00190000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x001e0069U);
    WR1_PROG(REG_00B8H, 0x00190000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x006e0014U);
    WR1_PROG(REG_00B8H, 0x00190000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x001e006eU);
    WR1_PROG(REG_00B8H, 0x00190000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x2c347d10U), bswap_32big(0xa99c9b51U), bswap_32big(0xf1f129f1U), bswap_32big(0x6bff4ca3U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0xb3eed09dU), bswap_32big(0x56456b7cU), bswap_32big(0x37534ddfU), bswap_32big(0xbe2f3b34U));
    }
    else
    {
        r_rsip_func100(bswap_32big(0x5fc24fcbU), bswap_32big(0xc0ce8f59U), bswap_32big(0xb8466d6fU), bswap_32big(0x3e8b913bU));

        WR1_PROG(REG_00B4H, 0x001e0014U);
        WR1_PROG(REG_00B8H, 0x00190000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0019006eU);
        WR1_PROG(REG_00B8H, 0x000f000aU);

        WR1_PROG(REG_00A4H, 0x04040000U);
        WR1_PROG(REG_0008H, 0x00020000U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x005a000fU);
        WR1_PROG(REG_00B8H, 0x0014000aU);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00001423U);
        WR1_PROG(REG_0000H, 0x00c00021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x00230072U);
        WR1_PROG(REG_00B8H, 0x000f0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0014000fU);
        WR1_PROG(REG_00B8H, 0x000f000aU);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00140069U);
        WR1_PROG(REG_00B8H, 0x0032000aU);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B8H, 0x00000005U);

        WR1_PROG(REG_00A4H, 0x04040010U);

        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00230069U);
        WR1_PROG(REG_00B8H, 0x000a0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00370076U);
        WR1_PROG(REG_00B8H, 0x004b0005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0037007aU);
        WR1_PROG(REG_00B8H, 0x00500005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00001414U);
        WR1_PROG(REG_0000H, 0x00c0001dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x00140037U);
        WR1_PROG(REG_00B8H, 0x00550005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0023005fU);
        WR1_PROG(REG_00B8H, 0x00280000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00230005U);
        WR1_PROG(REG_00B8H, 0x002d0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00000415U);
        WR1_PROG(REG_0000H, 0x00c00009U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B0H, 0x0000041aU);
        WR1_PROG(REG_0000H, 0x00c00009U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        r_rsip_func071(ARG1);

        WR1_PROG(REG_00B4H, 0x00230019U);
        WR1_PROG(REG_00B8H, 0x005a0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0023001eU);
        WR1_PROG(REG_00B8H, 0x005f0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00230055U);
        WR1_PROG(REG_00B8H, 0x00640000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000046fU);
        WR1_PROG(REG_0000H, 0x00c00009U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x004b005aU);
        WR1_PROG(REG_00B8H, 0x00140000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x005a004bU);
        WR1_PROG(REG_00B8H, 0x00140000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x0050005fU);
        WR1_PROG(REG_00B8H, 0x00140000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x005f0050U);
        WR1_PROG(REG_00B8H, 0x00140000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0xdb662085U), bswap_32big(0x8cf5daf8U), bswap_32big(0x87c59d5eU), bswap_32big(0xa939c06aU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_00B4H, 0x00550064U);
            WR1_PROG(REG_00B8H, 0x00730005U);

            WR1_PROG(REG_00A4H, 0x04040013U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            r_rsip_func101(bswap_32big(0x5609c67cU), bswap_32big(0x133327a3U), bswap_32big(0x6a316586U), bswap_32big(0xbdb308e7U));
        }
        else
        {
            WR1_PROG(REG_00B4H, 0x00000064U);
            WR1_PROG(REG_00B8H, 0x0073002dU);

            WR1_PROG(REG_00A4H, 0x04040014U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            r_rsip_func101(bswap_32big(0x4b71a5e9U), bswap_32big(0x1475c833U), bswap_32big(0xa4e44ed1U), bswap_32big(0x8aa06921U));
        }

        WR1_PROG(REG_00B4H, 0x0023000fU);
        WR1_PROG(REG_00B8H, 0x00370000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00190019U);
        WR1_PROG(REG_00B8H, 0x00190000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x001e001eU);
        WR1_PROG(REG_00B8H, 0x001e0000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00230023U);
        WR1_PROG(REG_00B8H, 0x00230000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0094H, 0x00000800U);
        for (iLoop = 0U; iLoop < 2U; iLoop++)
        {
            WR1_PROG(REG_0094H, 0x000008a5U);

            WR1_PROG(REG_0094H, 0x38000c00U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            r_rsip_func100(bswap_32big(0x0eb419bfU), bswap_32big(0xbebb2911U), bswap_32big(0xb03e9573U), bswap_32big(0x216a6623U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_00B0H, 0x00000834U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000835U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x0000082fU);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000830U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0xbefd9e84U), bswap_32big(0xb2808e14U), bswap_32big(0x84f3a349U), bswap_32big(0x95a27414U));
            }
            else
            {
                WR1_PROG(REG_00B0H, 0x00000836U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000837U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000831U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000832U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0x0ab121d8U), bswap_32big(0x1375046bU), bswap_32big(0x24273ee6U), bswap_32big(0x778f0981U));
            }

            WR1_PROG(REG_0094H, 0x00000821U);

            for (jLoop = 0U; jLoop < 4U; jLoop++)
            {
                WR1_PROG(REG_0094H, 0x000034a1U);

                WR1_PROG(REG_0094H, 0x00026ca5U);

                WR1_PROG(REG_0094H, 0x00003865U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000010U);

                WR1_PROG(REG_0094H, 0x00003885U);

                WR1_PROG(REG_0094H, 0x00000842U);

                for (kLoop = 0U; kLoop < 32U; kLoop++)
                {
                    WR1_PROG(REG_0094H, 0x000008a5U);

                    WR1_PROG(REG_0094H, 0x01816ca3U);
                    WR1_PROG(REG_0094H, 0x01816ca4U);
                    WR1_PROG(REG_0094H, 0x00016c63U);
                    WR1_PROG(REG_0094H, 0x00016c84U);

                    WR1_PROG(REG_00B0H, 0x00001414U);
                    WR1_PROG(REG_0000H, 0x00c0001dU);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);
                    WR1_PROG(REG_0014H, 0x000000a5U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

                    WR1_PROG(REG_00B4H, 0x00140019U);
                    WR1_PROG(REG_00B8H, 0x000f0000U);

                    WR1_PROG(REG_00A4H, 0x0404000aU);
                    WR1_PROG(REG_00A0H, 0x20010001U);
                    WAIT_STS(REG_00A8H, 0, 1);
                    WR1_PROG(REG_00ACH, 0x00000001U);

                    WR1_PROG(REG_0040H, 0x00a10000U);

                    WR1_PROG(REG_00B4H, 0x00140023U);
                    WR1_PROG(REG_00B8H, 0x000f0000U);

                    WR1_PROG(REG_00A4H, 0x0404000aU);
                    WR1_PROG(REG_00A0H, 0x20010001U);
                    WAIT_STS(REG_00A8H, 0, 1);
                    WR1_PROG(REG_00ACH, 0x00000001U);

                    WR1_PROG(REG_0040H, 0x00a10000U);

                    r_rsip_func100(bswap_32big(0xf9b0480eU), bswap_32big(0x894f1c50U), bswap_32big(0x66adea6bU), bswap_32big(0x51c9b2d5U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_00B4H, 0x00000023U);
                        WR1_PROG(REG_00B8H, 0x0023002dU);

                        WR1_PROG(REG_00A4H, 0x04040014U);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);
                        WR1_PROG(REG_0040H, 0x00000d00U);

                        r_rsip_func101(bswap_32big(0xacf296dfU), bswap_32big(0xb6c5b47cU), bswap_32big(0x71f4df2aU), bswap_32big(0x9c1cb62aU));
                    }
                    else
                    {
                        r_rsip_func101(bswap_32big(0x94980300U), bswap_32big(0x8179a85dU), bswap_32big(0xe79488f2U), bswap_32big(0x5774f8b8U));
                    }

                    WR1_PROG(REG_0094H, 0x38000ca5U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00A70000U);

                    r_rsip_func100(bswap_32big(0x084876f6U), bswap_32big(0x7dedfbfeU), bswap_32big(0x7fe4a940U), bswap_32big(0x07636f90U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func100(bswap_32big(0x06803e85U), bswap_32big(0x0f6643a2U), bswap_32big(0x60865482U), bswap_32big(0xe5e04667U));

                        WR1_PROG(REG_00B0H, 0x00001414U);
                        WR1_PROG(REG_0000H, 0x00c00021U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x00007c05U);
                        WR1_PROG(REG_0040H, 0x00600000U);

                        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                        {
                            WR1_PROG(REG_00B4H, 0x0014004bU);
                            WR1_PROG(REG_00B8H, 0x003c0000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140050U);
                            WR1_PROG(REG_00B8H, 0x00410000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140055U);
                            WR1_PROG(REG_00B8H, 0x00460000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0xbeb3ba13U), bswap_32big(0x5201448dU), bswap_32big(0x54b0583eU), bswap_32big(0x84fb00acU));
                        }
                        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
                        {
                            WR1_PROG(REG_00B4H, 0x0014005aU);
                            WR1_PROG(REG_00B8H, 0x003c0000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x0014005fU);
                            WR1_PROG(REG_00B8H, 0x00410000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140064U);
                            WR1_PROG(REG_00B8H, 0x00460000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0xf7b59fe0U), bswap_32big(0xb632d509U), bswap_32big(0xa6cc3f0bU), bswap_32big(0x895eddb5U));
                        }
                        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000003U)
                        {
                            WR1_PROG(REG_00B4H, 0x00140069U);
                            WR1_PROG(REG_00B8H, 0x003c0000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x0014006eU);
                            WR1_PROG(REG_00B8H, 0x00410000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140073U);
                            WR1_PROG(REG_00B8H, 0x00460000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0xc9ed7a8cU), bswap_32big(0x7c97e4ecU), bswap_32big(0x1674e191U), bswap_32big(0xb2bff0e3U));
                        }

                        WR1_PROG(REG_00B0H, 0x00001414U);
                        WR1_PROG(REG_0000H, 0x00c0001dU);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0014H, 0x000000a5U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

                        WR1_PROG(REG_00B4H, 0x00140019U);
                        WR1_PROG(REG_00B8H, 0x000f0000U);

                        WR1_PROG(REG_00A4H, 0x0404000aU);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);

                        WR1_PROG(REG_0040H, 0x00a10000U);

                        WR1_PROG(REG_00B4H, 0x00140023U);
                        WR1_PROG(REG_00B8H, 0x000f0000U);

                        WR1_PROG(REG_00A4H, 0x0404000aU);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);

                        WR1_PROG(REG_0040H, 0x00a10000U);

                        r_rsip_func100(bswap_32big(0xcaa1c760U), bswap_32big(0x179dfb30U), bswap_32big(0x1c37d227U), bswap_32big(0x5864c611U));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_00B4H, 0x0014003cU);
                            WR1_PROG(REG_00B8H, 0x000f0000U);

                            WR1_PROG(REG_00A4H, 0x0404000aU);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_0040H, 0x00a10000U);

                            WR1_PROG(REG_00B4H, 0x00140046U);
                            WR1_PROG(REG_00B8H, 0x000f0000U);

                            WR1_PROG(REG_00A4H, 0x0404000aU);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_0040H, 0x00a10000U);

                            r_rsip_func100(bswap_32big(0x0e5157cfU), bswap_32big(0x931d92e8U), bswap_32big(0xb71b7d83U), bswap_32big(0x8f653493U));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_00B4H, 0x003c0019U);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x0019003cU);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x0041001eU);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x001e0041U);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x00460023U);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x00230046U);
                                WR1_PROG(REG_00B8H, 0x000f0000U);

                                WR1_PROG(REG_00A4H, 0x0404000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                r_rsip_func100(bswap_32big(0xdda57af6U), bswap_32big(0x4b719ca4U), bswap_32big(0xffe9a2a9U), bswap_32big(0xbdb0bca4U));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_00B4H, 0x00460023U);
                                    WR1_PROG(REG_00B8H, 0x00230005U);

                                    WR1_PROG(REG_00A4H, 0x04040013U);
                                    WR1_PROG(REG_00A0H, 0x20010001U);
                                    WAIT_STS(REG_00A8H, 0, 1);
                                    WR1_PROG(REG_00ACH, 0x00000001U);
                                    WR1_PROG(REG_0040H, 0x00000d00U);

                                    r_rsip_func101(bswap_32big(0x3f011b4dU), bswap_32big(0x862d0032U), bswap_32big(0x57597eaeU), bswap_32big(0xcd0cc93eU));
                                }
                                else
                                {
                                    WR1_PROG(REG_00B4H, 0x00000023U);
                                    WR1_PROG(REG_00B8H, 0x0023002dU);

                                    WR1_PROG(REG_00A4H, 0x04040014U);
                                    WR1_PROG(REG_00A0H, 0x20010001U);
                                    WAIT_STS(REG_00A8H, 0, 1);
                                    WR1_PROG(REG_00ACH, 0x00000001U);
                                    WR1_PROG(REG_0040H, 0x00000d00U);

                                    r_rsip_func101(bswap_32big(0xaf2ec1f1U), bswap_32big(0x5c214da9U), bswap_32big(0xf5db1925U), bswap_32big(0x87888d7cU));
                                }
                            }
                            else
                            {
                                r_rsip_func101(bswap_32big(0x32e1a446U), bswap_32big(0x4174d1eeU), bswap_32big(0x8380fcdeU), bswap_32big(0x116e697cU));
                            }
                        }
                        else
                        {
                            WR1_PROG(REG_00B0H, 0x00001414U);
                            WR1_PROG(REG_0000H, 0x00c00021U);
                            WAIT_STS(REG_0004H, 30, 0);
                            WR1_PROG(REG_0040H, 0x00001800U);

                            WR1_PROG(REG_00B4H, 0x0014003cU);
                            WR1_PROG(REG_00B8H, 0x00190000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140041U);
                            WR1_PROG(REG_00B8H, 0x001e0000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x00140046U);
                            WR1_PROG(REG_00B8H, 0x00230000U);

                            WR1_PROG(REG_00A4H, 0x04040009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0x9820b206U), bswap_32big(0x84d3dfe0U), bswap_32big(0x714407c9U), bswap_32big(0xc1297214U));
                        }
                    }
                    else
                    {
                        r_rsip_func101(bswap_32big(0xa578a7e6U), bswap_32big(0xfe120c5eU), bswap_32big(0x11cb8145U), bswap_32big(0x980d8902U));
                    }

                    WR1_PROG(REG_0094H, 0x00002c40U);
                    r_rsip_func101(bswap_32big(0xf7a143e7U), bswap_32big(0x2ccff15fU), bswap_32big(0xe0075fe1U), bswap_32big(0xef91575cU));
                }

                WR1_PROG(REG_0094H, 0x38008840U);
                WR1_PROG(REG_0094H, 0x00000020U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x00002c20U);

                r_rsip_func101(bswap_32big(0xddda8d60U), bswap_32big(0xf8d96669U), bswap_32big(0xdfd28e04U), bswap_32big(0x7862d333U));
            }

            WR1_PROG(REG_0094H, 0x38008820U);
            WR1_PROG(REG_0094H, 0x00000004U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x00002c00U);

            r_rsip_func101(bswap_32big(0x887aed39U), bswap_32big(0x42b84669U), bswap_32big(0x33da8a83U), bswap_32big(0x8b4ba25dU));
        }

        WR1_PROG(REG_0094H, 0x38008800U);
        WR1_PROG(REG_0094H, 0x00000002U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0040H, 0x00402000U);

        WR1_PROG(REG_00B0H, 0x00001414U);
        WR1_PROG(REG_0000H, 0x00c00021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x0014000aU);
        WR1_PROG(REG_00B8H, 0x00690000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00001414U);
        WR1_PROG(REG_0000H, 0x00c0001dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x00140023U);
        WR1_PROG(REG_00B8H, 0x002d0000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0xa67ed74fU), bswap_32big(0xbd9615f3U), bswap_32big(0x84b0631dU), bswap_32big(0xe098a530U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x00000800U);

            r_rsip_func101(bswap_32big(0x35e2a2eaU), bswap_32big(0x85c98577U), bswap_32big(0x22bc3258U), bswap_32big(0x0c2f70bdU));
        }
        else
        {
            r_rsip_func100(bswap_32big(0x078202e4U), bswap_32big(0x81084418U), bswap_32big(0x44bfea52U), bswap_32big(0x9587a7b8U));

            WR1_PROG(REG_00B4H, 0x00140023U);
            WR1_PROG(REG_00B8H, 0x00280005U);

            WR1_PROG(REG_00A4H, 0x04040002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B0H, 0x00001414U);
            WR1_PROG(REG_0000H, 0x00c0001dU);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0014H, 0x000000a5U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

            WR1_PROG(REG_00B4H, 0x00140005U);
            WR1_PROG(REG_00B8H, 0x000f0000U);

            WR1_PROG(REG_00A4H, 0x0404000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x000f0028U);
            WR1_PROG(REG_00B8H, 0x00140005U);

            WR1_PROG(REG_00A4H, 0x04040000U);
            WR1_PROG(REG_0008H, 0x00020000U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            WR1_PROG(REG_00B4H, 0x00140019U);
            WR1_PROG(REG_00B8H, 0x00280005U);

            WR1_PROG(REG_00A4H, 0x04040002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x00690028U);
            WR1_PROG(REG_00B8H, 0x00190000U);

            WR1_PROG(REG_00A4H, 0x0404000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0040H, 0x00210000U);

            WR1_PROG(REG_00B4H, 0x00280069U);
            WR1_PROG(REG_00B8H, 0x00190000U);

            WR1_PROG(REG_00A4H, 0x0404000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0040H, 0x00210000U);

            r_rsip_func100(bswap_32big(0x9decc21cU), bswap_32big(0x020e134fU), bswap_32big(0xa576f54eU), bswap_32big(0x5881c302U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0094H, 0x00000800U);

                r_rsip_func101(bswap_32big(0x0807b878U), bswap_32big(0x5fb96008U), bswap_32big(0x09cce030U), bswap_32big(0xf74e6f6bU));
            }
            else
            {
                WR1_PROG(REG_0094H, 0x0000b400U);
                WR1_PROG(REG_0094H, 0x2303f128U);

                r_rsip_func101(bswap_32big(0x11509ccaU), bswap_32big(0xf079640eU), bswap_32big(0xb1a2795aU), bswap_32big(0xf756b7a4U));
            }
        }
    }

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x2303f128U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
