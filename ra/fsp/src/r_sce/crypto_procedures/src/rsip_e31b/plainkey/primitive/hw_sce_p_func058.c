/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

void HW_SCE_p_func058 (const uint32_t ARG1)
{
    WR1_PROG(REG_A0H, 0x00010000U);

    HW_SCE_p_func100(0xe71a41baU, 0x6e71e226U, 0x4fc97100U, 0xd31fe9baU);
    WR1_PROG(REG_D0H, 0x4a070044U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D0H, 0x0e0704c4U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0174d08aU));

    HW_SCE_p_func100(0xdf80ca6aU, 0xb655c7deU, 0xcce8494cU, 0x7609d9e9U);
    WR1_PROG(REG_94H, 0x00009020U);
    WR1_PROG(REG_94H, 0x01000000U);

    WR1_PROG(REG_D0H, 0x4a040044U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D0H, 0x0e0404c4U);
    WR1_PROG(REG_9CH, 0x81010020U);
    WR1_PROG(REG_00H, 0x00490005U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_D0H, 0xf7041d05U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_ADDR(REG_2CH, &S_FLASH[ARG1]);

    WR1_PROG(REG_B0H, 0x00000401U);
    WR1_PROG(REG_00H, 0x00c10009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_B0H, 0x00000402U);
    WR1_PROG(REG_00H, 0x00c10009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_D0H, 0x07040d05U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_ADDR(REG_2CH, &S_FLASH[ARG1 + 4]);

    WR1_PROG(REG_D0H, 0x8c100005U);
    WR1_PROG(REG_00H, 0x00410011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
