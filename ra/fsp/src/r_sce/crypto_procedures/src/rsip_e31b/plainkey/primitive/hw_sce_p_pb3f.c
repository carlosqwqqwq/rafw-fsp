/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_Aes128XtsEncryptFinalSub (const uint32_t InData_TextBitLen[],
                                           const uint32_t InData_Text[],
                                           uint32_t       OutData_Text[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    SCE_CHAIN_CHECK_TRANSFER_END();
    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_TextBitLen[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x00003440U);
    WR1_PROG(REG_94H, 0x00076842U);
    WR1_PROG(REG_94H, 0x00026c42U);

    WR1_PROG(REG_94H, 0x00000821U);

    WR1_PROG(REG_94H, 0x38008c00U);
    WR1_PROG(REG_94H, 0x0000007fU);
    WR1_PROG(REG_94H, 0x00020020U);
    WR1_PROG(REG_94H, 0x3420a800U);
    WR1_PROG(REG_94H, 0x00000080U);
    WR1_PROG(REG_94H, 0x1000d020U);
    WR1_PROG(REG_94H, 0x2000a840U);
    WR1_PROG(REG_94H, 0x00000004U);
    WR1_PROG(REG_94H, 0x00000080U);
    WR1_PROG(REG_94H, 0x38000c21U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00A70000U);

    HW_SCE_p_func100(0xdb5f1d46U, 0xd26cd0f9U, 0xcc8aeed0U, 0x7e44d8a6U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xda364e4aU, 0xc8e80329U, 0x052b5a12U, 0x74cd9c97U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0xe469125fU, 0x2bd5ec1cU, 0x2493a43bU, 0x88dd5e6eU);
        WR1_PROG(REG_9CH, 0x81010040U);
        WR1_PROG(REG_08H, 0x00005006U);
        WAIT_STS(REG_08H, 30, 1);
        RD1_ADDR(REG_2CH, &S_RAM[0]);
        S_RAM[0] = change_endian_long(S_RAM[0]);

        HW_SCE_p_func100(0x8f2d10feU, 0x02be7935U, 0xf67b395cU, 0x49b15823U);

        WR1_PROG(REG_14H, 0x00020061U);
        WR1_PROG(REG_D4H, 0x00000020U);
        WR1_PROG(REG_D0H, 0x0d008906U);
        WR1_PROG(REG_08H, 0x000c1000U);

        iLoop = 0U;
        if (S_RAM[0] >= 4)
        {
            hw_sce_func_sub_writereadby4words_blocking(InData_Text, OutData_Text, S_RAM[0]);
            iLoop = S_RAM[0];
        }

        HW_SCE_p_func206();

        WR1_PROG(REG_94H, 0x38008c00U);
        WR1_PROG(REG_94H, 0x0000007fU);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00A70000U);

        HW_SCE_p_func100(0x93aab0acU, 0xd966d61fU, 0x7968382eU, 0x8f9c8ab4U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000003c1U);
            WR1_PROG(REG_D4H, 0x00000020U);
            WR1_PROG(REG_D0H, 0x0d008905U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_Text[iLoop]);

            WR1_PROG(REG_94H, 0x000008c6U);
            WR1_PROG(REG_9CH, 0x80840006U);
            WR1_PROG(REG_00H, 0x03410011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x0000b4e0U);
            WR1_PROG(REG_94H, 0x00000010U);
            WR1_PROG(REG_14H, 0x000003c7U);
            WR1_PROG(REG_9CH, 0x80840007U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_Text[iLoop + 4]);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_Text[iLoop + 5]);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_Text[iLoop + 6]);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_Text[iLoop + 7]);
            WR1_PROG(REG_24H, 0x00000000U);

            WR1_PROG(REG_94H, 0x000034a0U);
            WR1_PROG(REG_94H, 0x000368a5U);
            WR1_PROG(REG_94H, 0x00008ca0U);
            WR1_PROG(REG_94H, 0x0000000cU);

            WR1_PROG(REG_94H, 0x000024c5U);

            WR1_PROG(REG_94H, 0x000024e5U);

            WR1_PROG(REG_94H, 0x00003826U);

            WR1_PROG(REG_94H, 0x00003847U);

            WR1_PROG(REG_94H, 0x00003460U);
            WR1_PROG(REG_94H, 0x00008c60U);
            WR1_PROG(REG_94H, 0x0000001fU);

            WR1_PROG(REG_94H, 0x0000b480U);
            WR1_PROG(REG_94H, 0xffffffffU);
            WR1_PROG(REG_94H, 0x00004403U);
            WR1_PROG(REG_94H, 0x00007484U);

            WR1_PROG(REG_94H, 0x00000c24U);

            WR1_PROG(REG_94H, 0x00001484U);

            WR1_PROG(REG_94H, 0x00000c44U);

            WR1_PROG(REG_94H, 0x00001041U);

            WR1_PROG(REG_94H, 0x00003c47U);

            WR1_PROG(REG_94H, 0x00003420U);
            WR1_PROG(REG_94H, 0x00008c20U);
            WR1_PROG(REG_94H, 0x0000007fU);

            WR1_PROG(REG_94H, 0x38008c20U);
            WR1_PROG(REG_94H, 0x0000001fU);
            WR1_PROG(REG_94H, 0x1000a420U);
            WR1_PROG(REG_94H, 0x00000020U);

            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x00000080U);
            WR1_PROG(REG_94H, 0x00002841U);
            WR1_PROG(REG_94H, 0x00056842U);
            WR1_PROG(REG_94H, 0x00003402U);

            HW_SCE_p_func100(0x5e0bc52bU, 0x98a9da25U, 0x7d976ce6U, 0xde2eb946U);
            WR1_PROG(REG_9CH, 0x81010040U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0]);
            S_RAM[0] = change_endian_long(S_RAM[0]);

            WR1_PROG(REG_94H, 0x0000b460U);
            WR1_PROG(REG_94H, 0x00000004U);

            for (jLoop = 0U; jLoop < S_RAM[0]; jLoop++)
            {
                WR1_PROG(REG_94H, 0x000024c3U);
                WR1_PROG(REG_94H, 0x000024e3U);

                WR1_PROG(REG_94H, 0x00003826U);
                WR1_PROG(REG_94H, 0x00003c27U);

                WR1_PROG(REG_94H, 0x00003040U);
                HW_SCE_p_func101(0xde0340afU, 0x63ce2148U, 0xb0bf18b7U, 0x0c0580d1U);
            }

            WR1_PROG(REG_94H, 0x38000c42U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            HW_SCE_p_func100(0xc670f32eU, 0x1a1d1232U, 0x55f36473U, 0x05915ac2U);
            WR1_PROG(REG_94H, 0x0000b4e0U);
            WR1_PROG(REG_94H, 0x00000010U);
            WR1_PROG(REG_D4H, 0x00000020U);
            WR1_PROG(REG_D0H, 0x0d008905U);
            WR1_PROG(REG_9CH, 0x81840007U);
            WR1_PROG(REG_00H, 0x00490011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001012U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_Text[iLoop]);

            WR1_PROG(REG_94H, 0x000008c6U);

            WR1_PROG(REG_94H, 0x000024c5U);

            WR1_PROG(REG_94H, 0x00003826U);

            WR1_PROG(REG_94H, 0x00000c24U);

            WR1_PROG(REG_94H, 0x00003c26U);

            WR1_PROG(REG_94H, 0x00000821U);

            for (jLoop = 0U; jLoop < S_RAM[0]; jLoop++)
            {
                WR1_PROG(REG_94H, 0x000024c3U);

                WR1_PROG(REG_94H, 0x00003c26U);

                WR1_PROG(REG_94H, 0x00003000U);
                HW_SCE_p_func101(0xa982fc73U, 0xba25a83cU, 0xbbf2ccd8U, 0xc91da98fU);
            }

            HW_SCE_p_func100(0x762aeec2U, 0x01d8d089U, 0x4c581328U, 0xf2767c56U);
            WR1_PROG(REG_94H, 0x38000c00U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_94H, 0x000008c6U);
            WR1_PROG(REG_9CH, 0x81840006U);
            WR1_PROG(REG_08H, 0x00005012U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_Text[iLoop + 4]);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_Text[iLoop + 5]);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_Text[iLoop + 6]);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_Text[iLoop + 7]);

            HW_SCE_p_func101(0xbc006c45U, 0x2478c9a2U, 0x586cf57aU, 0x0dadf753U);
        }

        HW_SCE_p_func102(0x15440d05U, 0x46ea64feU, 0x6504bc66U, 0x9dc98c5aU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}
