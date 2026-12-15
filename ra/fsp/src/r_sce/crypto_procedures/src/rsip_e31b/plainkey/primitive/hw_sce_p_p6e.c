/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_GenerateOemKeyIndexSub (const uint32_t InData_KeyType[],
                                         const uint32_t InData_Cmd[],
                                         const uint32_t InData_SharedKeyIndex[],
                                         const uint32_t InData_SessionKey[],
                                         const uint32_t InData_IV[],
                                         const uint32_t InData_InstData[],
                                         uint32_t       OutData_KeyIndex[])
{
    uint32_t OFS_ADR = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x006e0001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    HW_SCE_p_func048(InData_KeyType);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x89d2882cU, 0xe99bb8a4U, 0x8f8efc97U, 0x69818555U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func049(InData_Cmd);

        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x80010020U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(InData_SharedKeyIndex[0]));
        WR1_PROG(REG_24H, 0x00000000U);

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

        WR1_PROG(REG_94H, 0x3420a820U);
        WR1_PROG(REG_94H, 0x00000010U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00A70000U);

        HW_SCE_p_func100(0x5a4cc476U, 0x0df09645U, 0x74bcf860U, 0xac02dcd0U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x136f0d8cU, 0xe5f2746fU, 0x2141ea05U, 0x6d57dc0bU);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_94H, 0x00003485U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000006eU));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xe98bd71cU, 0x1c71feacU, 0xa6ca90c0U, 0x77e45db0U);
            HW_SCE_p_func103();
            WR1_PROG(REG_14H, 0x000000a1U);
            WR1_PROG(REG_D0H, 0x0c200104U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_9CH, 0x80010000U);
            WR1_PROG(REG_00H, 0x03410005U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_00H, 0x0001000dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            OFS_ADR = InData_SharedKeyIndex[0] << 3;

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000006eU));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x2db090ccU, 0x8e3efecbU, 0xe04699aeU, 0x28857705U);
            HW_SCE_p_func059(OFS_ADR);

            HW_SCE_p_func100(0xea954bfcU, 0x4aecdfdaU, 0xdd5da119U, 0x74696e05U);
            WR1_PROG(REG_D0H, 0x08000085U);
            WR1_PROG(REG_B0H, 0x00000801U);
            WR1_PROG(REG_00H, 0x00430009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_B0H, 0x00000802U);
            WR1_PROG(REG_00H, 0x00430009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func100(0x6c8ccee5U, 0x5e35f2e8U, 0x362649c4U, 0x1e2ffb4bU);
            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D0H, 0x0a0000adU);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_SessionKey[0]);
            HW_SCE_p_func100(0x2ea16b95U, 0x5df0b0cbU, 0x026575ddU, 0x4e8e7b27U);
            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D0H, 0x0a0000bdU);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_SessionKey[4]);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000006eU));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x92b88675U, 0x8cee43a3U, 0xb15dfe35U, 0xf3a41ab8U);
            HW_SCE_p_func057(InData_IV, InData_InstData, OutData_KeyIndex);

            HW_SCE_p_func100(0x205f3473U, 0xc6664ccfU, 0x3f09bacfU, 0xd225ad17U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0xc0342bd4U, 0xb7e3d37eU, 0x13d12662U, 0x7123913bU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_FAIL;
            }
            else
            {
                HW_SCE_p_func100(0xfe26e1d7U, 0x9f7be4f1U, 0xff73dda2U, 0x9ab92b68U);
                WR1_PROG(REG_9CH, 0x81010000U);
                WR1_PROG(REG_08H, 0x00005006U);
                WAIT_STS(REG_08H, 30, 1);
                RD1_ADDR(REG_2CH, &OutData_KeyIndex[0]);

                HW_SCE_p_func102(0xe8aa182bU, 0xe4d6dc26U, 0xd9723b6aU, 0xbcf5746bU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_SUCCESS;
            }
        }
    }
    else
    {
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

        HW_SCE_p_func100(0x300868a6U, 0x10d0d5d3U, 0xfb73ffc2U, 0xf80f6718U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x61cee783U, 0x330400cdU, 0xc8c741a5U, 0xe5a1da76U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_94H, 0x00003485U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000006eU));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xcb001c24U, 0x85cbfd69U, 0xe59eaed1U, 0xbb690633U);
            HW_SCE_p_func093(InData_InstData, OutData_KeyIndex);

            HW_SCE_p_func100(0x1fa9d09bU, 0xc6559d39U, 0x509abfa3U, 0xfdf312b0U);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_KeyIndex[0]);

            HW_SCE_p_func102(0xb4fb4270U, 0x72383277U, 0x461f2892U, 0xc3e6f984U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_SUCCESS;
        }
    }
}
