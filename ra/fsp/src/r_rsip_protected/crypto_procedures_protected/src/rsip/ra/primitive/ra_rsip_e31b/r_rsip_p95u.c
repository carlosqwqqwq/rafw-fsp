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

static void r_rsip_p95u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0xecb529c6U),
                   bswap_32big(0x7cc0d05cU),
                   bswap_32big(0xf1c306eeU),
                   bswap_32big(0xc5213e51U));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_p95u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    r_rsip_func100(bswap_32big(0x93a032a2U),
                   bswap_32big(0x2e7bf88aU),
                   bswap_32big(0xa38852c9U),
                   bswap_32big(0x8d845556U));
    WR1_PROG(REG_0014H, 0x00020061U);

    WR1_PROG(REG_00D0H, 0xe7000d06U);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_p95u_complete);
}
