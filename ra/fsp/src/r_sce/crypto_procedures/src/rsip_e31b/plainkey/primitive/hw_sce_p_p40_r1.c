/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_LoadHukSub (const uint32_t InData_LC[], const uint32_t InData_SharedKeyIndex[])
{
    uint32_t OFS_ADR = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00400001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    HW_SCE_p_func048(InData_LC);

    WR1_PROG(REG_94H, 0x0000b440U);
    WR1_PROG(REG_94H, 0x00000080U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000041U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x0000007FU);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000032U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000005U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000028U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000017U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000023U);
    WR1_PROG(REG_94H, 0x10003440U);

    WR1_PROG(REG_94H, 0x00007c02U);
    WR1_PROG(REG_40H, 0x00602000U);

    if (InData_LC[0] == 65)
    {
        WR1_PROG(REG_40H, 0x00b10000U);
        WR1_PROG(REG_40H, 0x00aa0000U);
        WR1_PROG(REG_40H, 0x00290000U);
        WR1_PROG(REG_40H, 0x00280000U);

        HW_SCE_p_func101(0xb311ab23U, 0xdbe076edU, 0x5feb734fU, 0xda370da4U);
    }
    else if (InData_LC[0] == 127)
    {
        WR1_PROG(REG_40H, 0x00bf0000U);
        WR1_PROG(REG_40H, 0x00aa0000U);
        WR1_PROG(REG_40H, 0x00a90000U);
        WR1_PROG(REG_40H, 0x00a80000U);

        HW_SCE_p_func101(0x9dbf09a1U, 0xa0f54947U, 0x3acab91eU, 0x002c198eU);
    }
    else if (InData_LC[0] == 50)
    {
        WR1_PROG(REG_40H, 0x00b20000U);
        WR1_PROG(REG_40H, 0x002a0000U);
        WR1_PROG(REG_40H, 0x00a90000U);
        WR1_PROG(REG_40H, 0x00a80000U);

        HW_SCE_p_func101(0x7f4fef88U, 0x23d85d00U, 0x365ca354U, 0x368c398eU);
    }
    else if (InData_LC[0] == 5)
    {
        WR1_PROG(REG_40H, 0x00b50000U);
        WR1_PROG(REG_40H, 0x002a0000U);
        WR1_PROG(REG_40H, 0x00290000U);
        WR1_PROG(REG_40H, 0x00280000U);

        HW_SCE_p_func101(0xff089b3bU, 0xb950d649U, 0x912cf291U, 0x614440a2U);
    }
    else if (InData_LC[0] == 40)
    {
        WR1_PROG(REG_40H, 0x00b80000U);
        WR1_PROG(REG_40H, 0x002a0000U);
        WR1_PROG(REG_40H, 0x00a90000U);
        WR1_PROG(REG_40H, 0x00280000U);

        HW_SCE_p_func101(0x9738032aU, 0xc3049dc5U, 0x2898d8d3U, 0x1ab2b113U);
    }
    else if (InData_LC[0] == 23)
    {
        WR1_PROG(REG_40H, 0x00b70000U);
        WR1_PROG(REG_40H, 0x002a0000U);
        WR1_PROG(REG_40H, 0x00290000U);
        WR1_PROG(REG_40H, 0x00a80000U);

        HW_SCE_p_func101(0x5954ada8U, 0x65f694c5U, 0xc3975fa7U, 0x1d652892U);
    }
    else if (InData_LC[0] == 35)
    {
        WR1_PROG(REG_40H, 0x00b30000U);
        WR1_PROG(REG_40H, 0x002a0000U);
        WR1_PROG(REG_40H, 0x00a90000U);
        WR1_PROG(REG_40H, 0x00280000U);

        HW_SCE_p_func101(0xb37b5d48U, 0x7842d2cdU, 0xaecc5c42U, 0x4275778bU);
    }
    else
    {
        WR1_PROG(REG_94H, 0x38000c42U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00A70000U);

        HW_SCE_p_func101(0x9e70d9d8U, 0xda1266c9U, 0xfcc77af2U, 0x93a0f7edU);
    }

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010020U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(InData_SharedKeyIndex[0]));
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x3420a820U);
    WR1_PROG(REG_94H, 0x00000010U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00A70000U);

    HW_SCE_p_func100(0xbe22f4d5U, 0x07707070U, 0x8ba17699U, 0x8f9a76deU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xccd0206cU, 0xc629ddcfU, 0x4a633c63U, 0x9f9dfc43U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        OFS_ADR = InData_SharedKeyIndex[0] << 3;

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000040U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x95359269U, 0x83033b01U, 0x477f5d51U, 0x3326fc56U);
        HW_SCE_p_func058(OFS_ADR);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000040U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x5c6fa8beU, 0x463c00ecU, 0x2b944e71U, 0xe78ef55bU);
        HW_SCE_p_func040();

        WR1_PROG(REG_D4H, 0x40000100U);
        WR1_PROG(REG_D0H, 0xf7009d07U);
        WR1_PROG(REG_D8H, 0x20011400U);
        WR1_PROG(REG_00H, 0x00480021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B0H, 0x000014b8U);
        WR1_PROG(REG_00H, 0x00c10021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B0H, 0x000004b2U);
        WR1_PROG(REG_00H, 0x00c00005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_9CH, 0x81010000U);
        WR1_PROG(REG_00H, 0x00c90005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0x07008d05U);
        WR1_PROG(REG_00H, 0x00480011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_D0H, 0x9c100005U);
        WR1_PROG(REG_00H, 0x00410011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0x04d90c10U, 0xd223eaefU, 0x81b56408U, 0x16ac6cd9U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0xe9a67ea8U, 0x795f6ed4U, 0x27bc0fd6U, 0x02c9ca00U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
        }
        else
        {
            HW_SCE_p_func100(0x396e3a7fU, 0xf9671e23U, 0xf0cd9191U, 0x08acc67eU);
            WR1_PROG(REG_B0H, 0x000018b8U);
            WR1_PROG(REG_D0H, 0x08000085U);
            WR1_PROG(REG_00H, 0x00430011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func100(0x752c7303U, 0x6ae3cb47U, 0x3ceeac18U, 0xe71ad89fU);
            WR1_PROG(REG_D0H, 0x08000095U);
            WR1_PROG(REG_00H, 0x00430011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_14H, 0x000001a1U);
            WR1_PROG(REG_D4H, 0x40000000U);
            WR1_PROG(REG_D0H, 0x30009104U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x01d824d3U));

            WR1_PROG(REG_D4H, 0x40000000U);
            WR1_PROG(REG_D0H, 0x30009104U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x02d824d3U));

            WR1_PROG(REG_B0H, 0x000014b8U);
            WR1_PROG(REG_00H, 0x00c10021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func100(0x57f615dbU, 0xcf21b1fdU, 0x5443e8fbU, 0x15dd34abU);
            WR1_PROG(REG_D0H, 0x4a470044U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_D0H, 0x0e4704c4U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0152db38U));

            WR1_PROG(REG_D0H, 0x4a040044U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_D0H, 0x0e040504U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x01c44612U));

            WR1_PROG(REG_B0H, 0x000004b3U);
            WR1_PROG(REG_00H, 0x00c10009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x000004b4U);
            WR1_PROG(REG_00H, 0x00c10009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_78H, 0x00000222U);

            HW_SCE_p_func102(0x37d6a1c6U, 0xfc29a747U, 0x1e11150aU, 0x280dee7cU);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_SUCCESS;
        }
    }
}
