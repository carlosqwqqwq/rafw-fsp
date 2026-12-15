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

static void r_rsip_p47u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0xf6a75968U),
                   bswap_32big(0xb11f094aU),
                   bswap_32big(0x33aaec40U),
                   bswap_32big(0x3569904eU));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_p47u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    WR1_PROG(REG_0014H, 0x000003c1U);
    r_rsip_func100(bswap_32big(0x16f631aaU),
                   bswap_32big(0xafa48a01U),
                   bswap_32big(0x9c00bfefU),
                   bswap_32big(0xcfba78abU));

    WR1_PROG(REG_009CH, 0x00000008U);
    WR1_PROG(REG_0014H, 0x00020061U);
    WR1_PROG(REG_00D0H, 0x00000006U);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_p47u_complete);
}
