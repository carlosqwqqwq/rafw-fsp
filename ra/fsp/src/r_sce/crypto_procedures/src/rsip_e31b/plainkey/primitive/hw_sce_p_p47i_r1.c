/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_Aes128EncryptDecryptInitSub (const uint32_t InData_KeyMode[],
                                              const uint32_t InData_Cmd[],
                                              const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_Key[],
                                              const uint32_t InData_IV[])
{
    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00470001U);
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
    WR1_PROG(REG_94H, 0x00000005U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000047U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xc0881651U, 0x5999aea4U, 0x3f049c78U, 0x04a47ba7U);
    HW_SCE_p_func440(InData_KeyIndex, InData_Key);

    HW_SCE_p_func100(0x7533ce0cU, 0xafe814aeU, 0xa426e0c8U, 0x81c94937U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x197edc39U, 0x100cdd3dU, 0x545534cbU, 0x562a9043U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0xe5be6604U, 0x46edf341U, 0x39424a19U, 0x325fb139U);
        WR1_PROG(REG_D0H, 0x08000085U);
        WR1_PROG(REG_B0H, 0x00000801U);
        WR1_PROG(REG_00H, 0x00430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B0H, 0x00000802U);
        WR1_PROG(REG_00H, 0x00430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_94H, 0x3c00a880U);
        WR1_PROG(REG_94H, 0x00000002U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0xdaef4bb6U, 0x8d0eb615U, 0x4c712f81U, 0x2bc869d9U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D0H, 0x08000045U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_IV[0]);

            HW_SCE_p_func101(0xb0bf570eU, 0x866dbb35U, 0xdbc3e5e0U, 0x348c7f82U);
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

        HW_SCE_p_func101(0x973baf36U, 0x925e84d7U, 0x22addc17U, 0xdfb6aae4U);

        return FSP_SUCCESS;
    }
}
