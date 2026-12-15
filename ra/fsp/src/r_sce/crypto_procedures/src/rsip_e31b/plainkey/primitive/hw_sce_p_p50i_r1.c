/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_Aes256EncryptDecryptInitSub (const uint32_t InData_KeyMode[],
                                              const uint32_t InData_Cmd[],
                                              const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_Key[],
                                              const uint32_t InData_IV[])
{
    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00500001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010080U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_Cmd[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_KeyMode[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x0000b4a0U);
    WR1_PROG(REG_94H, 0x00000007U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000050U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x009497fbU, 0x92bf0da8U, 0xe750b9c3U, 0xf3076738U);
    HW_SCE_p_func441(InData_KeyIndex, InData_Key);

    HW_SCE_p_func100(0x55112675U, 0x391ef26eU, 0x8f983113U, 0xabe40064U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x006836ffU, 0x22dcb90dU, 0x03424d80U, 0xd5373106U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0x4ff68277U, 0x584ca111U, 0xf897b7f0U, 0x4dd3a5cdU);
        WR1_PROG(REG_D0H, 0x08000085U);
        WR1_PROG(REG_B0H, 0x0000181eU);
        WR1_PROG(REG_00H, 0x00430011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0x02c4d50eU, 0x5bceffc2U, 0x2a6e8348U, 0x414dc5d5U);
        WR1_PROG(REG_D0H, 0x08000095U);
        WR1_PROG(REG_00H, 0x00430011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_94H, 0x3c00a880U);
        WR1_PROG(REG_94H, 0x00000002U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x15f8bfafU, 0xe47b155bU, 0x4d522ce1U, 0x575f010eU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D0H, 0x08000045U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_IV[0]);

            HW_SCE_p_func101(0xa4f60ebfU, 0x831f3e6dU, 0x93de3addU, 0x69b27845U);
        }

        WR1_PROG(REG_94H, 0x0c003080U);
        WR1_PROG(REG_94H, 0x2000b4e0U);
        WR1_PROG(REG_94H, 0x0a000100U);

        WR1_PROG(REG_94H, 0x0c003080U);
        WR1_PROG(REG_94H, 0x2000b4e0U);
        WR1_PROG(REG_94H, 0x0a000108U);

        WR1_PROG(REG_94H, 0x0c003080U);
        WR1_PROG(REG_94H, 0x2000b4e0U);
        WR1_PROG(REG_94H, 0x0e000500U);

        WR1_PROG(REG_94H, 0x0c003080U);
        WR1_PROG(REG_94H, 0x2000b4e0U);
        WR1_PROG(REG_94H, 0x09000908U);

        WR1_PROG(REG_94H, 0x0c00a880U);
        WR1_PROG(REG_94H, 0xfffffffcU);
        WR1_PROG(REG_94H, 0x2000b4e0U);
        WR1_PROG(REG_94H, 0x07000d00U);

        HW_SCE_p_func101(0xd42dbecfU, 0x60474a45U, 0x10354354U, 0x5f4bd445U);

        return FSP_SUCCESS;
    }
}
