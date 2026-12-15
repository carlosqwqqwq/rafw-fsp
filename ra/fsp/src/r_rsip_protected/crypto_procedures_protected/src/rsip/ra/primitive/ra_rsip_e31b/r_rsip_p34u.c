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

static void r_rsip_p34u_complete (void)
{
    r_rsip_func206();
    r_rsip_func101(bswap_32big(0xdee7fcb7U),
                   bswap_32big(0x679cefb6U),
                   bswap_32big(0x0afd3056U),
                   bswap_32big(0x126181c2U));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_p34u (const uint32_t InData_Text[], uint32_t OutData_Text[], uint32_t MAX_CNT)
{
    r_rsip_func100(bswap_32big(0xe1f28f4bU),
                   bswap_32big(0x31fadadcU),
                   bswap_32big(0x08d94442U),
                   bswap_32big(0x2db57aa9U));

    WR1_PROG(REG_0014H, 0x00020061U);
    WR1_PROG(REG_00D4H, 0x40000020U);
    WR1_PROG(REG_00D0H, 0x20008d06U);
    WR1_PROG(REG_0008H, 0x000c1000U);

    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, r_rsip_p34u_complete);
}
