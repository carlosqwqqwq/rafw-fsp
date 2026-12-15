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

void r_rsip_func040 (void)
{
    r_rsip_func100(bswap_32big(0x81fb01cfU),
                   bswap_32big(0x9cc939ddU),
                   bswap_32big(0x7c7a6017U),
                   bswap_32big(0x29240dbcU));
    WR1_PROG(REG_00D0H, 0x0a4700c5U);
    WR1_PROG(REG_00B0H, 0x00000801U);
    WR1_PROG(REG_0000H, 0x00430009U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_00B0H, 0x00000802U);
    WR1_PROG(REG_0000H, 0x00430009U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    r_rsip_func100(bswap_32big(0x0cc57233U), bswap_32big(0x12e97535U), bswap_32big(0xadb231f4U), bswap_32big(0x20aa45e0U));
    WR1_PROG(REG_00D0H, 0x4a040044U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

    WR1_PROG(REG_00D0H, 0x0e040484U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x01ea725dU));

    r_rsip_func100(bswap_32big(0x51643dfeU),
                   bswap_32big(0xb8275845U),
                   bswap_32big(0x674ad17cU),
                   bswap_32big(0xc21a24ffU));
    WR1_PROG(REG_00D0H, 0x4a040044U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

    WR1_PROG(REG_00D0H, 0x0e040494U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x02ea725dU));

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
