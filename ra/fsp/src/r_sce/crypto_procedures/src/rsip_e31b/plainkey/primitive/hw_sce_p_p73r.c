/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_ShaGenerateMessageDigestResumeSub (const uint32_t InData_HashType[], const uint32_t InData_State[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00730002U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_F0H, 0x00000001U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_HashType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x32ba3906U, 0x2dece336U, 0x4a70ab09U, 0x1e469a23U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xe15ded9bU, 0x029ab6d2U, 0x3ba0f1bbU, 0x7b248ba4U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0xfeafe72dU, 0x074db1c3U, 0xfa8d776bU, 0x61108c8aU);
        WR1_PROG(REG_94H, 0x3420a800U);
        WR1_PROG(REG_94H, 0x00000007U);
        WR1_PROG(REG_94H, 0x2000b400U);
        WR1_PROG(REG_94H, 0x00000006U);

        WR1_PROG(REG_94H, 0x00007c00U);
        WR1_PROG(REG_40H, 0x00600000U);

        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_F4H, 0x00001040U);

            HW_SCE_p_func101(0x4b322ceeU, 0x5994d097U, 0x667f451bU, 0xeffad9e8U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_F4H, 0x00001050U);

            HW_SCE_p_func101(0xe6955f46U, 0x39f4ed26U, 0x7a9ad490U, 0x2eaece96U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_F4H, 0x00001080U);

            HW_SCE_p_func101(0xf07b139aU, 0xaca00196U, 0x529a1024U, 0xcbdfe001U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_F4H, 0x00001090U);

            HW_SCE_p_func101(0x50dacb2fU, 0x6e793461U, 0x7e8b7c35U, 0x44acd313U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_F4H, 0x000010a0U);

            HW_SCE_p_func101(0xc666def2U, 0x9fa6002bU, 0x14b3b2a6U, 0x2343eb95U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_F4H, 0x000010b0U);

            HW_SCE_p_func101(0x21704f40U, 0x8a96e82bU, 0x1c541190U, 0x645a756eU);
        }

        WR1_PROG(REG_14H, 0x00000040U);
        WR1_PROG(REG_104H, InData_State[18]);
        WR1_PROG(REG_14H, 0x00000040U);
        WR1_PROG(REG_100H, InData_State[19]);

        for (iLoop = 0U; iLoop < 18U; iLoop++)
        {
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_110H, InData_State[iLoop]);
        }

        HW_SCE_p_func101(0xb78c5364U, 0xeeaff1c6U, 0xbd613734U, 0x20010f84U);

        return FSP_SUCCESS;
    }
}
