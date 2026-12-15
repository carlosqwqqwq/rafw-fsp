/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_Sha2HmacResumeSub (const uint32_t InData_KeyMode[],
                                    const uint32_t InData_KeyIndex[],
                                    const uint32_t InData_Key[],
                                    const uint32_t InData_HashType[],
                                    const uint32_t InData_State[],
                                    const uint32_t InLen)
{
    int32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00750001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_F0H, 0x00000001U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010080U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_HashType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c84U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x71c287b1U, 0x899d0284U, 0x1824e59dU, 0x61832750U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x3f6f6812U, 0x868756aeU, 0x6877481aU, 0x4957b286U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0xa7d86d89U, 0xcde56bdaU, 0x53f05a02U, 0x545fe3c2U);
        WR1_PROG(REG_94H, 0x3420a880U);
        WR1_PROG(REG_94H, 0x00000007U);
        WR1_PROG(REG_94H, 0x2000b480U);
        WR1_PROG(REG_94H, 0x00000006U);

        WR1_PROG(REG_94H, 0x00007c04U);
        WR1_PROG(REG_40H, 0x00600000U);

        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000001aU);

            WR1_PROG(REG_F4H, 0x00001040U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000008U);

            HW_SCE_p_func101(0x9cab21f2U, 0x7f890ad3U, 0x3a377bc9U, 0xd484a1c1U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000001bU);

            WR1_PROG(REG_F4H, 0x00001050U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000008U);

            HW_SCE_p_func101(0x7108ce11U, 0x2ea41524U, 0x536e86b4U, 0x193113feU);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000002aU);

            WR1_PROG(REG_F4H, 0x00001080U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0xb8586349U, 0xf31f8d3cU, 0x6e10a704U, 0xcb8b7887U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000002bU);

            WR1_PROG(REG_F4H, 0x00001090U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0x649843a4U, 0xd2351a65U, 0x8c6c129dU, 0x2f46c253U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x00000028U);

            WR1_PROG(REG_F4H, 0x000010a0U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x0000000cU);

            HW_SCE_p_func101(0x9919b229U, 0x877bbeb4U, 0x4df7f416U, 0x69dff302U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x00000029U);

            WR1_PROG(REG_F4H, 0x000010b0U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0x3b2b4b5cU, 0xf8aae2a3U, 0x3d7ee50eU, 0x2019682bU);
        }

        WR1_PROG(REG_F8H, 0x00000003U);

        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x80010000U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_KeyMode[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_94H, 0x38000c00U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x5753f689U, 0x1908590bU, 0x59466b37U, 0x736ca8eeU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000000c7U);
            WR1_PROG(REG_9CH, 0x800100c0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_KeyIndex[0]);
            WR1_PROG(REG_24H, 0x00000000U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00007502U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xdc02e9cdU, 0x564565c8U, 0xe3f02defU, 0xfaa0546bU);
            HW_SCE_p_func043();

            WR1_PROG(REG_94H, 0x000034c5U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00007502U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xc2314aefU, 0x3b812843U, 0x0a299f90U, 0x0927ee34U);
            HW_SCE_p_func044();

            WR1_PROG(REG_14H, 0x000000a1U);
            WR1_PROG(REG_D0H, 0x08000044U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_14H, 0x000000a1U);
            WR1_PROG(REG_D0H, 0x08000054U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_94H, 0x000008e7U);

            for (iLoop = 0U; iLoop < KEY_INDEX_SIZE - 5; )
            {
                WR1_PROG(REG_14H, 0x000003c1U);
                WR1_PROG(REG_D4H, 0x40000000U);
                WR1_PROG(REG_D0H, 0xf7008d05U);
                WAIT_STS(REG_14H, 31, 1);
                WR4_ADDR(REG_2CH, &InData_KeyIndex[iLoop + 1]);

                WR1_PROG(REG_00H, 0x01410011U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4e0U);
                WR1_PROG(REG_94H, 0x00000004U);

                HW_SCE_p_func101(0xf32710f2U, 0xf783f522U, 0x4d3b5141U, 0xeaa0165eU);
                iLoop = iLoop + 4;
            }

            WR1_PROG(REG_94H, 0x380008e3U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D4H, 0x40000000U);
            WR1_PROG(REG_D0H, 0x07008d05U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_KeyIndex[iLoop + 1]);

            WR1_PROG(REG_D0H, 0x9c100005U);
            WR1_PROG(REG_00H, 0x00410011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func101(0x724c666aU, 0x17599756U, 0xcc0ce8d7U, 0x865d982aU);
        }
        else
        {
            WR1_PROG(REG_94H, 0x000008e7U);

            for (iLoop = 0U; iLoop < (int32_t)InLen; )
            {
                WR1_PROG(REG_14H, 0x000003c4U);
                WAIT_STS(REG_14H, 31, 1);
                WR4_ADDR(REG_2CH, &InData_Key[iLoop]);

                WR1_PROG(REG_94H, 0x0000a4e0U);
                WR1_PROG(REG_94H, 0x00000004U);

                HW_SCE_p_func101(0x0e395cc3U, 0x1bf20b2fU, 0x3e8ee458U, 0xb86c1ee1U);
                iLoop = iLoop + 4;
            }

            WR1_PROG(REG_94H, 0x380008e3U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            HW_SCE_p_func101(0xfbc7cdecU, 0x45adb18cU, 0x9577da5eU, 0xaf0621f9U);
        }

        HW_SCE_p_func100(0x007c7308U, 0xca4b8cacU, 0x678dfc66U, 0x311e41ddU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x4c9a97e8U, 0x829261c4U, 0x12c46c90U, 0x9d9de007U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
        }
        else
        {
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_104H, InData_State[18]);
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_100H, InData_State[19]);

            for (iLoop = 0U; iLoop < 18; iLoop++)
            {
                WR1_PROG(REG_14H, 0x00000040U);
                WR1_PROG(REG_110H, InData_State[iLoop]);
            }

            HW_SCE_p_func101(0xa3a6c56bU, 0x89f4c51aU, 0x392bdab8U, 0xa93dbb5aU);

            return FSP_SUCCESS;
        }
    }
}
