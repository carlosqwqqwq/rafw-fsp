/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

static const uint32_t * gsp_pf9_key_mode;

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSub (const uint32_t InData_KeyMode[],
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

    WR1_PROG(REG_70H, 0x00f90001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func027(InData_DomainParam);

    WR1_PROG(REG_94H, 0x000034c0U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B0H, 0x0000a438U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f901U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xeee34602U, 0xe8d6949dU, 0x99640510U, 0x01ecf804U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f902U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xad2ef98aU, 0xab9b85c5U, 0xfc97526bU, 0x43208eecU);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f903U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xb3e4be6aU, 0x18f1aba9U, 0x70da5476U, 0x24da4eb1U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f904U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xcf6ade54U, 0x14a6be7eU, 0xcf72dce3U, 0x2bdc5dd9U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x00009415U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x0015000eU);
    WR1_PROG(REG_B8H, 0x001c0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x00009454U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B0H, 0x00009423U);
    WR1_PROG(REG_00H, 0x00c00031U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000821U);
    WR1_PROG(REG_94H, 0x00000863U);
    WR1_PROG(REG_94H, 0x000008a5U);

    for (iLoop = 0U; iLoop < 64U; iLoop++)
    {
        WR1_PROG(REG_B4H, 0x001c0037U);
        WR1_PROG(REG_B8H, 0x002a0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00000824U);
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

        HW_SCE_p_func100(0x8d8a8106U, 0x0cfe06a2U, 0xdfee4ae2U, 0xf70a4d92U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0023002aU);
            WR1_PROG(REG_B8H, 0x00690000U);

            WR1_PROG(REG_A4H, 0x06060009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x1eddec50U, 0xfee585cfU, 0xff579bf5U, 0x9ca94e7dU);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x0023002aU);
            WR1_PROG(REG_B8H, 0x00370000U);

            WR1_PROG(REG_A4H, 0x06060009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0xc9fd2812U, 0xfdf507c1U, 0x84b1de92U, 0x31b82971U);
        }

        WR1_PROG(REG_B4H, 0x0054003dU);
        WR1_PROG(REG_B8H, 0x002a0000U);

        WR1_PROG(REG_A4H, 0x06060007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00540037U);
        WR1_PROG(REG_B8H, 0x00310000U);

        WR1_PROG(REG_A4H, 0x06060007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000082bU);
        WR1_PROG(REG_9CH, 0x80020040U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x003d0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00240031U);
        WR1_PROG(REG_B8H, 0x00370000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00002ca0U);

        HW_SCE_p_func101(0xf0a41ef1U, 0xd6479fbcU, 0x231aebbeU, 0xb88e8156U);
    }

    WR1_PROG(REG_94H, 0x380088a0U);
    WR1_PROG(REG_94H, 0x00000040U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    WR1_PROG(REG_40H, 0x00402000U);

    WR1_PROG(REG_B4H, 0x001c0037U);
    WR1_PROG(REG_B8H, 0x002a0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x00000824U);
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

    HW_SCE_p_func100(0x67c634f0U, 0x09070378U, 0x35b31bf9U, 0xbebf1785U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x00690000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0xc39506b0U, 0xeda6d2a2U, 0x0979d44eU, 0xf2789a90U);
    }
    else
    {
        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x00370000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x3b2d97f2U, 0x4a11b32aU, 0xc46d83d3U, 0x8d81cccfU);
    }

    WR1_PROG(REG_B4H, 0x00150037U);
    WR1_PROG(REG_B8H, 0x00460000U);

    WR1_PROG(REG_A4H, 0x06060009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_94H, 0x00003406U);

    HW_SCE_p_func028(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xf8b012b6U, 0x23bdb932U, 0xc131337aU, 0x8090acddU);
    HW_SCE_p_func089();

    HW_SCE_p_func100(0x91a890e8U, 0xfb163dc1U, 0xa20a8511U, 0x8344e4a1U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xae8d640cU, 0x2c34aafcU, 0x1befd552U, 0x8a6448d0U);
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

        HW_SCE_p_func100(0xcb9f6514U, 0xceeba2fcU, 0xbf8bf4d7U, 0xeaeb777fU);
        WR1_PROG(REG_40H, 0x00400000U);
        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000f905U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xc013d3bdU, 0xb2b82c90U, 0x7199d41eU, 0xe72a2d54U);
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
            WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xdf524adaU, 0x981b527cU, 0x5f698a5eU, 0x1a051493U);
            HW_SCE_p_func043();

            HW_SCE_p_func076();

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x2a3d8d62U, 0x99b27d9eU, 0x19e57fadU, 0x6a62cdcaU);
            HW_SCE_p_func044();

            HW_SCE_p_func100(0x34524c93U, 0x42e6a7e5U, 0x4d5aecd6U, 0xd99c01faU);
            WR1_PROG(REG_B0H, 0x00009846U);

            WR1_PROG(REG_D4H, 0x40000200U);
            WR1_PROG(REG_D0H, 0xe7009d07U);
            WR1_PROG(REG_00H, 0x00430031U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001032U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[1]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[5]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[9]);

            HW_SCE_p_func100(0xc7c7eb1cU, 0x2a87cc13U, 0xdf099958U, 0x20bd35b3U);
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
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[13]);

            HW_SCE_p_func100(0x54cd6858U, 0x0c193507U, 0xa2c9026cU, 0x7d6e261eU);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_PrivKeyIndex[0]);

            HW_SCE_p_func101(0x3801ae63U, 0x53693da2U, 0x690be1aeU, 0x7ba0f63dU);
        }
        else
        {
            HW_SCE_p_func100(0x21af4febU, 0xa483d4cfU, 0x0cae512bU, 0x14b55e38U);
            WR1_PROG(REG_B0H, 0x00009846U);
            WR1_PROG(REG_08H, 0x00006032U);
            WAIT_STS(REG_08H, 30, 1);
            RD12_ADDR(REG_2CH, &OutData_PrivKey[0]);

            HW_SCE_p_func101(0x63109699U, 0xebe3b8efU, 0x604e94a6U, 0xabc1b84bU);
        }

        HW_SCE_p_func100(0x0a4c7445U, 0xf88f7e6dU, 0x559c4ef5U, 0x3f6d1de1U);
        WR1_PROG(REG_B0H, 0x00009838U);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_PubKey[0]);

        HW_SCE_p_func100(0x26d1da7bU, 0x919a48afU, 0xb454d2d8U, 0x93615572U);
        WR1_PROG(REG_B0H, 0x0000983fU);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_PubKey[12]);

        HW_SCE_p_func102(0x9c0439fcU, 0x81e02f1dU, 0x6662df53U, 0x2d917358U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubStart (const uint32_t InData_KeyMode[],
                                                        const uint32_t InData_CurveType[],
                                                        const uint32_t InData_DomainParam[])
{
    gsp_pf9_key_mode = InData_KeyMode;

    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00f90001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func027(InData_DomainParam);

    WR1_PROG(REG_94H, 0x000034c0U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B0H, 0x0000a438U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f901U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xeee34602U, 0xe8d6949dU, 0x99640510U, 0x01ecf804U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f902U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xad2ef98aU, 0xab9b85c5U, 0xfc97526bU, 0x43208eecU);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f903U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xb3e4be6aU, 0x18f1aba9U, 0x70da5476U, 0x24da4eb1U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f904U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xcf6ade54U, 0x14a6be7eU, 0xcf72dce3U, 0x2bdc5dd9U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x00009415U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x0015000eU);
    WR1_PROG(REG_B8H, 0x001c0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x00009454U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B0H, 0x00009423U);
    WR1_PROG(REG_00H, 0x00c00031U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_94H, 0x00000821U);
    WR1_PROG(REG_94H, 0x00000863U);
    WR1_PROG(REG_94H, 0x000008a5U);

    for (iLoop = 0U; iLoop < 64U; iLoop++)
    {
        WR1_PROG(REG_B4H, 0x001c0037U);
        WR1_PROG(REG_B8H, 0x002a0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00000824U);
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

        HW_SCE_p_func100(0x8d8a8106U, 0x0cfe06a2U, 0xdfee4ae2U, 0xf70a4d92U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0023002aU);
            WR1_PROG(REG_B8H, 0x00690000U);

            WR1_PROG(REG_A4H, 0x06060009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0x1eddec50U, 0xfee585cfU, 0xff579bf5U, 0x9ca94e7dU);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x0023002aU);
            WR1_PROG(REG_B8H, 0x00370000U);

            WR1_PROG(REG_A4H, 0x06060009U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            HW_SCE_p_func101(0xc9fd2812U, 0xfdf507c1U, 0x84b1de92U, 0x31b82971U);
        }

        WR1_PROG(REG_B4H, 0x0054003dU);
        WR1_PROG(REG_B8H, 0x002a0000U);

        WR1_PROG(REG_A4H, 0x06060007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00540037U);
        WR1_PROG(REG_B8H, 0x00310000U);

        WR1_PROG(REG_A4H, 0x06060007U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000082bU);
        WR1_PROG(REG_9CH, 0x80020040U);
        WR1_PROG(REG_00H, 0x03430009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x003d0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00240031U);
        WR1_PROG(REG_B8H, 0x00370000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00002ca0U);

        HW_SCE_p_func101(0xf0a41ef1U, 0xd6479fbcU, 0x231aebbeU, 0xb88e8156U);
    }

    WR1_PROG(REG_94H, 0x380088a0U);
    WR1_PROG(REG_94H, 0x00000040U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    WR1_PROG(REG_40H, 0x00402000U);

    WR1_PROG(REG_B4H, 0x001c0037U);
    WR1_PROG(REG_B8H, 0x002a0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x00000824U);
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

    HW_SCE_p_func100(0x67c634f0U, 0x09070378U, 0x35b31bf9U, 0xbebf1785U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x00690000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0xc39506b0U, 0xeda6d2a2U, 0x0979d44eU, 0xf2789a90U);
    }
    else
    {
        WR1_PROG(REG_B4H, 0x0023002aU);
        WR1_PROG(REG_B8H, 0x00370000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        HW_SCE_p_func101(0x3b2d97f2U, 0x4a11b32aU, 0xc46d83d3U, 0x8d81cccfU);
    }

    WR1_PROG(REG_B4H, 0x00150037U);
    WR1_PROG(REG_B8H, 0x00460000U);

    WR1_PROG(REG_A4H, 0x06060009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_94H, 0x00003406U);

    HW_SCE_p_func028(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xf8b012b6U, 0x23bdb932U, 0xc131337aU, 0x8090acddU);

    return HW_SCE_p_func089_lp_start();
}

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubWait0 (void)
{
    return HW_SCE_p_func089_lp_wait_0();
}

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubEnd (uint32_t OutData_PubKey[],
                                                      uint32_t OutData_PrivKeyIndex[],
                                                      uint32_t OutData_PrivKey[])
{
    const uint32_t * InData_KeyMode = gsp_pf9_key_mode;

    fsp_err_t err = HW_SCE_p_func089_lp_end();

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    HW_SCE_p_func100(0x91a890e8U, 0xfb163dc1U, 0xa20a8511U, 0x8344e4a1U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xae8d640cU, 0x2c34aafcU, 0x1befd552U, 0x8a6448d0U);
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

        HW_SCE_p_func100(0xcb9f6514U, 0xceeba2fcU, 0xbf8bf4d7U, 0xeaeb777fU);
        WR1_PROG(REG_40H, 0x00400000U);
        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x0000f905U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xc013d3bdU, 0xb2b82c90U, 0x7199d41eU, 0xe72a2d54U);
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
            WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0xdf524adaU, 0x981b527cU, 0x5f698a5eU, 0x1a051493U);
            HW_SCE_p_func043();

            HW_SCE_p_func076();

            WR1_PROG(REG_14H, 0x000000a7U);
            WR1_PROG(REG_9CH, 0x800100e0U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x000000f9U));
            WR1_PROG(REG_24H, 0x00000000U);

            HW_SCE_p_func101(0x2a3d8d62U, 0x99b27d9eU, 0x19e57fadU, 0x6a62cdcaU);
            HW_SCE_p_func044();

            HW_SCE_p_func100(0x34524c93U, 0x42e6a7e5U, 0x4d5aecd6U, 0xd99c01faU);
            WR1_PROG(REG_B0H, 0x00009846U);

            WR1_PROG(REG_D4H, 0x40000200U);
            WR1_PROG(REG_D0H, 0xe7009d07U);
            WR1_PROG(REG_00H, 0x00430031U);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);

            WR1_PROG(REG_08H, 0x00001032U);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[1]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[5]);
            WAIT_STS(REG_08H, 30, 1);
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[9]);

            HW_SCE_p_func100(0xc7c7eb1cU, 0x2a87cc13U, 0xdf099958U, 0x20bd35b3U);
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
            RD4_ADDR(REG_2CH, &OutData_PrivKeyIndex[13]);

            HW_SCE_p_func100(0x54cd6858U, 0x0c193507U, 0xa2c9026cU, 0x7d6e261eU);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_PrivKeyIndex[0]);

            HW_SCE_p_func101(0x3801ae63U, 0x53693da2U, 0x690be1aeU, 0x7ba0f63dU);
        }
        else
        {
            HW_SCE_p_func100(0x21af4febU, 0xa483d4cfU, 0x0cae512bU, 0x14b55e38U);
            WR1_PROG(REG_B0H, 0x00009846U);
            WR1_PROG(REG_08H, 0x00006032U);
            WAIT_STS(REG_08H, 30, 1);
            RD12_ADDR(REG_2CH, &OutData_PrivKey[0]);

            HW_SCE_p_func101(0x63109699U, 0xebe3b8efU, 0x604e94a6U, 0xabc1b84bU);
        }

        HW_SCE_p_func100(0x0a4c7445U, 0xf88f7e6dU, 0x559c4ef5U, 0x3f6d1de1U);
        WR1_PROG(REG_B0H, 0x00009838U);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_PubKey[0]);

        HW_SCE_p_func100(0x26d1da7bU, 0x919a48afU, 0xb454d2d8U, 0x93615572U);
        WR1_PROG(REG_B0H, 0x0000983fU);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_PubKey[12]);

        HW_SCE_p_func102(0x9c0439fcU, 0x81e02f1dU, 0x6662df53U, 0x2d917358U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}
