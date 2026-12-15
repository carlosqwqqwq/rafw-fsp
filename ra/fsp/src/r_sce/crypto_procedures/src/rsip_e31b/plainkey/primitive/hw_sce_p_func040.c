/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

void HW_SCE_p_func040 (void)
{
    WR1_PROG(REG_14H, 0x000003a1U);
    WR1_PROG(REG_D0H, 0x0a0700f5U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_PROG(REG_2CH,
             change_endian_long(0x426b8d4eU),
             change_endian_long(0x6acf2eb0U),
             change_endian_long(0xadd1a445U),
             change_endian_long(0xf72cab2dU));

    HW_SCE_p_func100(0xe39bcbe9U, 0x85c5723cU, 0x2e57b3c2U, 0x67a9b180U);
    WR1_PROG(REG_D0H, 0x0a4700c5U);
    WR1_PROG(REG_B0H, 0x00000801U);
    WR1_PROG(REG_00H, 0x00430009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_B0H, 0x00000802U);
    WR1_PROG(REG_00H, 0x00430009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    HW_SCE_p_func100(0x2b1582f1U, 0xa3bbdeb0U, 0x4f42f00cU, 0xf5aa22d6U);
    WR1_PROG(REG_D0H, 0x4a040044U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D0H, 0x0e040484U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x01ea725dU));

    HW_SCE_p_func100(0x1e29422fU, 0x1f52df8aU, 0x31d32aa2U, 0x0d0f75eeU);
    WR1_PROG(REG_D0H, 0x4a040044U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D0H, 0x0e040494U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x02ea725dU));

    WR1_PROG(REG_14H, 0x000003a1U);
    WR1_PROG(REG_D0H, 0x0a0700f5U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_PROG(REG_2CH,
             change_endian_long(0x5ae53cdcU),
             change_endian_long(0x10335275U),
             change_endian_long(0xf2cb7600U),
             change_endian_long(0xd8b2a1b5U));

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
