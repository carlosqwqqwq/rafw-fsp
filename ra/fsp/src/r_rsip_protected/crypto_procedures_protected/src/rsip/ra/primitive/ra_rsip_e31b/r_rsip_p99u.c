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

static void r_rsip_p99u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0x4325ca9eU),
                   bswap_32big(0x58bd7912U),
                   bswap_32big(0x593b9771U),
                   bswap_32big(0x756f6b78U));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_p99u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    r_rsip_func100(bswap_32big(0x74469437U),
                   bswap_32big(0x66fa4de6U),
                   bswap_32big(0xd1bb86baU),
                   bswap_32big(0x09579d16U));
    WR1_PROG(REG_0014H, 0x00020061U);

    WR1_PROG(REG_00D0H, 0xf7000d06U);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_p99u_complete);
}
