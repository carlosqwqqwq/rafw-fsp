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

rsip_ret_t r_rsip_pefr (const uint32_t InData_HashType[], const uint32_t InData_State[])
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

    WR1_PROG(REG_0070H, 0x00ef0001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_00F0H, 0x00000001U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010000U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_HashType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x3000a800U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_0094H, 0x00010020U);
    WR1_PROG(REG_0094H, 0x0000b400U);
    WR1_PROG(REG_0094H, 0x00000001U);
    WR1_PROG(REG_0094H, 0x00000080U);

    r_rsip_func100(bswap_32big(0xe6ea40e6U), bswap_32big(0xfd61e1d4U), bswap_32big(0x5ed3ff43U), bswap_32big(0xdbbb8b6eU));

    WR1_PROG(REG_0094H, 0x00007c00U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_00F4H, 0x00001050U);

        r_rsip_func101(bswap_32big(0x70105a72U), bswap_32big(0x967224ecU), bswap_32big(0x16c2d2e3U), bswap_32big(0x5fac795aU));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_00F4H, 0x000010a0U);

        r_rsip_func101(bswap_32big(0xecfdde45U), bswap_32big(0x42dc7a24U), bswap_32big(0x7ae3f19cU), bswap_32big(0x83d651e1U));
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

    r_rsip_func101(bswap_32big(0xdf232618U), bswap_32big(0xc9e0c7a5U), bswap_32big(0x2352703cU), bswap_32big(0x3d69adfaU));

    return RSIP_RET_PASS;
}
