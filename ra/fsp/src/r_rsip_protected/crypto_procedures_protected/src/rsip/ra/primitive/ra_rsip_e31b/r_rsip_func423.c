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

void r_rsip_func423 (uint32_t ARG1[], const uint32_t ARG2)
{
    uint32_t jLoop = 0U;

    WR1_PROG(REG_0094H, 0x000008c6U);

    WR1_PROG(REG_0094H, 0x000024c5U);

    WR1_PROG(REG_0094H, 0x00003826U);

    WR1_PROG(REG_0094H, 0x00000c24U);

    WR1_PROG(REG_0094H, 0x00003c26U);

    WR1_PROG(REG_0094H, 0x00000821U);

    for (jLoop = 0U; jLoop < S_RAM[0]; jLoop++)
    {
        WR1_PROG(REG_0094H, 0x000024c3U);

        WR1_PROG(REG_0094H, 0x00003c26U);

        WR1_PROG(REG_0094H, 0x00003000U);
        r_rsip_func101(bswap_32big(0x7bc7d546U), bswap_32big(0x7fa399d5U), bswap_32big(0x314bbe3aU), bswap_32big(0x2bec8bf9U));
    }

    r_rsip_func100(bswap_32big(0x0796a09eU), bswap_32big(0x32eb198cU), bswap_32big(0x216220b8U), bswap_32big(0x6f5f81baU));
    WR1_PROG(REG_0094H, 0x38000c00U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0040H, 0x00402000U);

    WR1_PROG(REG_0094H, 0x000008c6U);
    WR1_PROG(REG_009CH, 0x81840006U);
    WR1_PROG(REG_0008H, 0x00005012U);
    WAIT_STS(REG_0008H, 30, 1);
    RD1_ADDR(REG_002CH, &ARG1[ARG2 + 4]);
    WAIT_STS(REG_0008H, 30, 1);
    RD1_ADDR(REG_002CH, &ARG1[ARG2 + 5]);
    WAIT_STS(REG_0008H, 30, 1);
    RD1_ADDR(REG_002CH, &ARG1[ARG2 + 6]);
    WAIT_STS(REG_0008H, 30, 1);
    RD1_ADDR(REG_002CH, &ARG1[ARG2 + 7]);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
