/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_Sha2HmacInitSub (const uint32_t InData_KeyMode[],
                                  const uint32_t InData_KeyIndex[],
                                  const uint32_t InData_Key[],
                                  const uint32_t InData_HashType[],
                                  const uint32_t InData_MsgLen[],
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

            WR1_PROG(REG_F4H, 0x00000040U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000008U);

            HW_SCE_p_func101(0xa8c7dd48U, 0xd2b42962U, 0x8e2e68c7U, 0x3fdd963dU);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000001bU);

            WR1_PROG(REG_F4H, 0x00000050U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000008U);

            HW_SCE_p_func101(0x92340b97U, 0xf15cc80bU, 0xe92ce994U, 0x07a41480U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000002aU);

            WR1_PROG(REG_F4H, 0x00000080U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0xfd16aa5aU, 0xba7e9417U, 0x03bfceb0U, 0xa1d25864U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x0000002bU);

            WR1_PROG(REG_F4H, 0x00000090U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0x35fa1ec1U, 0x2dc02431U, 0x0442b957U, 0x695da634U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x00000028U);

            WR1_PROG(REG_F4H, 0x000000a0U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x0000000cU);

            HW_SCE_p_func101(0xe8e17a1fU, 0x92408374U, 0x9ded8fc0U, 0xb849432bU);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_94H, 0x0000b4a0U);
            WR1_PROG(REG_94H, 0x00000029U);

            WR1_PROG(REG_F4H, 0x000000b0U);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000010U);

            HW_SCE_p_func101(0xe7a112bdU, 0xccacaea1U, 0xeb6225b5U, 0xc3f2f6c9U);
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

        HW_SCE_p_func100(0x40d7efb5U, 0x073e6eeeU, 0x048f6996U, 0x8e3bc083U);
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
            WR1_PROG(REG_2CH, change_endian_long(0x00007501U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xe3a17be7U, 0xc4df4d01U, 0xd3de88cbU, 0x512fbb32U);
            HW_SCE_p_func043();

            WR1_PROG(REG_94H, 0x000034c5U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00007501U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x1f1489a5U, 0x0a8c39e9U, 0x4bee00d6U, 0xd37d744fU);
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

                HW_SCE_p_func101(0x5e5a4432U, 0x63e5e919U, 0x2ab689abU, 0x910bf888U);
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

            HW_SCE_p_func101(0x4561aa54U, 0xe1766cf6U, 0x4b059812U, 0x88882d5cU);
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

                HW_SCE_p_func101(0x7f358bb5U, 0x2f045abbU, 0x3d77cf35U, 0x92588da9U);
                iLoop = iLoop + 4;
            }

            WR1_PROG(REG_94H, 0x380008e3U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            HW_SCE_p_func101(0x790d0467U, 0x2215e5fcU, 0xa5d10f1aU, 0xc9a0bd0fU);
        }

        HW_SCE_p_func100(0x25d3ec90U, 0x719bda83U, 0xe59c7449U, 0x40529a38U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x8bba01ecU, 0x1be5a54eU, 0x4a2ed28bU, 0xee065585U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
        }
        else
        {
            if ((InData_MsgLen[0] == 0) && (InData_MsgLen[1] == 0))
            {
                WR1_PROG(REG_14H, 0x00000020U);
                WR1_PROG(REG_104H, 0x00000000U);
                WR1_PROG(REG_14H, 0x00000020U);
                WR1_PROG(REG_100H, 0x00000080U);

                WR1_PROG(REG_FCH, 0x00000001U);

                WAIT_STS(REG_118H, 8, 0);

                WR1_PROG(REG_14H, 0x00000020U);
                WR1_PROG(REG_104H, 0x00000000U);
                WR1_PROG(REG_14H, 0x00000020U);
                WR1_PROG(REG_100H, 0x00000000U);

                WR1_PROG(REG_FCH, 0x00000100U);

                HW_SCE_p_func101(0x76c4a04dU, 0xad52f029U, 0x2e0bffa3U, 0x906433fcU);
            }
            else
            {
                WR1_PROG(REG_14H, 0x00000040U);
                WR1_PROG(REG_104H, InData_MsgLen[0]);
                WR1_PROG(REG_14H, 0x00000040U);
                WR1_PROG(REG_100H, InData_MsgLen[1]);

                WR1_PROG(REG_FCH, 0x00000001U);

                HW_SCE_p_func101(0xcaf022c0U, 0x323b4b31U, 0x65ec12dcU, 0xc371dd74U);
            }

            return FSP_SUCCESS;
        }
    }
}
