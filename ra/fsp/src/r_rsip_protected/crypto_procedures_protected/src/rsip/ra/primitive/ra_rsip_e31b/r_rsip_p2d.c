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

rsip_ret_t r_rsip_p2d (const uint32_t InData_KeyIndex[])
{
    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x002d0001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0094H, 0x0000b4a0U);
    WR1_PROG(REG_0094H, 0x00000007U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000002dU));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x812dfdb5U), bswap_32big(0xe4f8be9fU), bswap_32big(0x121bc5ebU), bswap_32big(0x7d8db4a1U));
    r_rsip_func441(InData_KeyIndex);

    r_rsip_func100(bswap_32big(0x71025661U), bswap_32big(0x8c26b43fU), bswap_32big(0x7655afa3U), bswap_32big(0x639838d0U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x6687a2b6U), bswap_32big(0x721ed667U), bswap_32big(0xb6508fe6U), bswap_32big(0xc97c0207U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_KEY_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x655fe447U), bswap_32big(0xafc3885fU), bswap_32big(0x3fa147d4U), bswap_32big(0x2783b99eU));
        WR1_PROG(REG_00B0H, 0x0000181eU);
        WR1_PROG(REG_0094H, 0x00000821U);
        WR1_PROG(REG_009CH, 0x80880001U);
        WR1_PROG(REG_0000H, 0x03430021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00D8H, 0x40000000U);

        WR1_PROG(REG_0094H, 0x0000b420U);
        WR1_PROG(REG_0094H, 0x0000001cU);
        WR1_PROG(REG_009CH, 0x00000100U);
        WR1_PROG(REG_009CH, 0x81880001U);
        WR1_PROG(REG_0000H, 0x02090021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_009CH, 0x00000000U);

        r_rsip_func102(bswap_32big(0x88a47d58U), bswap_32big(0xa634b9f8U), bswap_32big(0xbc985f9eU), bswap_32big(0x238fec29U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
