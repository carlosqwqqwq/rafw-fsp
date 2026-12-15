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

static void r_rsip_p41u_complete (void)
{
    r_rsip_func205();
    r_rsip_func101(bswap_32big(0x45d87acbU),
                   bswap_32big(0xe0058989U),
                   bswap_32big(0x4292478fU),
                   bswap_32big(0xd178768aU));
}

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_p41u (const uint32_t InData_Text[], uint32_t MAX_CNT)
{
    WR1_PROG(REG_0014H, 0x00020061U);
    WR1_PROG(REG_00D0H, 0x0e000406U);

    r_rsip_func_sub_writeby4words_nonblocking(InData_Text, MAX_CNT, r_rsip_p41u_complete);
}
