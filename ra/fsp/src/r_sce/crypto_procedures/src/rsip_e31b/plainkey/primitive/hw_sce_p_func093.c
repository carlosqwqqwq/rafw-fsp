/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

void HW_SCE_p_func093 (const uint32_t ARG1[], uint32_t ARG2[])
{
    int32_t iLoop = 0U;

    WR1_PROG(REG_94H, 0x00003467U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f093U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xb55d68b2U, 0x07d7e9cbU, 0x4cdbcdabU, 0x9531fafdU);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_9CH, 0x80010000U);
    WR1_PROG(REG_00H, 0x03410005U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_00H, 0x0001000dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x000034c0U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f093U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x5f280b28U, 0xde5a71bfU, 0x0fb689d3U, 0x20cd2015U);
    HW_SCE_p_func043();

    WR1_PROG(REG_94H, 0x000034c4U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f093U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xc3e27dbcU, 0x8059d608U, 0x09044013U, 0xa21b73c0U);
    HW_SCE_p_func044();

    HW_SCE_p_func100(0x4d4ae410U, 0xd180f2b3U, 0xbf9fb11cU, 0x80cb07c6U);

    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x40000000U);
    WR1_PROG(REG_D0H, 0xe7009d06U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_blocking(ARG1, &ARG2[1], (uint32_t)INST_DATA_SIZE);
    iLoop = INST_DATA_SIZE;

    HW_SCE_p_func215();

    HW_SCE_p_func100(0xf830d236U, 0xa3a11a8dU, 0x3c5a0e31U, 0x5ff2fc0eU);
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c000104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D4H, 0x40000000U);
    WR1_PROG(REG_D0H, 0x09108105U);
    WR1_PROG(REG_00H, 0x00410011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_08H, 0x00001012U);
    WAIT_STS(REG_08H, 30, 1);
    RD4_ADDR(REG_2CH, &ARG2[1 + iLoop]);

    WR1_PROG(REG_94H, 0x000034e3U);

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
