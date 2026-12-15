/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_EddsaSignatureGenerateSub (const uint32_t InData_KeyMode[],
                                            const uint32_t InData_PrivKeyIndex[],
                                            const uint32_t InData_PrivKey[],
                                            const uint32_t InData_PubKey[],
                                            const uint32_t InData_Msg[],
                                            const uint32_t InData_MsgLen[],
                                            const uint32_t InData_DomainParam[],
                                            uint32_t       OutData_Signature[],
                                            const uint32_t MAX_CNT)
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00180001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_KeyMode[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x83b98e48U, 0xc8d3563aU, 0x8e8608f5U, 0x18c0f615U);
    WR1_PROG(REG_40H, 0x00400000U);
    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x800100c0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_PrivKeyIndex[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000018U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x2ae30304U, 0x37464bbfU, 0x0953fc60U, 0xa135e95dU);
        HW_SCE_p_func043();

        WR1_PROG(REG_94H, 0x0000b4c0U);
        WR1_PROG(REG_94H, 0x00000027U);

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000018U));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0xb4775777U, 0xb7e4cb18U, 0x1d68166bU, 0x260885bcU);
        HW_SCE_p_func044();

        WR1_PROG(REG_14H, 0x000007c1U);
        WR1_PROG(REG_D4H, 0x40000100U);
        WR1_PROG(REG_D0H, 0xf7009d07U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_PrivKeyIndex[1]);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_PrivKeyIndex[5]);

        WR1_PROG(REG_94H, 0x00000800U);
        WR1_PROG(REG_9CH, 0x80880000U);
        WR1_PROG(REG_00H, 0x03410021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_14H, 0x000003c1U);
        WR1_PROG(REG_D4H, 0x40000000U);
        WR1_PROG(REG_D0H, 0x07008d05U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_PrivKeyIndex[9]);

        WR1_PROG(REG_D0H, 0x9c100005U);
        WR1_PROG(REG_00H, 0x00410011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func101(0x98bf50bdU, 0x77b38220U, 0x228501ebU, 0x347f7ff4U);
    }
    else
    {
        WR1_PROG(REG_94H, 0x00000800U);
        WR1_PROG(REG_14H, 0x000007c7U);
        WR1_PROG(REG_9CH, 0x80880000U);

        hw_sce_func_sub_writeby1words_blocking(InData_PrivKey, 8U);

        HW_SCE_p_func101(0x82811f90U, 0x531e4d4cU, 0x2b8cefdcU, 0xb9611104U);
    }

    HW_SCE_p_func100(0xcc382f49U, 0xa0459b80U, 0xf6572b31U, 0x760d1a90U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x09380855U, 0xcdc9fd77U, 0x9b54e9c2U, 0xf80adbfaU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
    }
    else
    {
        WR1_PROG(REG_14H, 0x000007c5U);
        WR1_PROG(REG_B0H, 0x000014a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR8_ADDR(REG_2CH, &InData_PubKey[0]);

        WR1_PROG(REG_14H, 0x000001c7U);
        WR1_PROG(REG_9CH, 0x80020000U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_MsgLen[0]);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_MsgLen[1]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_94H, 0x00000842U);

        WR1_PROG(REG_94H, 0x30008800U);
        WR1_PROG(REG_94H, 0xffffffffU);
        WR1_PROG(REG_94H, 0x00030020U);
        WR1_PROG(REG_94H, 0x3000a820U);
        WR1_PROG(REG_94H, 0xfffffdffU);
        WR1_PROG(REG_94H, 0x00050020U);
        WR1_PROG(REG_94H, 0x1000d040U);
        WR1_PROG(REG_94H, 0x00000080U);
        WR1_PROG(REG_94H, 0x00000080U);
        WR1_PROG(REG_94H, 0x38008840U);
        WR1_PROG(REG_94H, 0x00000001U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x8527c022U, 0xd5c0f735U, 0xc888bd5fU, 0x841d9923U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0xb172f995U, 0xfb9faf99U, 0xf73e3c95U, 0xa928cfa3U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            HW_SCE_p_func100(0x7ba058d2U, 0xce6d6fc9U, 0xd63562e2U, 0xf8e50137U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_94H, 0x0c00a420U);
            WR1_PROG(REG_94H, 0x00000100U);
            WR1_PROG(REG_94H, 0x00802402U);

            WR1_PROG(REG_9CH, 0x81020000U);
            WR1_PROG(REG_08H, 0x0000500aU);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0]);
            S_RAM[0] = change_endian_long(S_RAM[0]);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0 + 1]);
            S_RAM[0 + 1] = change_endian_long(S_RAM[0 + 1]);

            HW_SCE_p_func100(0x6e56790fU, 0x0470cc30U, 0x5a48ee25U, 0x6ae18f98U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_94H, 0x0c00a420U);
            WR1_PROG(REG_94H, 0x00000100U);
            WR1_PROG(REG_94H, 0x00802402U);

            WR1_PROG(REG_9CH, 0x81020000U);
            WR1_PROG(REG_08H, 0x0000500aU);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0 + 2]);
            S_RAM[0 + 2] = change_endian_long(S_RAM[0 + 2]);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0 + 3]);
            S_RAM[0 + 3] = change_endian_long(S_RAM[0 + 3]);

            WR1_PROG(REG_F0H, 0x00000001U);

            WR1_PROG(REG_F4H, 0x000000b0U);

            WR1_PROG(REG_14H, 0x00000020U);
            WR1_PROG(REG_104H, 0x00000000U);
            WR1_PROG(REG_14H, 0x00000020U);
            WR1_PROG(REG_100H, 0x00000100U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x01490021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WAIT_STS(REG_118H, 4, 1U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x00003841U);
            WR1_PROG(REG_94H, 0x00008c40U);
            WR1_PROG(REG_94H, 0xf8ffffffU);
            WR1_PROG(REG_94H, 0x00003c41U);

            WR1_PROG(REG_94H, 0x0000b420U);
            WR1_PROG(REG_94H, 0x0000001cU);
            WR1_PROG(REG_94H, 0x00003841U);

            WR1_PROG(REG_94H, 0x00008c40U);
            WR1_PROG(REG_94H, 0xffffff3fU);

            WR1_PROG(REG_94H, 0x00009040U);
            WR1_PROG(REG_94H, 0x00000040U);
            WR1_PROG(REG_94H, 0x00003c41U);

            WR1_PROG(REG_B0H, 0x0000149bU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_F0H, 0x00000001U);

            WR1_PROG(REG_F4H, 0x000000b0U);

            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_104H, S_RAM[0]);
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_100H, S_RAM[0 + 1]);

            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x01490021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_14H, 0x00020064U);

            hw_sce_func_sub_writeby8words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

            WR1_PROG(REG_14H, 0x00000000U);

            WAIT_STS(REG_118H, 4, 1U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            WR1_PROG(REG_B0H, 0x00001437U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            WR1_PROG(REG_B0H, 0x00001432U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func401(InData_DomainParam);

            HW_SCE_p_func406(InData_DomainParam);

            WR1_PROG(REG_B0H, 0x00001487U);
            WR1_PROG(REG_00H, 0x00c00021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00000841U);
            WR1_PROG(REG_9CH, 0x80020000U);
            WR1_PROG(REG_00H, 0x03430009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_B0H, 0x000004b1U);
            WR1_PROG(REG_9CH, 0x81020000U);
            WR1_PROG(REG_00H, 0x00c90009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001423U);
            WR1_PROG(REG_14H, 0x000007a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_PROG(REG_2CH, change_endian_long(0x0EEC73D2U), change_endian_long(0x17F5BE65U),
                     change_endian_long(0xCB5C63AAU), change_endian_long(0x97A331B5U));
            WAIT_STS(REG_14H, 31, 1);
            WR4_PROG(REG_2CH, change_endian_long(0x0665E1DBU), change_endian_long(0x6EABA043U),
                     change_endian_long(0xF98B4BAAU), change_endian_long(0x9C78F954U));

            WR1_PROG(REG_B4H, 0x00320023U);
            WR1_PROG(REG_B8H, 0x002d000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x001e0037U);
            WR1_PROG(REG_B8H, 0x0028000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00001482U);
            WR1_PROG(REG_00H, 0x00c0001dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

            WR1_PROG(REG_B4H, 0x00820028U);
            WR1_PROG(REG_B8H, 0x0023000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x002d0023U);
            WR1_PROG(REG_B8H, 0x00a0000aU);

            WR1_PROG(REG_A4H, 0x04040005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00000840U);
            WR1_PROG(REG_9CH, 0x80020000U);
            WR1_PROG(REG_00H, 0x03430009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_B0H, 0x000004b1U);
            WR1_PROG(REG_9CH, 0x81020000U);
            WR1_PROG(REG_00H, 0x00c90009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001450U);
            WR1_PROG(REG_00H, 0x00c00015U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000026U));
            WR1_PROG(REG_00H, 0x00c00009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001464U);
            WR1_PROG(REG_00H, 0x00c00021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001469U);
            WR1_PROG(REG_00H, 0x00c00015U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000026U));
            WR1_PROG(REG_00H, 0x00c00009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x0000146eU);
            WR1_PROG(REG_00H, 0x00c00015U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000026U));
            WR1_PROG(REG_00H, 0x00c00009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x0000148cU);
            WR1_PROG(REG_00H, 0x00c00021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001491U);
            WR1_PROG(REG_00H, 0x00c00015U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000026U));
            WR1_PROG(REG_00H, 0x00c00009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001496U);
            WR1_PROG(REG_00H, 0x00c00015U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000026U));
            WR1_PROG(REG_00H, 0x00c00009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x000018a0U);
            WR1_PROG(REG_94H, 0x00000800U);
            WR1_PROG(REG_9CH, 0x80880000U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x000008c6U);
            WR1_PROG(REG_94H, 0x00000800U);

            WR1_PROG(REG_94H, 0x0000b420U);
            WR1_PROG(REG_94H, 0x0000001fU);

            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x00000001U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000018U));
            WR1_PROG(REG_24H, 0x00000000U);

            for (iLoop = 0U; iLoop < 256U; iLoop++)
            {
                HW_SCE_p_func405();

                HW_SCE_p_func403();

                HW_SCE_p_func101(0x71d0f9f4U, 0xe71783efU, 0xc80ff3ccU, 0x2d52dd9dU);
                HW_SCE_p_func402();

                HW_SCE_p_func404();

                WR1_PROG(REG_94H, 0x00002cc0U);

                HW_SCE_p_func101(0x55cd4890U, 0x65e67b65U, 0x2a7de963U, 0x59724a46U);
            }

            WR1_PROG(REG_94H, 0x380088c0U);
            WR1_PROG(REG_94H, 0x00000100U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            HW_SCE_p_func100(0x08a267c8U, 0xacc0a140U, 0x0bdd9108U, 0x2012b44aU);

            WR1_PROG(REG_B4H, 0x00870064U);
            WR1_PROG(REG_B8H, 0x00550000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00870069U);
            WR1_PROG(REG_B8H, 0x005a0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0087006eU);
            WR1_PROG(REG_B8H, 0x005f0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00001482U);
            WR1_PROG(REG_00H, 0x00c0001dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

            WR1_PROG(REG_B4H, 0x0082005fU);
            WR1_PROG(REG_B8H, 0x00230005U);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x0000142dU);
            WR1_PROG(REG_00H, 0x00c0001dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

            WR1_PROG(REG_B4H, 0x002d0005U);
            WR1_PROG(REG_B8H, 0x00280000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00280023U);
            WR1_PROG(REG_B8H, 0x002d0005U);

            WR1_PROG(REG_A4H, 0x04040000U);
            WR1_PROG(REG_08H, 0x00020000U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            WR1_PROG(REG_B4H, 0x002d0055U);
            WR1_PROG(REG_B8H, 0x00230005U);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x002d005aU);
            WR1_PROG(REG_B8H, 0x00280005U);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00001823U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x0000b420U);
            WR1_PROG(REG_94H, 0x0000001cU);
            WR1_PROG(REG_94H, 0x00003841U);

            WR1_PROG(REG_94H, 0x001f6c42U);

            WR1_PROG(REG_B0H, 0x00001828U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x00003801U);

            WR1_PROG(REG_94H, 0x00008c00U);
            WR1_PROG(REG_94H, 0x7fffffffU);

            WR1_PROG(REG_94H, 0x00001002U);

            WR1_PROG(REG_94H, 0x00003c01U);

            HW_SCE_p_func409();

            WR1_PROG(REG_94H, 0x00000821U);

            WR1_PROG(REG_B0H, 0x0000142dU);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_F0H, 0x00000001U);

            WR1_PROG(REG_F4H, 0x000000b0U);

            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_104H, S_RAM[0 + 2]);
            WR1_PROG(REG_14H, 0x00000040U);
            WR1_PROG(REG_100H, S_RAM[0 + 3]);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x01490021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x000018a5U);
            WR1_PROG(REG_00H, 0x01430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_14H, 0x00020064U);

            hw_sce_func_sub_writeby16words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

            WR1_PROG(REG_14H, 0x00000000U);

            WAIT_STS(REG_118H, 4, 1U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            WR1_PROG(REG_B0H, 0x000014afU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_94H, 0x00000842U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03450021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            WR1_PROG(REG_B0H, 0x000014aaU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x0000189bU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            WR1_PROG(REG_B0H, 0x0000149bU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00000841U);
            WR1_PROG(REG_9CH, 0x80020000U);
            WR1_PROG(REG_00H, 0x03430009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_B0H, 0x000004b1U);
            WR1_PROG(REG_9CH, 0x81020000U);
            WR1_PROG(REG_00H, 0x00c90009U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B0H, 0x00001423U);
            WR1_PROG(REG_14H, 0x000007a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR4_PROG(REG_2CH, change_endian_long(0x0EEC73D2U), change_endian_long(0x17F5BE65U),
                     change_endian_long(0xCB5C63AAU), change_endian_long(0x97A331B5U));
            WAIT_STS(REG_14H, 31, 1);
            WR4_PROG(REG_2CH, change_endian_long(0x0665E1DBU), change_endian_long(0x6EABA043U),
                     change_endian_long(0xF98B4BAAU), change_endian_long(0x9C78F954U));

            WR1_PROG(REG_B4H, 0x00aa0023U);
            WR1_PROG(REG_B8H, 0x0028000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x001e00afU);
            WR1_PROG(REG_B8H, 0x0023000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00001482U);
            WR1_PROG(REG_00H, 0x00c0001dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

            WR1_PROG(REG_B4H, 0x00820023U);
            WR1_PROG(REG_B8H, 0x003c000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0028003cU);
            WR1_PROG(REG_B8H, 0x0032000aU);

            WR1_PROG(REG_A4H, 0x04040005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0032001eU);
            WR1_PROG(REG_B8H, 0x0037000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x009b0037U);
            WR1_PROG(REG_B8H, 0x003c000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x003c00a0U);
            WR1_PROG(REG_B8H, 0x0028000aU);

            WR1_PROG(REG_A4H, 0x04040005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_94H, 0x00000821U);

            WR1_PROG(REG_B0H, 0x00001828U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            HW_SCE_p_func409();

            HW_SCE_p_func100(0xd5117314U, 0xa56b6ec4U, 0x72b62e7cU, 0xefb57fa6U);
            WR1_PROG(REG_B0H, 0x0000182dU);
            WR1_PROG(REG_08H, 0x00006022U);
            WAIT_STS(REG_08H, 30, 1);
            RD8_ADDR(REG_2CH, &OutData_Signature[0]);

            HW_SCE_p_func100(0x2e8ae576U, 0x7f616398U, 0x301eb3c3U, 0xd0b49086U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_08H, 0x00005022U);
            for (iLoop = 8; iLoop < 16U; iLoop++)
            {
                WAIT_STS(REG_08H, 30, 1);
                RD1_ADDR(REG_2CH, &OutData_Signature[iLoop]);
            }

            HW_SCE_p_func102(0xecf8f1a4U, 0x17525577U, 0x71933b72U, 0x1f273af5U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_SUCCESS;
        }
    }
}
