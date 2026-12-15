/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_ShaGenerateMessageDigestInitSub (const uint32_t InData_HashType[], const uint32_t InData_MsgLen[])
{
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
            WR1_PROG(REG_F4H, 0x00000040U);

            HW_SCE_p_func101(0x84ec6429U, 0xe51402cbU, 0xb511642eU, 0xc7628ae3U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_F4H, 0x00000050U);

            HW_SCE_p_func101(0x2bf761eaU, 0x02eb1a32U, 0x8c4d2664U, 0x9bc18158U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
        {
            WR1_PROG(REG_F4H, 0x00000080U);

            HW_SCE_p_func101(0x96502b9fU, 0x62f47174U, 0x7ac6ad2fU, 0xcc0358bdU);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000004U)
        {
            WR1_PROG(REG_F4H, 0x00000090U);

            HW_SCE_p_func101(0x0b0c3e74U, 0xfa974cb9U, 0x3f2d1374U, 0x4f469c2cU);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_F4H, 0x000000a0U);

            HW_SCE_p_func101(0x3ea6930cU, 0xd92a8dcbU, 0x1e7a42cfU, 0x48b21b18U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_F4H, 0x000000b0U);

            HW_SCE_p_func101(0x9bf66ab2U, 0x26173a58U, 0xf638bd6aU, 0xe71dc955U);
        }

        if ((InData_MsgLen[0] == 0) && (InData_MsgLen[1] == 0))
        {
            WR1_PROG(REG_FCH, 0x00000100U);

            HW_SCE_p_func101(0xf9b91291U, 0x6dbf8b29U, 0x33d6f709U, 0x50d72749U);
        }
        else
        {
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_104H, InData_MsgLen[0]);
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_100H, InData_MsgLen[1]);

            HW_SCE_p_func101(0x5df77f97U, 0x2cb9b713U, 0x77b08b2bU, 0x7cf41acaU);
        }

        return FSP_SUCCESS;
    }
}
