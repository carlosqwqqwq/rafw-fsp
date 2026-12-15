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
#include "r_rsip_sub_func.h"

static void r_rsip_p75u_complete (void)
{
    WR1_PROG(REG_0014H, 0x00000000U);
    WAIT_STS(REG_0118H, 8, 0);
    WR1_PROG(REG_0040H, 0x00001600U);
    r_rsip_func101(bswap_32big(0x5ec876f7U),
                   bswap_32big(0x7a89d3b9U),
                   bswap_32big(0x6b27918bU),
                   bswap_32big(0xcd0ca44eU));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_p75u (const uint32_t InData_Msg[], uint32_t MAX_CNT)
{
    WAIT_STS(REG_0118H, 0, 1);

    WR1_PROG(REG_0014H, 0x00020064U);

    r_rsip_func_sub_writeby16words_nonblocking(InData_Msg, (uint64_t)MAX_CNT, r_rsip_p75u_complete);

    return RSIP_RET_PASS;
}
