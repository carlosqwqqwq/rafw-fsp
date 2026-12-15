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

static void r_rsip_pc2u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0xc63210b7U), bswap_32big(0xdbaad380U), bswap_32big(0xd562caebU), bswap_32big(0x9acbb2b2U));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_pc2u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    r_rsip_func100(bswap_32big(0xb0bb1f96U), bswap_32big(0x06e9f414U), bswap_32big(0x101d2a69U), bswap_32big(0xb30ecdb1U));

    WR1_PROG(REG_0014H, 0x00020061U);
    WR1_PROG(REG_00D4H, 0x40000020U);
    WR1_PROG(REG_00D0H, 0x0d00890eU);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_pc2u_complete);
}
