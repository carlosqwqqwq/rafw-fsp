/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_OemKeyIndexValidationSub (const uint32_t InData_Cmd[], const uint32_t InData_KeyIndex[])
{
    int32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00700001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    HW_SCE_p_func049(InData_Cmd);

    WR1_PROG(REG_94H, 0x00000842U);

    WR1_PROG(REG_94H, 0x3020a880U);
    WR1_PROG(REG_94H, 0x00000020U);
    WR1_PROG(REG_94H, 0x00070020U);
    WR1_PROG(REG_94H, 0x0000b440U);
    WR1_PROG(REG_94H, 0xAE8003A0U);
    WR1_PROG(REG_94H, 0x00000080U);
    WR1_PROG(REG_94H, 0x3020a880U);
    WR1_PROG(REG_94H, 0x00000040U);
    WR1_PROG(REG_94H, 0x00070020U);
    WR1_PROG(REG_94H, 0x3020a880U);
    WR1_PROG(REG_94H, 0x00000020U);
    WR1_PROG(REG_94H, 0x00060020U);
    WR1_PROG(REG_94H, 0x0000b440U);
    WR1_PROG(REG_94H, 0x00000F88U);
    WR1_PROG(REG_94H, 0x00000080U);
    WR1_PROG(REG_94H, 0x00000080U);

    WR1_PROG(REG_94H, 0x000034a4U);

    WR1_PROG(REG_94H, 0x00008c80U);
    WR1_PROG(REG_94H, 0x0000001fU);

    HW_SCE_p_func056();

    HW_SCE_p_func100(0xd22b4c30U, 0x47aa7539U, 0xf9412469U, 0xe6a1027dU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xe7882b3fU, 0xa2d325deU, 0x9841f021U, 0xaea4ca02U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_94H, 0x00003485U);

        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x800100c0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_KeyIndex[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000070U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x2f131028U, 0x72327ecdU, 0x8e4e5de1U, 0x47554473U);
        HW_SCE_p_func043();

        WR1_PROG(REG_94H, 0x000034c4U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000070U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x5e7a6d66U, 0xa8891be0U, 0xf8d5ace0U, 0x0f43e80dU);
        HW_SCE_p_func044();

        WR1_PROG(REG_14H, 0x00020061U);
        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0xf7009c06U);

        for (iLoop = 0U; iLoop < (KEY_INDEX_SIZE - 5); )
        {
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_KeyIndex[1 + iLoop]);
            iLoop = iLoop + 4;
        }

        HW_SCE_p_func216();

        WR1_PROG(REG_14H, 0x000003c1U);
        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0x07008d05U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_KeyIndex[1 + iLoop]);

        WR1_PROG(REG_D0H, 0x9c100005U);
        WR1_PROG(REG_00H, 0x00410011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0x2120e85cU, 0x7a2ca4e6U, 0x00b1fbf3U, 0xfc7f5571U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0xb63a10cfU, 0x71192ba2U, 0x06ad0b8cU, 0xeee4d936U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
        }
        else
        {
            HW_SCE_p_func102(0xbe0a1384U, 0x633d5f8eU, 0x8e958f6fU, 0xd23e9280U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_SUCCESS;
        }
    }
}
