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

void r_rsip_func510 (const uint32_t ARG1[])
{
    WR1_PROG(REG_0094H, 0x00003427U);

    WR1_PROG(REG_0094H, 0x38000ca5U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xf02222efU),
                   bswap_32big(0x7d477b6dU),
                   bswap_32big(0xed67761eU),
                   bswap_32big(0x501dd4acU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0014H, 0x000003c5U);
        WR1_PROG(REG_00B0H, 0x00000401U);
        WAIT_STS(REG_0014H, 31, 1);
        WR2_ADDR(REG_002CH, &ARG1[0]);
        WR1_PROG(REG_00B0H, 0x00000402U);
        WAIT_STS(REG_0014H, 31, 1);
        WR2_ADDR(REG_002CH, &ARG1[2]);

        r_rsip_func101(bswap_32big(0x445adc37U), bswap_32big(0xe4679ad9U), bswap_32big(0x973eda66U),
                       bswap_32big(0x9f5c45a3U));
    }
    else
    {
        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x010a499aU);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000510U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x3ddd22c9U), bswap_32big(0x39c71859U), bswap_32big(0x1b2d196eU),
                       bswap_32big(0x9cb6d6d1U));
        r_rsip_func440(ARG1);

        r_rsip_func101(bswap_32big(0x7f99a92fU), bswap_32big(0x367338ddU), bswap_32big(0x2399458aU),
                       bswap_32big(0x7eb68f50U));
    }

    WR1_PROG(REG_0094H, 0x000034e1U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
