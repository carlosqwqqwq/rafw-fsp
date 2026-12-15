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

void r_rsip_func243 (void)
{
    WR1_PROG(REG_00A0H, 0x00010000U);

    r_rsip_func100(bswap_32big(0x9cb454fdU), bswap_32big(0x59e14cdcU), bswap_32big(0xc834494fU), bswap_32big(0x850933efU));
    WR1_PROG(REG_00B0H, 0x000018b8U);
    WR1_PROG(REG_00D0H, 0x08000085U);
    WR1_PROG(REG_0000H, 0x00430011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    r_rsip_func100(bswap_32big(0x3798954bU), bswap_32big(0xa2cac232U), bswap_32big(0x80956d64U), bswap_32big(0x7743a708U));
    WR1_PROG(REG_00D0H, 0x08000095U);
    WR1_PROG(REG_0000H, 0x00430011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    r_rsip_func100(bswap_32big(0xa682d4e2U), bswap_32big(0x2138744dU), bswap_32big(0x57252f66U), bswap_32big(0xfd441162U));
    WR1_PROG(REG_00D0H, 0x080000c5U);
    WR1_PROG(REG_00B0H, 0x000008b3U);
    WR1_PROG(REG_0000H, 0x00430009U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_00B0H, 0x000008b4U);
    WR1_PROG(REG_0000H, 0x00430009U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_00D0H, 0x0b040104U);
    WR1_PROG(REG_009CH, 0x810100c0U);
    WR1_PROG(REG_0000H, 0x00490005U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_0094H, 0x000008c6U);
    WR1_PROG(REG_009CH, 0x80840006U);
    WR1_PROG(REG_0000H, 0x03410011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_0094H, 0x00003846U);
    WR1_PROG(REG_0094H, 0x00008c40U);
    WR1_PROG(REG_0094H, 0x00ffffffU);
    WR1_PROG(REG_0094H, 0x00009040U);
    WR1_PROG(REG_0094H, 0x01000000U);
    WR1_PROG(REG_0094H, 0x00003c46U);

    WR1_PROG(REG_00D4H, 0x40000000U);
    WR1_PROG(REG_00D0H, 0x30009105U);
    WR1_PROG(REG_009CH, 0x81840006U);
    WR1_PROG(REG_0000H, 0x00490011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_0094H, 0x00008c40U);
    WR1_PROG(REG_0094H, 0x00ffffffU);
    WR1_PROG(REG_0094H, 0x00009040U);
    WR1_PROG(REG_0094H, 0x02000000U);
    WR1_PROG(REG_0094H, 0x00003c46U);

    r_rsip_func100(bswap_32big(0x79142855U), bswap_32big(0xc095ef3fU), bswap_32big(0xfd997f02U), bswap_32big(0xb6a2c3cdU));
    WR1_PROG(REG_00D4H, 0x40000000U);
    WR1_PROG(REG_00D0H, 0x30009095U);
    WR1_PROG(REG_009CH, 0x81840006U);
    WR1_PROG(REG_0000H, 0x00490011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    r_rsip_func100(bswap_32big(0x9486d212U), bswap_32big(0x2d7794edU), bswap_32big(0xbcc9d0ecU), bswap_32big(0x6e659ec9U));
    WR1_PROG(REG_00D0H, 0x08000085U);
    WR1_PROG(REG_0000H, 0x00410011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}
