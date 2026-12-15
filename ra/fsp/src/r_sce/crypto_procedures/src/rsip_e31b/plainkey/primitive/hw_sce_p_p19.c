/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_EddsaSignatureVerificationSub (const uint32_t InData_Key[],
                                                const uint32_t InData_Msg[],
                                                const uint32_t InData_MsgLen[],
                                                const uint32_t InData_Signature[],
                                                const uint32_t InData_DomainParam[],
                                                const uint32_t MAX_CNT)
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00190001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_14H, 0x000007c5U);
    WR1_PROG(REG_B0H, 0x000014a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR8_ADDR(REG_2CH, &InData_Key[0]);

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

    HW_SCE_p_func100(0x214461a5U, 0x03c3ee78U, 0x7daded44U, 0x5113cf2cU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x3302fd07U, 0x97175557U, 0x014bc28bU, 0x61c32cecU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_14H, 0x000007c5U);
        WR1_PROG(REG_B0H, 0x0000149bU);
        WAIT_STS(REG_14H, 31, 1);
        WR8_ADDR(REG_2CH, &InData_Signature[0]);

        HW_SCE_p_func100(0x2fe573c8U, 0x0ae5552fU, 0x477f500aU, 0xba42b81cU);
        WR1_PROG(REG_94H, 0x00000842U);
        WR1_PROG(REG_94H, 0x0c00a420U);
        WR1_PROG(REG_94H, 0x00000200U);
        WR1_PROG(REG_94H, 0x00802402U);

        WR1_PROG(REG_9CH, 0x81020000U);
        WR1_PROG(REG_08H, 0x0000500aU);
        WAIT_STS(REG_08H, 30, 1);
        RD1_ADDR(REG_2CH, &S_RAM[0]);
        S_RAM[0] = change_endian_long(S_RAM[0]);
        WAIT_STS(REG_08H, 30, 1);
        RD1_ADDR(REG_2CH, &S_RAM[0 + 1]);
        S_RAM[0 + 1] = change_endian_long(S_RAM[0 + 1]);

        WR1_PROG(REG_F0H, 0x00000001U);

        WR1_PROG(REG_F4H, 0x000000b0U);

        WR1_PROG(REG_14H, 0x00000040U);
        WR1_PROG(REG_104H, S_RAM[0]);
        WR1_PROG(REG_14H, 0x00000040U);
        WR1_PROG(REG_100H, S_RAM[0 + 1]);

        WR1_PROG(REG_B0H, 0x0000189bU);
        WR1_PROG(REG_00H, 0x01430021U);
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
        WR1_PROG(REG_B8H, 0x00a0000aU);

        WR1_PROG(REG_A4H, 0x04040005U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00000821U);

        WR1_PROG(REG_B0H, 0x000018a5U);
        WR1_PROG(REG_9CH, 0x80880001U);
        WR1_PROG(REG_00H, 0x03430021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func409();

        HW_SCE_p_func100(0xdd95702eU, 0x9acc445eU, 0x41cb52ffU, 0x6215ecebU);

        WR1_PROG(REG_94H, 0x00000800U);
        WR1_PROG(REG_94H, 0x00000821U);
        WR1_PROG(REG_94H, 0x02003801U);
        WR1_PROG(REG_94H, 0x00003440U);
        WR1_PROG(REG_94H, 0x00076800U);
        WR1_PROG(REG_94H, 0x00003460U);

        WR1_PROG(REG_94H, 0x00008c40U);
        WR1_PROG(REG_94H, 0x0000007FU);
        WR1_PROG(REG_94H, 0x02003c41U);

        WR1_PROG(REG_94H, 0x00000800U);
        WR1_PROG(REG_9CH, 0x81880000U);

        WR1_PROG(REG_B0H, 0x00001423U);
        WR1_PROG(REG_00H, 0x00c90021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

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

        WR1_PROG(REG_B4H, 0x00190023U);
        WR1_PROG(REG_B8H, 0x004b0005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x004b004bU);
        WR1_PROG(REG_B8H, 0x00230005U);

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

        WR1_PROG(REG_B4H, 0x00820019U);
        WR1_PROG(REG_B8H, 0x00280005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00280023U);
        WR1_PROG(REG_B8H, 0x002d0005U);

        WR1_PROG(REG_A4H, 0x04040006U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00140023U);
        WR1_PROG(REG_B8H, 0x00370005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00280037U);
        WR1_PROG(REG_B8H, 0x00320005U);

        WR1_PROG(REG_A4H, 0x04040005U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00820032U);
        WR1_PROG(REG_B8H, 0x00230005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00001428U);
        WR1_PROG(REG_00H, 0x00c0001dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

        WR1_PROG(REG_B4H, 0x00280005U);
        WR1_PROG(REG_B8H, 0x003c0005U);

        WR1_PROG(REG_A4H, 0x04040006U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x003c0023U);
        WR1_PROG(REG_B8H, 0x00280005U);

        WR1_PROG(REG_A4H, 0x04040000U);
        WR1_PROG(REG_08H, 0x00020000U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);
        WR1_PROG(REG_40H, 0x00000d00U);

        HW_SCE_p_func100(0x877eececU, 0xa667ee0aU, 0xfbdfd9b3U, 0xe1081071U);
        WR1_PROG(REG_B4H, 0x0028002dU);
        WR1_PROG(REG_B8H, 0x00370005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00001423U);
        WR1_PROG(REG_14H, 0x000007a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_PROG(REG_2CH, change_endian_long(0x0FFFFFFFU), change_endian_long(0xFFFFFFFFU),
                 change_endian_long(0xFFFFFFFFU), change_endian_long(0xFFFFFFFFU));
        WAIT_STS(REG_14H, 31, 1);
        WR4_PROG(REG_2CH, change_endian_long(0xFFFFFFFFU), change_endian_long(0xFFFFFFFFU),
                 change_endian_long(0xFFFFFFFFU), change_endian_long(0xFFFFFFFEU));

        WR1_PROG(REG_B4H, 0x00230037U);
        WR1_PROG(REG_B8H, 0x003c0005U);

        WR1_PROG(REG_A4H, 0x04040000U);
        WR1_PROG(REG_08H, 0x00020000U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);
        WR1_PROG(REG_40H, 0x00000d00U);

        WR1_PROG(REG_B4H, 0x0019003cU);
        WR1_PROG(REG_B8H, 0x002d0005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x002d002dU);
        WR1_PROG(REG_B8H, 0x00320005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00820032U);
        WR1_PROG(REG_B8H, 0x002d0005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00370005U);
        WR1_PROG(REG_B8H, 0x00230005U);

        WR1_PROG(REG_A4H, 0x04040006U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0037002dU);
        WR1_PROG(REG_B8H, 0x00820000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x002d0037U);
        WR1_PROG(REG_B8H, 0x00820000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0xef0904dfU, 0x0cf48cfbU, 0x9dcb84e1U, 0x41e489f2U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0023002dU);
            WR1_PROG(REG_B8H, 0x00820000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x002d0023U);
            WR1_PROG(REG_B8H, 0x00820000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0x25e1effeU, 0x9ab26b16U, 0x836a101fU, 0xa2329807U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_94H, 0x00000800U);

                HW_SCE_p_func101(0xcf95cf1dU, 0x9debef53U, 0x1eef55faU, 0xa8b88406U);
            }
            else
            {
                WR1_PROG(REG_B4H, 0x0019003cU);
                WR1_PROG(REG_B8H, 0x00230005U);

                WR1_PROG(REG_A4H, 0x04040002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B0H, 0x00001428U);
                WR1_PROG(REG_14H, 0x000007a5U);
                WAIT_STS(REG_14H, 31, 1);
                WR4_PROG(REG_2CH, change_endian_long(0x2B832480U), change_endian_long(0x4FC1DF0BU),
                         change_endian_long(0x2B4D0099U), change_endian_long(0x3DFBD7A7U));
                WAIT_STS(REG_14H, 31, 1);
                WR4_PROG(REG_2CH, change_endian_long(0x2F431806U), change_endian_long(0xAD2FE478U),
                         change_endian_long(0xC4EE1B27U), change_endian_long(0x4A0EA0B0U));

                WR1_PROG(REG_B4H, 0x00280023U);
                WR1_PROG(REG_B8H, 0x003c0005U);

                WR1_PROG(REG_A4H, 0x04040002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_94H, 0x0000b400U);
                WR1_PROG(REG_94H, 0xed08d7a1U);

                HW_SCE_p_func101(0xc108fbd1U, 0xe0fc3fa1U, 0x761d63ecU, 0xe51949c9U);
            }
        }
        else
        {
            WR1_PROG(REG_94H, 0x0000b400U);
            WR1_PROG(REG_94H, 0xed08d7a1U);

            HW_SCE_p_func101(0x2b3f1575U, 0x75c1e4d8U, 0x26cdce05U, 0xf51c8e34U);
        }

        WR1_PROG(REG_94H, 0x38008800U);
        WR1_PROG(REG_94H, 0xed08d7a1U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00A70000U);

        HW_SCE_p_func100(0x00551191U, 0xde73ab30U, 0xd3d3b97eU, 0x9f9f101eU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x675b74f6U, 0x605c0eefU, 0x401f0308U, 0x886d3826U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_B0H, 0x0000183cU);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x80880001U);
            WR1_PROG(REG_00H, 0x03430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_94H, 0x0000b420U);
            WR1_PROG(REG_94H, 0x0000001fU);
            WR1_PROG(REG_94H, 0x02003841U);

            WR1_PROG(REG_94H, 0x00008c40U);
            WR1_PROG(REG_94H, 0x00000001U);

            WR1_PROG(REG_94H, 0x38000843U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            HW_SCE_p_func100(0xeae46fbeU, 0x0e2ee8bdU, 0x9659d4daU, 0x0bb805eaU);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_B4H, 0x0019003cU);
                WR1_PROG(REG_B8H, 0x00460005U);

                WR1_PROG(REG_A4H, 0x04040002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                HW_SCE_p_func101(0xc5839798U, 0xd203b081U, 0x56ab26d3U, 0xf1cb0c6bU);
            }
            else
            {
                WR1_PROG(REG_B4H, 0x003c0005U);
                WR1_PROG(REG_B8H, 0x00230005U);

                WR1_PROG(REG_A4H, 0x04040006U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x00190023U);
                WR1_PROG(REG_B8H, 0x00460005U);

                WR1_PROG(REG_A4H, 0x04040002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                HW_SCE_p_func101(0xe6d64e4eU, 0x499f5f0dU, 0x15772649U, 0xe4754091U);
            }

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
            WR1_PROG(REG_2CH, change_endian_long(0x00000019U));
            WR1_PROG(REG_24H, 0x00000000U);

            for (iLoop = 0U; iLoop < 256U; iLoop++)
            {
                HW_SCE_p_func405();

                HW_SCE_p_func403();

                HW_SCE_p_func101(0x7bfe68ecU, 0x708927f1U, 0x8f64417cU, 0x2d1911d1U);
                HW_SCE_p_func402();

                HW_SCE_p_func404();

                WR1_PROG(REG_94H, 0x00002cc0U);

                HW_SCE_p_func101(0xb93aa375U, 0x397b2bb6U, 0x897e8c50U, 0xddb5f331U);
            }

            WR1_PROG(REG_94H, 0x380088c0U);
            WR1_PROG(REG_94H, 0x00000100U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_B4H, 0x00870064U);
            WR1_PROG(REG_B8H, 0x00a50000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00870069U);
            WR1_PROG(REG_B8H, 0x00aa0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0087006eU);
            WR1_PROG(REG_B8H, 0x00af0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0087009bU);
            WR1_PROG(REG_B8H, 0x00a00000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_14H, 0x000007c7U);
            WR1_PROG(REG_94H, 0x00000821U);
            WR1_PROG(REG_9CH, 0x80880001U);

            hw_sce_func_sub_writeby1words_blocking(&InData_Signature[8], 8U);

            WR1_PROG(REG_24H, 0x00000000U);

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

            WR1_PROG(REG_B0H, 0x00001428U);
            WR1_PROG(REG_00H, 0x00c00021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B4H, 0x00230028U);
            WR1_PROG(REG_B8H, 0x002d000aU);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x001e009bU);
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

            WR1_PROG(REG_B4H, 0x002d003cU);
            WR1_PROG(REG_B8H, 0x009b000aU);

            WR1_PROG(REG_A4H, 0x04040005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func401(InData_DomainParam);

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

            WR1_PROG(REG_B0H, 0x0000189bU);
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
            WR1_PROG(REG_2CH, change_endian_long(0x00000119U));
            WR1_PROG(REG_24H, 0x00000000U);

            for (iLoop = 0U; iLoop < 256U; iLoop++)
            {
                HW_SCE_p_func405();

                HW_SCE_p_func403();

                HW_SCE_p_func101(0xba0daafdU, 0x4fd0f1a5U, 0x7dba7d99U, 0xf9383783U);
                HW_SCE_p_func402();

                HW_SCE_p_func404();

                WR1_PROG(REG_94H, 0x00002cc0U);

                HW_SCE_p_func101(0x843fc643U, 0x4b092b48U, 0x3ddfcc35U, 0x6fbbb575U);
            }

            WR1_PROG(REG_94H, 0x380088c0U);
            WR1_PROG(REG_94H, 0x00000100U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_B4H, 0x00870064U);
            WR1_PROG(REG_B8H, 0x00730000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00870069U);
            WR1_PROG(REG_B8H, 0x00780000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0087006eU);
            WR1_PROG(REG_B8H, 0x007d0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00a50087U);
            WR1_PROG(REG_B8H, 0x00280005U);

            WR1_PROG(REG_A4H, 0x04040006U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00870028U);
            WR1_PROG(REG_B8H, 0x00a50000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x008700a5U);
            WR1_PROG(REG_B8H, 0x00550000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x008700aaU);
            WR1_PROG(REG_B8H, 0x005a0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x008700afU);
            WR1_PROG(REG_B8H, 0x005f0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func404();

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

            HW_SCE_p_func100(0xc557978aU, 0xd946386fU, 0x8b050700U, 0x27713edbU);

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

            WR1_PROG(REG_B0H, 0x00001423U);
            WR1_PROG(REG_9CH, 0x81880001U);
            WR1_PROG(REG_00H, 0x00c90021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_B4H, 0x008700a0U);
            WR1_PROG(REG_B8H, 0x009b0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x009b0023U);
            WR1_PROG(REG_B8H, 0x00280000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x0023009bU);
            WR1_PROG(REG_B8H, 0x00280000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0xe9d71175U, 0x3343162dU, 0x4bab452cU, 0x8beca323U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x63d2a9f6U, 0x0a7925f2U, 0xf86b42ccU, 0xa0d3a05bU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_FAIL;
            }
            else
            {
                HW_SCE_p_func100(0xb5f251feU, 0xc8094840U, 0xa53e934fU, 0xa1d37ab1U);
                WR1_PROG(REG_3CH, 0x00000030U);

                HW_SCE_p_func102(0xe7f33829U, 0x8ab0fc15U, 0xd6c8a38cU, 0x5f2a2366U);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_SUCCESS;
            }
        }
    }
}
