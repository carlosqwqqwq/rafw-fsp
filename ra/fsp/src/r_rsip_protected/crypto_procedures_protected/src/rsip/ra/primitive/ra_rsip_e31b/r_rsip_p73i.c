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

rsip_ret_t r_rsip_p73i (const uint32_t InData_HashType[], const uint32_t InData_MsgLen[])
{
    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00730002U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_00F0H, 0x00000001U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010000U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_HashType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x38000c00U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xe9bdc5e0U),
                   bswap_32big(0x14c1f916U),
                   bswap_32big(0x26d57effU),
                   bswap_32big(0x6d4d1341U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x8517993bU), bswap_32big(0xe1941450U), bswap_32big(0xc4c8d1a6U),
                       bswap_32big(0xe394e315U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0xb4aa5a59U), bswap_32big(0x41d41543U), bswap_32big(0x881dbe68U),
                       bswap_32big(0x0868d694U));
        WR1_PROG(REG_0094H, 0x3420a800U);
        WR1_PROG(REG_0094H, 0x00000007U);
        WR1_PROG(REG_0094H, 0x2000b400U);
        WR1_PROG(REG_0094H, 0x00000006U);

        WR1_PROG(REG_0094H, 0x00007c00U);
        WR1_PROG(REG_0040H, 0x00600000U);

        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_00F4H, 0x00000040U);

            r_rsip_func101(bswap_32big(0x2dcf3134U), bswap_32big(0x6658a2d4U), bswap_32big(0x4cb37985U),
                           bswap_32big(0x0039a228U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_00F4H, 0x00000050U);

            r_rsip_func101(bswap_32big(0xddf2d504U), bswap_32big(0x0f8d720dU), bswap_32big(0x8b71b66dU),
                           bswap_32big(0x991e8080U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_00F4H, 0x00000080U);

            r_rsip_func101(bswap_32big(0x8325abe2U), bswap_32big(0x1668fc69U), bswap_32big(0xd548ebeeU),
                           bswap_32big(0x1a59bd9fU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_00F4H, 0x00000090U);

            r_rsip_func101(bswap_32big(0x36455f6eU), bswap_32big(0xfd73041aU), bswap_32big(0xd7bf722cU),
                           bswap_32big(0xee75a2baU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_00F4H, 0x000000a0U);

            r_rsip_func101(bswap_32big(0x59224dc1U), bswap_32big(0x5a016383U), bswap_32big(0x3ffbb496U),
                           bswap_32big(0x5c29b78eU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_00F4H, 0x000000b0U);

            r_rsip_func101(bswap_32big(0x4a995cf5U), bswap_32big(0xefecbeaeU), bswap_32big(0x619caedeU),
                           bswap_32big(0xc78b9a50U));
        }

        if ((InData_MsgLen[0] == 0) && (InData_MsgLen[1] == 0))
        {
            WR1_PROG(REG_00FCH, 0x00000100U);

            r_rsip_func101(bswap_32big(0xe91c755aU), bswap_32big(0x68ca2cf4U), bswap_32big(0x929c7d6cU),
                           bswap_32big(0x968c835eU));
        }
        else
        {
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0104H, InData_MsgLen[0]);
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0100H, InData_MsgLen[1]);

            r_rsip_func101(bswap_32big(0x50d9eb2aU), bswap_32big(0x12d12653U), bswap_32big(0xb339f515U),
                           bswap_32big(0x56c36763U));
        }

        return RSIP_RET_PASS;
    }
}
