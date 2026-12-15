/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

void HW_SCE_p_func440 (const uint32_t ARG1[], const uint32_t ARG2[])
{
    WR1_PROG(REG_94H, 0x00003467U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x6ec1b339U, 0x885d126fU, 0x5300b9f7U, 0xf556eb4bU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x800100c0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, ARG1[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000440U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x35941624U, 0x1207b652U, 0x160dba39U, 0xa826da11U);
        HW_SCE_p_func043();

        WR1_PROG(REG_94H, 0x000034c5U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000440U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x2adb9338U, 0x340a61aeU, 0x95a62985U, 0x154201b0U);
        HW_SCE_p_func044();

        WR1_PROG(REG_14H, 0x000003c1U);
        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0xf7009d05U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &ARG1[1]);

        WR1_PROG(REG_B0H, 0x00000401U);
        WR1_PROG(REG_00H, 0x00c10009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_B0H, 0x00000402U);
        WR1_PROG(REG_00H, 0x00c10009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_14H, 0x000003c1U);
        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0x07008d05U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &ARG1[5]);

        WR1_PROG(REG_D0H, 0x9c100005U);
        WR1_PROG(REG_00H, 0x00410011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func101(0x23fb0b61U, 0x06760427U, 0xa8e9b710U, 0x14a314d1U);
    }
    else
    {
        WR1_PROG(REG_14H, 0x000003c5U);
        WR1_PROG(REG_B0H, 0x00000401U);
        WAIT_STS(REG_14H, 31, 1);
        WR2_ADDR(REG_2CH, &ARG2[0]);
        WR1_PROG(REG_B0H, 0x00000402U);
        WAIT_STS(REG_14H, 31, 1);
        WR2_ADDR(REG_2CH, &ARG2[2]);

        HW_SCE_p_func101(0x66dd5844U, 0x7e6b8b4cU, 0xe732a010U, 0x113f3388U);
    }

    WR1_PROG(REG_94H, 0x000034e3U);

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
