/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

static const uint32_t * gsp_pf4_key_mode;

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSub (const uint32_t InData_KeyMode[],
                                               const uint32_t InData_CurveType[],
                                               const uint32_t InData_DomainParam[],
                                               uint32_t       OutData_PubKey[],
                                               uint32_t       OutData_PrivKeyIndex[],
                                               uint32_t       OutData_PrivKey[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00f40001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x3420a800U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_94H, 0x2000b400U);
    WR1_PROG(REG_94H, 0x00000002U);

    HW_SCE_p_func070(InData_DomainParam);

    WR1_PROG(REG_94H, 0x000034c0U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B0H, 0x00002428U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f401U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x97f0b789U, 0xf34b4868U, 0x8282f3c2U, 0x40ba0594U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_00H, 0x00010009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f402U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xaa28baf4U, 0x209646daU, 0x934aae6fU, 0x96dff8e3U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f403U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x7564a498U, 0x5421968eU, 0xc2ebedecU, 0xd24c9628U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x0000140fU);
    WR1_PROG(REG_00H, 0x00c0001dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x000f000aU);
    WR1_PROG(REG_B8H, 0x00140000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000143cU);
    WR1_PROG(REG_00H, 0x00c0001dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B0H, 0x00001419U);
    WR1_PROG(REG_00H, 0x00c00021U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000821U);
    WR1_PROG(REG_94H, 0x00000863U);
    WR1_PROG(REG_94H, 0x000008a5U);

    for (iLoop = 0U; iLoop < 64U; iLoop++)
    {
        WR1_PROG(REG_B4H, 0x00140027U);
        WR1_PROG(REG_B8H, 0x001e0000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000081aU);
        WR1_PROG(REG_9CH, 0x80020000U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_94H, 0x00000884U);

        WR1_PROG(REG_94H, 0x38000c21U);
        WR1_PROG(REG_94H, 0x2000d080U);

        WR1_PROG(REG_94H, 0x38000c63U);
        WR1_PROG(REG_94H, 0x1000d081U);

        WR1_PROG(REG_94H, 0x38008880U);
        WR1_PROG(REG_94H, 0x00000003U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x80bfc047U, 0xe5894a96U, 0x415e8982U, 0xbdc7f13aU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0019001eU);
            WR1_PROG(REG_B8H, 0x004b0000U);

            WR1_PROG(REG_A4H, 0x04040009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x21c1405cU, 0x25e59e02U, 0xc7dceedcU, 0x6d07a114U);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x0019001eU);
            WR1_PROG(REG_B8H, 0x00270000U);

            WR1_PROG(REG_A4H, 0x04040009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x6d48c70bU, 0xbd9deafdU, 0x3f62e1b8U, 0xdf434e1aU);
        }

        WR1_PROG(REG_B4H, 0x003c002bU);
        WR1_PROG(REG_B8H, 0x001e0000U);

        WR1_PROG(REG_A4H, 0x04040007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x003c0027U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x04040007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000081fU);
        WR1_PROG(REG_9CH, 0x80020040U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x002b0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x001a0023U);
        WR1_PROG(REG_B8H, 0x00270000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00002ca0U);

        HW_SCE_p_func101(0x07b14953U, 0x59287adbU, 0x81173bf1U, 0xb4e5f54bU);
    }

    WR1_PROG(REG_94H, 0x380088a0U);
    WR1_PROG(REG_94H, 0x00000040U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    WR1_PROG(REG_40H, 0x00402000U);

    WR1_PROG(REG_B4H, 0x00140027U);
    WR1_PROG(REG_B8H, 0x001e0000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000081aU);
    WR1_PROG(REG_9CH, 0x80020000U);
    WR1_PROG(REG_00H, 0x03430009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000884U);

    WR1_PROG(REG_94H, 0x38000c21U);
    WR1_PROG(REG_94H, 0x2000d080U);

    WR1_PROG(REG_94H, 0x38000c63U);
    WR1_PROG(REG_94H, 0x1000d081U);

    WR1_PROG(REG_94H, 0x38008880U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x99d7ff2aU, 0x6751f13dU, 0x9ac31f22U, 0xe8372eddU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x004b0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x8e311f19U, 0xdc4c5466U, 0xeb203fd5U, 0x7ecaa911U);
    }
    else
    {
        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x00270000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x59775d7dU, 0x8aeaca20U, 0x38dc5e54U, 0x95e470e2U);
    }

    WR1_PROG(REG_B4H, 0x000f0027U);
    WR1_PROG(REG_B8H, 0x00320000U);

    WR1_PROG(REG_A4H, 0x04040009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_94H, 0x00003406U);

    HW_SCE_p_func071(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x12febebaU, 0x604eb1c5U, 0x61d606cdU, 0x4716a3b3U);
    HW_SCE_p_func088();

    HW_SCE_p_func100(0xeae726e0U, 0x321d20bdU, 0x6dcfadbaU, 0x6d46914fU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xd308f10dU, 0xf95750e3U, 0x24c62803U, 0xf15bcccaU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x80010000U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_KeyMode[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_94H, 0x38000c00U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x90dbdaafU, 0x42df92a9U, 0x099514edU, 0xb0c0f58dU);
        WR1_PROG(REG_40H, 0x00400000U);
        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000f404U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x2cfcf9cdU, 0x16e168e0U, 0xb013f658U, 0x0fb9d1bfU);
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

            WR1_PROG(REG_94H, 0x000034c0U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x15cd0f9bU, 0x85931411U, 0x894b1be8U, 0x1597bc0bU);
            HW_SCE_p_func043();

            HW_SCE_p_func074();

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x4ae7135fU, 0x0d212826U, 0xf3046fa1U, 0x98ac03a0U);
            HW_SCE_p_func044();

            HW_SCE_p_func100(0x5b9df302U, 0xe80fc3f2U, 0x3ba899ddU, 0x8e81cf2aU);
            WR1_PROG(REG_B0H, 0x00001832U);

            WR1_PROG(REG_D4H, 0x40000100U);
            WR1_PROG(REG_D0H, 0xe7009d07U);
            WR1_PROG(REG_00H, 0x00430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001022U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[1]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[5]);

            HW_SCE_p_func100(0x095fd33dU, 0x1b703049U, 0x4f6c5196U, 0x98bdeb9fU);
            WR1_PROG(REG_14H, 0x000000a1U);
            WR1_PROG(REG_D0H, 0x0c000104U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_D4H, 0x40000000U);
            WR1_PROG(REG_D0H, 0x09108105U);
            WR1_PROG(REG_00H, 0x00410011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001012U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[9]);

            HW_SCE_p_func100(0x092bf44dU, 0x242b13e5U, 0x96d646c3U, 0x71cef721U);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_PrivKeyIndex[0]);

            HW_SCE_p_func101(0xadbe8912U, 0xb37efbdcU, 0xe4fa0732U, 0x712e712bU);
        }
        else
        {
            HW_SCE_p_func100(0x27b4d1b0U, 0xd3742aaaU, 0x0ec6698cU, 0x15f9d2e5U);
            WR1_PROG(REG_B0H, 0x00001832U);
            WR1_PROG(REG_08H, 0x00006022U);
            WAIT_STS(REG_08H, 30, 1);
            RD8_ADDR(REG_2CH, &OutData_PrivKey[0]);

            HW_SCE_p_func101(0xba62104aU, 0x3a7e781fU, 0x688fd64bU, 0xa385bac2U);
        }

        HW_SCE_p_func100(0xb9cdef1dU, 0x431aaa94U, 0xe0a1a90fU, 0xf64fb5e0U);
        WR1_PROG(REG_B0H, 0x00001828U);
        WR1_PROG(REG_08H, 0x00006022U);
        WAIT_STS(REG_08H, 30, 1);
        RD8_ADDR(REG_2CH, &OutData_PubKey[0]);

        HW_SCE_p_func100(0x0e7099daU, 0x27a51d23U, 0x5a2db6dbU, 0x5ee0e682U);
        WR1_PROG(REG_B0H, 0x0000182dU);
        WR1_PROG(REG_08H, 0x00006022U);
        WAIT_STS(REG_08H, 30, 1);
        RD8_ADDR(REG_2CH, &OutData_PubKey[8]);

        HW_SCE_p_func102(0xba04f5d5U, 0x84267e09U, 0x04e9514bU, 0xae2af4acU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubStart (const uint32_t InData_KeyMode[],
                                                    const uint32_t InData_CurveType[],
                                                    const uint32_t InData_DomainParam[])
{
    gsp_pf4_key_mode = InData_KeyMode;

    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00f40001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x3420a800U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_94H, 0x2000b400U);
    WR1_PROG(REG_94H, 0x00000002U);

    HW_SCE_p_func070(InData_DomainParam);

    WR1_PROG(REG_94H, 0x000034c0U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B0H, 0x00002428U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f401U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x97f0b789U, 0xf34b4868U, 0x8282f3c2U, 0x40ba0594U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_00H, 0x00010009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f402U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xaa28baf4U, 0x209646daU, 0x934aae6fU, 0x96dff8e3U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f403U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x7564a498U, 0x5421968eU, 0xc2ebedecU, 0xd24c9628U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x0000140fU);
    WR1_PROG(REG_00H, 0x00c0001dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x000f000aU);
    WR1_PROG(REG_B8H, 0x00140000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000143cU);
    WR1_PROG(REG_00H, 0x00c0001dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B0H, 0x00001419U);
    WR1_PROG(REG_00H, 0x00c00021U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000821U);
    WR1_PROG(REG_94H, 0x00000863U);
    WR1_PROG(REG_94H, 0x000008a5U);

    for (iLoop = 0U; iLoop < 64U; iLoop++)
    {
        WR1_PROG(REG_B4H, 0x00140027U);
        WR1_PROG(REG_B8H, 0x001e0000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000081aU);
        WR1_PROG(REG_9CH, 0x80020000U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_94H, 0x00000884U);

        WR1_PROG(REG_94H, 0x38000c21U);
        WR1_PROG(REG_94H, 0x2000d080U);

        WR1_PROG(REG_94H, 0x38000c63U);
        WR1_PROG(REG_94H, 0x1000d081U);

        WR1_PROG(REG_94H, 0x38008880U);
        WR1_PROG(REG_94H, 0x00000003U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x80bfc047U, 0xe5894a96U, 0x415e8982U, 0xbdc7f13aU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0019001eU);
            WR1_PROG(REG_B8H, 0x004b0000U);

            WR1_PROG(REG_A4H, 0x04040009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x21c1405cU, 0x25e59e02U, 0xc7dceedcU, 0x6d07a114U);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x0019001eU);
            WR1_PROG(REG_B8H, 0x00270000U);

            WR1_PROG(REG_A4H, 0x04040009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x6d48c70bU, 0xbd9deafdU, 0x3f62e1b8U, 0xdf434e1aU);
        }

        WR1_PROG(REG_B4H, 0x003c002bU);
        WR1_PROG(REG_B8H, 0x001e0000U);

        WR1_PROG(REG_A4H, 0x04040007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x003c0027U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x04040007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000081fU);
        WR1_PROG(REG_9CH, 0x80020040U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x002b0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x001a0023U);
        WR1_PROG(REG_B8H, 0x00270000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00002ca0U);

        HW_SCE_p_func101(0x07b14953U, 0x59287adbU, 0x81173bf1U, 0xb4e5f54bU);
    }

    WR1_PROG(REG_94H, 0x380088a0U);
    WR1_PROG(REG_94H, 0x00000040U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    WR1_PROG(REG_40H, 0x00402000U);

    WR1_PROG(REG_B4H, 0x00140027U);
    WR1_PROG(REG_B8H, 0x001e0000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000081aU);
    WR1_PROG(REG_9CH, 0x80020000U);
    WR1_PROG(REG_00H, 0x03430009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000884U);

    WR1_PROG(REG_94H, 0x38000c21U);
    WR1_PROG(REG_94H, 0x2000d080U);

    WR1_PROG(REG_94H, 0x38000c63U);
    WR1_PROG(REG_94H, 0x1000d081U);

    WR1_PROG(REG_94H, 0x38008880U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x99d7ff2aU, 0x6751f13dU, 0x9ac31f22U, 0xe8372eddU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x004b0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x8e311f19U, 0xdc4c5466U, 0xeb203fd5U, 0x7ecaa911U);
    }
    else
    {
        WR1_PROG(REG_B4H, 0x0019001eU);
        WR1_PROG(REG_B8H, 0x00270000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x59775d7dU, 0x8aeaca20U, 0x38dc5e54U, 0x95e470e2U);
    }

    WR1_PROG(REG_B4H, 0x000f0027U);
    WR1_PROG(REG_B8H, 0x00320000U);

    WR1_PROG(REG_A4H, 0x04040009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_94H, 0x00003406U);

    HW_SCE_p_func071(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x12febebaU, 0x604eb1c5U, 0x61d606cdU, 0x4716a3b3U);

    return HW_SCE_p_func088_lp_start();
}

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubWait0 (void)
{
    return HW_SCE_p_func088_lp_wait_0();
}

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubEnd (uint32_t OutData_PubKey[],
                                                  uint32_t OutData_PrivKeyIndex[],
                                                  uint32_t OutData_PrivKey[])
{
    const uint32_t * InData_KeyMode = gsp_pf4_key_mode;

    fsp_err_t err = HW_SCE_p_func088_lp_end();

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    HW_SCE_p_func100(0xeae726e0U, 0x321d20bdU, 0x6dcfadbaU, 0x6d46914fU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xd308f10dU, 0xf95750e3U, 0x24c62803U, 0xf15bcccaU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x80010000U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_KeyMode[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_94H, 0x38000c00U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x90dbdaafU, 0x42df92a9U, 0x099514edU, 0xb0c0f58dU);
        WR1_PROG(REG_40H, 0x00400000U);
        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000f404U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x2cfcf9cdU, 0x16e168e0U, 0xb013f658U, 0x0fb9d1bfU);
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

            WR1_PROG(REG_94H, 0x000034c0U);

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x15cd0f9bU, 0x85931411U, 0x894b1be8U, 0x1597bc0bU);
            HW_SCE_p_func043();

            HW_SCE_p_func074();

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f4U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x4ae7135fU, 0x0d212826U, 0xf3046fa1U, 0x98ac03a0U);
            HW_SCE_p_func044();

            HW_SCE_p_func100(0x5b9df302U, 0xe80fc3f2U, 0x3ba899ddU, 0x8e81cf2aU);
            WR1_PROG(REG_B0H, 0x00001832U);

            WR1_PROG(REG_D4H, 0x40000100U);
            WR1_PROG(REG_D0H, 0xe7009d07U);
            WR1_PROG(REG_00H, 0x00430021U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001022U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[1]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[5]);

            HW_SCE_p_func100(0x095fd33dU, 0x1b703049U, 0x4f6c5196U, 0x98bdeb9fU);
            WR1_PROG(REG_14H, 0x000000a1U);
            WR1_PROG(REG_D0H, 0x0c000104U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

            WR1_PROG(REG_D4H, 0x40000000U);
            WR1_PROG(REG_D0H, 0x09108105U);
            WR1_PROG(REG_00H, 0x00410011U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001012U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[9]);

            HW_SCE_p_func100(0x092bf44dU, 0x242b13e5U, 0x96d646c3U, 0x71cef721U);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_PrivKeyIndex[0]);

            HW_SCE_p_func101(0xadbe8912U, 0xb37efbdcU, 0xe4fa0732U, 0x712e712bU);
        }
        else
        {
            HW_SCE_p_func100(0x27b4d1b0U, 0xd3742aaaU, 0x0ec6698cU, 0x15f9d2e5U);
            WR1_PROG(REG_B0H, 0x00001832U);
            WR1_PROG(REG_08H, 0x00006022U);
            WAIT_STS(REG_08H, 30, 1);
            RD8_ADDR(REG_2CH, &OutData_PrivKey[0]);

            HW_SCE_p_func101(0xba62104aU, 0x3a7e781fU, 0x688fd64bU, 0xa385bac2U);
        }

        HW_SCE_p_func100(0xb9cdef1dU, 0x431aaa94U, 0xe0a1a90fU, 0xf64fb5e0U);
        WR1_PROG(REG_B0H, 0x00001828U);
        WR1_PROG(REG_08H, 0x00006022U);
        WAIT_STS(REG_08H, 30, 1);
        RD8_ADDR(REG_2CH, &OutData_PubKey[0]);

        HW_SCE_p_func100(0x0e7099daU, 0x27a51d23U, 0x5a2db6dbU, 0x5ee0e682U);
        WR1_PROG(REG_B0H, 0x0000182dU);
        WR1_PROG(REG_08H, 0x00006022U);
        WAIT_STS(REG_08H, 30, 1);
        RD8_ADDR(REG_2CH, &OutData_PubKey[8]);

        HW_SCE_p_func102(0xba04f5d5U, 0x84267e09U, 0x04e9514bU, 0xae2af4acU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}
