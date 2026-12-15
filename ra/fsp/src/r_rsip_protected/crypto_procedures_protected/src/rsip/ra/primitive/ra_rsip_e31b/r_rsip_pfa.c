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

rsip_ret_t r_rsip_pfa (void)
{
    if (RD1_MASK(REG_0068H, 0x00000016U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00fa0001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    r_rsip_func100(bswap_32big(0xbe752176U), bswap_32big(0x3c47aaa6U), bswap_32big(0x6ca9f3c6U), bswap_32big(0x66024fa3U));
    WR1_PROG(REG_003CH, 0x00000020U);

    r_rsip_func102(bswap_32big(0x8e84d458U), bswap_32big(0x4e664f43U), bswap_32big(0xee0b87f9U), bswap_32big(0x3efd4658U));
    WR1_PROG(REG_0068H, 0x00000040U);
    WAIT_STS(REG_0020H, 12, 0);

    return RSIP_RET_PASS;
}
