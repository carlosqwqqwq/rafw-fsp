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

rsip_ret_t r_rsip_p73r (const uint32_t InData_HashType[], const uint32_t InData_State[])
{
    uint32_t iLoop = 0U;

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
            WR1_PROG(REG_00F4H, 0x00001040U);

            r_rsip_func101(bswap_32big(0x6b457e7cU), bswap_32big(0x58b3b3a3U), bswap_32big(0x6825c570U),
                           bswap_32big(0x1c3980ebU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_00F4H, 0x00001050U);

            r_rsip_func101(bswap_32big(0x551a67c7U), bswap_32big(0x78791f66U), bswap_32big(0x219d36a8U),
                           bswap_32big(0x936e2d2cU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_00F4H, 0x00001080U);

            r_rsip_func101(bswap_32big(0xd5cb1f94U), bswap_32big(0x8335d3c9U), bswap_32big(0xc41d3deaU),
                           bswap_32big(0x4f86a75fU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_00F4H, 0x00001090U);

            r_rsip_func101(bswap_32big(0x184dfa00U), bswap_32big(0xddcdb61fU), bswap_32big(0x7b82f5a6U),
                           bswap_32big(0xb10569d5U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_00F4H, 0x000010a0U);

            r_rsip_func101(bswap_32big(0x9b7a1320U), bswap_32big(0x5e68428cU), bswap_32big(0x27b33081U),
                           bswap_32big(0x7b3b5e80U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_00F4H, 0x000010b0U);

            r_rsip_func101(bswap_32big(0x208a8fefU), bswap_32big(0x41f8454cU), bswap_32big(0xf8a54de2U),
                           bswap_32big(0xf414804bU));
        }

        WR1_PROG(REG_0014H, 0x00000040U);
        WR1_PROG(REG_0104H, InData_State[18]);
        WR1_PROG(REG_0014H, 0x00000040U);
        WR1_PROG(REG_0100H, InData_State[19]);

        for (iLoop = 0U; iLoop < 18U; iLoop++)
        {
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0110H, InData_State[iLoop]);
        }

        r_rsip_func101(bswap_32big(0xdace4d70U), bswap_32big(0xb24df8c9U), bswap_32big(0x40c2a197U),
                       bswap_32big(0x20127b32U));

        return RSIP_RET_PASS;
    }
}
