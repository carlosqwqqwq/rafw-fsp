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

void r_rsip_func229 (const uint32_t ARG1[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;
    uint32_t kLoop = 0U;

    r_rsip_func227(ARG1);

    WR1_PROG(REG_00A0H, 0x20010000U);

    WR1_PROG(REG_00B8H, 0x0000000eU);

    WR1_PROG(REG_00A4H, 0x06060010U);

    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B0H, 0x0000942aU);
    WR1_PROG(REG_0000H, 0x00c0002dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x002a000eU);
    WR1_PROG(REG_00B8H, 0x001c0000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x0093001cU);
    WR1_PROG(REG_00B8H, 0x00230000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x002a0093U);
    WR1_PROG(REG_00B8H, 0x00230000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x009a001cU);
    WR1_PROG(REG_00B8H, 0x00230000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    WR1_PROG(REG_00B4H, 0x002a009aU);
    WR1_PROG(REG_00B8H, 0x00230000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x748ed25bU), bswap_32big(0x7db96ad7U), bswap_32big(0xe09cc327U), bswap_32big(0x8fa5a2feU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0xd3714f1dU), bswap_32big(0xb772ab39U), bswap_32big(0x167efd02U), bswap_32big(0xbbd33d63U));
    }
    else
    {
        r_rsip_func100(bswap_32big(0x6089d23aU), bswap_32big(0x63afd670U), bswap_32big(0xaff3ecc0U), bswap_32big(0xd50efdc1U));

        WR1_PROG(REG_00B4H, 0x002a001cU);
        WR1_PROG(REG_00B8H, 0x00230000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0023009aU);
        WR1_PROG(REG_00B8H, 0x0015000eU);

        WR1_PROG(REG_00A4H, 0x06060000U);
        WR1_PROG(REG_0008H, 0x00020000U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x007e0015U);
        WR1_PROG(REG_00B8H, 0x001c000eU);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00009431U);
        WR1_PROG(REG_0000H, 0x00c00031U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x003100a1U);
        WR1_PROG(REG_00B8H, 0x00150000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x001c0015U);
        WR1_PROG(REG_00B8H, 0x0015000eU);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x001c0093U);
        WR1_PROG(REG_00B8H, 0x0046000eU);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B8H, 0x00000007U);

        WR1_PROG(REG_00A4H, 0x06060010U);

        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00310093U);
        WR1_PROG(REG_00B8H, 0x000e0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x004d00a7U);
        WR1_PROG(REG_00B8H, 0x00690007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x004d00adU);
        WR1_PROG(REG_00B8H, 0x00700007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000941cU);
        WR1_PROG(REG_0000H, 0x00c0002dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x001c004dU);
        WR1_PROG(REG_00B8H, 0x00770007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00310085U);
        WR1_PROG(REG_00B8H, 0x00380000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00310007U);
        WR1_PROG(REG_00B8H, 0x003f0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000041dU);
        WR1_PROG(REG_0000H, 0x00c00009U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B0H, 0x00000424U);
        WR1_PROG(REG_0000H, 0x00c00009U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        r_rsip_func228(ARG1);

        WR1_PROG(REG_00B4H, 0x00310023U);
        WR1_PROG(REG_00B8H, 0x007e0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0031002aU);
        WR1_PROG(REG_00B8H, 0x00850000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00310077U);
        WR1_PROG(REG_00B8H, 0x008c0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0069007eU);
        WR1_PROG(REG_00B8H, 0x001c0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x007e0069U);
        WR1_PROG(REG_00B8H, 0x001c0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x00700085U);
        WR1_PROG(REG_00B8H, 0x001c0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        WR1_PROG(REG_00B4H, 0x00850070U);
        WR1_PROG(REG_00B8H, 0x001c0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0x475546d5U), bswap_32big(0xcd7f447dU), bswap_32big(0x6b7bff49U), bswap_32big(0x84d43603U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_00B4H, 0x0077008cU);
            WR1_PROG(REG_00B8H, 0x00a10007U);

            WR1_PROG(REG_00A4H, 0x06060013U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            r_rsip_func101(bswap_32big(0x8a03589cU), bswap_32big(0xfac57a4dU), bswap_32big(0x801fb7eeU), bswap_32big(0xe32c1233U));
        }
        else
        {
            WR1_PROG(REG_00B4H, 0x0000008cU);
            WR1_PROG(REG_00B8H, 0x00a1003fU);

            WR1_PROG(REG_00A4H, 0x06060014U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            r_rsip_func101(bswap_32big(0xa00efb44U), bswap_32big(0xdadd2ddfU), bswap_32big(0xded16ebcU), bswap_32big(0x52869e90U));
        }

        WR1_PROG(REG_00B4H, 0x00310015U);
        WR1_PROG(REG_00B8H, 0x004d0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00230023U);
        WR1_PROG(REG_00B8H, 0x00230000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x002a002aU);
        WR1_PROG(REG_00B8H, 0x002a0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00310031U);
        WR1_PROG(REG_00B8H, 0x00310000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0094H, 0x00000800U);
        for (iLoop = 0U; iLoop < 3U; iLoop++)
        {
            r_rsip_func100(bswap_32big(0xcdf5a713U), bswap_32big(0x398667a6U), bswap_32big(0x1ad93e1fU), bswap_32big(0x771725bcU));
            WR1_PROG(REG_0094H, 0x000008a5U);

            WR1_PROG(REG_0094H, 0x00007c00U);
            WR1_PROG(REG_0040H, 0x00600000U);

            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
            {
                WR1_PROG(REG_00B0H, 0x00000848U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000849U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000841U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000842U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0x91b9b634U), bswap_32big(0x275f637fU), bswap_32big(0x51b5e6f7U), bswap_32big(0x46b84dffU));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
            {
                WR1_PROG(REG_00B0H, 0x0000084aU);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x0000084bU);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000843U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000844U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0xece36dfeU), bswap_32big(0x6fe8f304U), bswap_32big(0x8d1e0be5U), bswap_32big(0xdcbc4258U));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
            {
                WR1_PROG(REG_00B0H, 0x0000084cU);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x0000084dU);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000845U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4a0U);
                WR1_PROG(REG_0094H, 0x00000008U);

                WR1_PROG(REG_00B0H, 0x00000846U);
                WR1_PROG(REG_009CH, 0x80820005U);
                WR1_PROG(REG_0000H, 0x03430009U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                r_rsip_func101(bswap_32big(0x109b247dU), bswap_32big(0x403eeec4U), bswap_32big(0x704fee9cU), bswap_32big(0x16cdea28U));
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

                    WR1_PROG(REG_00B0H, 0x0000941cU);
                    WR1_PROG(REG_0000H, 0x00c0002dU);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);
                    WR1_PROG(REG_0014H, 0x000000a5U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

                    WR1_PROG(REG_00B4H, 0x001c0023U);
                    WR1_PROG(REG_00B8H, 0x00150000U);

                    WR1_PROG(REG_00A4H, 0x0606000aU);
                    WR1_PROG(REG_00A0H, 0x20010001U);
                    WAIT_STS(REG_00A8H, 0, 1);
                    WR1_PROG(REG_00ACH, 0x00000001U);

                    WR1_PROG(REG_0040H, 0x00a10000U);

                    WR1_PROG(REG_00B4H, 0x001c0031U);
                    WR1_PROG(REG_00B8H, 0x00150000U);

                    WR1_PROG(REG_00A4H, 0x0606000aU);
                    WR1_PROG(REG_00A0H, 0x20010001U);
                    WAIT_STS(REG_00A8H, 0, 1);
                    WR1_PROG(REG_00ACH, 0x00000001U);

                    WR1_PROG(REG_0040H, 0x00a10000U);

                    r_rsip_func100(bswap_32big(0xdde601faU), bswap_32big(0xef14ea5eU), bswap_32big(0xc66ab1a8U), bswap_32big(0x7452d305U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_00B4H, 0x00000031U);
                        WR1_PROG(REG_00B8H, 0x0031003fU);

                        WR1_PROG(REG_00A4H, 0x06060014U);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);
                        WR1_PROG(REG_0040H, 0x00000d00U);

                        r_rsip_func101(bswap_32big(0x238f6401U), bswap_32big(0xa40808dfU), bswap_32big(0xcca3590cU), bswap_32big(0x5f7965d3U));
                    }
                    else
                    {
                        r_rsip_func101(bswap_32big(0x00b2de47U), bswap_32big(0xfed0bb3cU), bswap_32big(0x794defccU), bswap_32big(0x7a7192bcU));
                    }

                    WR1_PROG(REG_0094H, 0x38000ca5U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00A70000U);

                    r_rsip_func100(bswap_32big(0xfe707074U), bswap_32big(0x013b6456U), bswap_32big(0x3db7c36bU), bswap_32big(0x28b1c1f0U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func100(bswap_32big(0x8cc3c532U), bswap_32big(0x224ff9b2U), bswap_32big(0x7442ef43U), bswap_32big(0xc29dfee2U));

                        WR1_PROG(REG_00B0H, 0x0000941cU);
                        WR1_PROG(REG_0000H, 0x00c00031U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x00007c05U);
                        WR1_PROG(REG_0040H, 0x00600000U);

                        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                        {
                            WR1_PROG(REG_00B4H, 0x001c0069U);
                            WR1_PROG(REG_00B8H, 0x00540000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c0070U);
                            WR1_PROG(REG_00B8H, 0x005b0000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c0077U);
                            WR1_PROG(REG_00B8H, 0x00620000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0x886990faU), bswap_32big(0xb693155fU), bswap_32big(0x0535ab85U), bswap_32big(0x4d5e0df7U));
                        }
                        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
                        {
                            WR1_PROG(REG_00B4H, 0x001c007eU);
                            WR1_PROG(REG_00B8H, 0x00540000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c0085U);
                            WR1_PROG(REG_00B8H, 0x005b0000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c008cU);
                            WR1_PROG(REG_00B8H, 0x00620000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0x17f3d4a4U), bswap_32big(0x961e1416U), bswap_32big(0x1b12c3eeU), bswap_32big(0xa70653e1U));
                        }
                        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000003U)
                        {
                            WR1_PROG(REG_00B4H, 0x001c0093U);
                            WR1_PROG(REG_00B8H, 0x00540000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c009aU);
                            WR1_PROG(REG_00B8H, 0x005b0000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c00a1U);
                            WR1_PROG(REG_00B8H, 0x00620000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0x82d01489U), bswap_32big(0x4c9b38b0U), bswap_32big(0xb6cb00b5U), bswap_32big(0x34dea2c3U));
                        }

                        WR1_PROG(REG_00B0H, 0x0000941cU);
                        WR1_PROG(REG_0000H, 0x00c0002dU);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0014H, 0x000000a5U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

                        WR1_PROG(REG_00B4H, 0x001c0023U);
                        WR1_PROG(REG_00B8H, 0x00150000U);

                        WR1_PROG(REG_00A4H, 0x0606000aU);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);

                        WR1_PROG(REG_0040H, 0x00a10000U);

                        WR1_PROG(REG_00B4H, 0x001c0031U);
                        WR1_PROG(REG_00B8H, 0x00150000U);

                        WR1_PROG(REG_00A4H, 0x0606000aU);
                        WR1_PROG(REG_00A0H, 0x20010001U);
                        WAIT_STS(REG_00A8H, 0, 1);
                        WR1_PROG(REG_00ACH, 0x00000001U);

                        WR1_PROG(REG_0040H, 0x00a10000U);

                        r_rsip_func100(bswap_32big(0xf1aae61aU), bswap_32big(0x413f80b9U), bswap_32big(0xe3e02fafU), bswap_32big(0x0f5f4aedU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_00B4H, 0x001c0054U);
                            WR1_PROG(REG_00B8H, 0x00150000U);

                            WR1_PROG(REG_00A4H, 0x0606000aU);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_0040H, 0x00a10000U);

                            WR1_PROG(REG_00B4H, 0x001c0062U);
                            WR1_PROG(REG_00B8H, 0x00150000U);

                            WR1_PROG(REG_00A4H, 0x0606000aU);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_0040H, 0x00a10000U);

                            r_rsip_func100(bswap_32big(0xee0f5f5fU), bswap_32big(0x450dd1e6U), bswap_32big(0x7e2e68bfU), bswap_32big(0xc5d0bc7eU));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_00B4H, 0x00540023U);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x00230054U);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x005b002aU);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x002a005bU);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x00620031U);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                WR1_PROG(REG_00B4H, 0x00310062U);
                                WR1_PROG(REG_00B8H, 0x00150000U);

                                WR1_PROG(REG_00A4H, 0x0606000aU);
                                WR1_PROG(REG_00A0H, 0x20010001U);
                                WAIT_STS(REG_00A8H, 0, 1);
                                WR1_PROG(REG_00ACH, 0x00000001U);

                                WR1_PROG(REG_0040H, 0x00210000U);

                                r_rsip_func100(bswap_32big(0x1bc78f67U), bswap_32big(0x00bbf289U), bswap_32big(0x14a2966aU), bswap_32big(0xa19e501cU));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_00B4H, 0x00620031U);
                                    WR1_PROG(REG_00B8H, 0x00310007U);

                                    WR1_PROG(REG_00A4H, 0x06060013U);
                                    WR1_PROG(REG_00A0H, 0x20010001U);
                                    WAIT_STS(REG_00A8H, 0, 1);
                                    WR1_PROG(REG_00ACH, 0x00000001U);
                                    WR1_PROG(REG_0040H, 0x00000d00U);

                                    r_rsip_func101(bswap_32big(0xf72e1df1U), bswap_32big(0xddb613edU), bswap_32big(0x020aebe4U), bswap_32big(0xa67e4412U));
                                }
                                else
                                {
                                    WR1_PROG(REG_00B4H, 0x00000031U);
                                    WR1_PROG(REG_00B8H, 0x0031003fU);

                                    WR1_PROG(REG_00A4H, 0x06060014U);
                                    WR1_PROG(REG_00A0H, 0x20010001U);
                                    WAIT_STS(REG_00A8H, 0, 1);
                                    WR1_PROG(REG_00ACH, 0x00000001U);
                                    WR1_PROG(REG_0040H, 0x00000d00U);

                                    r_rsip_func101(bswap_32big(0xa003c754U), bswap_32big(0x74bcf73eU), bswap_32big(0xba5ef9bfU), bswap_32big(0xba02192bU));
                                }
                            }
                            else
                            {
                                r_rsip_func101(bswap_32big(0x224a9988U), bswap_32big(0xa60488eaU), bswap_32big(0x709f6a7aU), bswap_32big(0xf6a7f924U));
                            }
                        }
                        else
                        {
                            WR1_PROG(REG_00B0H, 0x0000941cU);
                            WR1_PROG(REG_0000H, 0x00c00031U);
                            WAIT_STS(REG_0004H, 30, 0);
                            WR1_PROG(REG_0040H, 0x00001800U);

                            WR1_PROG(REG_00B4H, 0x001c0054U);
                            WR1_PROG(REG_00B8H, 0x00230000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c005bU);
                            WR1_PROG(REG_00B8H, 0x002a0000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            WR1_PROG(REG_00B4H, 0x001c0062U);
                            WR1_PROG(REG_00B8H, 0x00310000U);

                            WR1_PROG(REG_00A4H, 0x06060009U);
                            WR1_PROG(REG_00A0H, 0x20010001U);
                            WAIT_STS(REG_00A8H, 0, 1);
                            WR1_PROG(REG_00ACH, 0x00000001U);

                            r_rsip_func101(bswap_32big(0xd3dc6b6bU), bswap_32big(0xf8a02ee2U), bswap_32big(0xff55514bU), bswap_32big(0x74e569c7U));
                        }
                    }
                    else
                    {
                        r_rsip_func101(bswap_32big(0xc77b8108U), bswap_32big(0x71971236U), bswap_32big(0xbc533f3fU), bswap_32big(0xc1e00d77U));
                    }

                    WR1_PROG(REG_0094H, 0x00002c40U);
                    r_rsip_func101(bswap_32big(0xa5336e9dU), bswap_32big(0x9ca0b3ecU), bswap_32big(0xc49867b9U), bswap_32big(0x243f8cceU));
                }

                WR1_PROG(REG_0094H, 0x38008840U);
                WR1_PROG(REG_0094H, 0x00000020U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x00002c20U);

                r_rsip_func101(bswap_32big(0xb499aabfU), bswap_32big(0xd11ce4f7U), bswap_32big(0xbca7dbb5U), bswap_32big(0x25f1d8e5U));
            }

            WR1_PROG(REG_0094H, 0x38008820U);
            WR1_PROG(REG_0094H, 0x00000004U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x00002c00U);

            r_rsip_func101(bswap_32big(0x177715dcU), bswap_32big(0x383f5026U), bswap_32big(0x3ee5ad0aU), bswap_32big(0x2f39b6a1U));
        }

        WR1_PROG(REG_0094H, 0x38008800U);
        WR1_PROG(REG_0094H, 0x00000003U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0040H, 0x00402000U);

        WR1_PROG(REG_00B0H, 0x0000941cU);
        WR1_PROG(REG_0000H, 0x00c00031U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x001c000eU);
        WR1_PROG(REG_00B8H, 0x00930000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000941cU);
        WR1_PROG(REG_0000H, 0x00c0002dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x001c0031U);
        WR1_PROG(REG_00B8H, 0x003f0000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0xa6777e67U), bswap_32big(0xbad35a4bU), bswap_32big(0x91a24efbU), bswap_32big(0x6acaae34U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x00000800U);

            r_rsip_func101(bswap_32big(0xc7fd9fc3U), bswap_32big(0x0b4fc402U), bswap_32big(0xddf801c5U), bswap_32big(0xe6cc8d83U));
        }
        else
        {
            r_rsip_func100(bswap_32big(0xa728671eU), bswap_32big(0x79331803U), bswap_32big(0x4a09b4b2U), bswap_32big(0x251b346bU));

            WR1_PROG(REG_00B4H, 0x001c0031U);
            WR1_PROG(REG_00B8H, 0x00380007U);

            WR1_PROG(REG_00A4H, 0x06060002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B0H, 0x0000941cU);
            WR1_PROG(REG_0000H, 0x00c0002dU);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0014H, 0x000000a5U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

            WR1_PROG(REG_00B4H, 0x001c0007U);
            WR1_PROG(REG_00B8H, 0x00150000U);

            WR1_PROG(REG_00A4H, 0x0606000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x00150038U);
            WR1_PROG(REG_00B8H, 0x001c0007U);

            WR1_PROG(REG_00A4H, 0x06060000U);
            WR1_PROG(REG_0008H, 0x00020000U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            WR1_PROG(REG_00B4H, 0x001c0023U);
            WR1_PROG(REG_00B8H, 0x00380007U);

            WR1_PROG(REG_00A4H, 0x06060002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x00930038U);
            WR1_PROG(REG_00B8H, 0x00230000U);

            WR1_PROG(REG_00A4H, 0x0606000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0040H, 0x00210000U);

            WR1_PROG(REG_00B4H, 0x00380093U);
            WR1_PROG(REG_00B8H, 0x00230000U);

            WR1_PROG(REG_00A4H, 0x0606000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0040H, 0x00210000U);

            r_rsip_func100(bswap_32big(0x3480c548U), bswap_32big(0x548f55aaU), bswap_32big(0x2a4c2488U), bswap_32big(0xd4bda2a4U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0094H, 0x00000800U);

                r_rsip_func101(bswap_32big(0x25a754e6U), bswap_32big(0xe16b2e73U), bswap_32big(0x69dbd98aU), bswap_32big(0x152b7420U));
            }
            else
            {
                WR1_PROG(REG_0094H, 0x0000b400U);
                WR1_PROG(REG_0094H, 0x0750fa8dU);

                r_rsip_func101(bswap_32big(0x2053945eU), bswap_32big(0x67ca3c27U), bswap_32big(0xb09e6bc7U), bswap_32big(0x5e400936U));
            }
        }
    }

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x0750fa8dU);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
