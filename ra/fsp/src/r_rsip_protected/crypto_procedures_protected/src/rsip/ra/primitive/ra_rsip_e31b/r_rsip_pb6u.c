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

static void r_rsip_pb6u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0xa8647300U), bswap_32big(0xe9fe8f04U), bswap_32big(0xd506121eU), bswap_32big(0x55b65fbdU));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_pb6u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    r_rsip_func100(bswap_32big(0x02cf0e0cU), bswap_32big(0xf110bc18U), bswap_32big(0xcfdb3badU), bswap_32big(0x6f48f981U));

    WR1_PROG(REG_0014H, 0x00020061U);
    WR1_PROG(REG_00D4H, 0x00000020U);
    WR1_PROG(REG_00D0H, 0x0d00890eU);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_pb6u_complete);
}
