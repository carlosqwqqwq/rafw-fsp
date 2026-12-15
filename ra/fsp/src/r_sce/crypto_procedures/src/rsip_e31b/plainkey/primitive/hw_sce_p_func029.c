/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

void HW_SCE_p_func029 (const uint32_t ARG1[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;
    uint32_t kLoop = 0U;

    HW_SCE_p_func027(ARG1);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_B8H, 0x0000000eU);

    WR1_PROG(REG_A4H, 0x06060010U);

    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000942aU);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x002a000eU);
    WR1_PROG(REG_B8H, 0x001c0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x0093001cU);
    WR1_PROG(REG_B8H, 0x00230000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x002a0093U);
    WR1_PROG(REG_B8H, 0x00230000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);
    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x009a001cU);
    WR1_PROG(REG_B8H, 0x00230000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x002a009aU);
    WR1_PROG(REG_B8H, 0x00230000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    HW_SCE_p_func100(0x0e96de41U, 0xe4ef6c4cU, 0x30ebc723U, 0x8a16269eU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_94H, 0x00000800U);

        HW_SCE_p_func101(0x96164329U, 0x75b555abU, 0x208d5437U, 0x241e50afU);
    }
    else
    {
        HW_SCE_p_func100(0x17c350cbU, 0xa451a87cU, 0x638b6f8fU, 0x002a0433U);

        WR1_PROG(REG_B4H, 0x002a001cU);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0023009aU);
        WR1_PROG(REG_B8H, 0x0015000eU);

        WR1_PROG(REG_A4H, 0x06060000U);
        WR1_PROG(REG_08H, 0x00020000U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);
        WR1_PROG(REG_40H, 0x00000d00U);

        WR1_PROG(REG_B4H, 0x007e0015U);
        WR1_PROG(REG_B8H, 0x001c000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00009431U);
        WR1_PROG(REG_00H, 0x00c00031U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x003100a1U);
        WR1_PROG(REG_B8H, 0x00150000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x001c0015U);
        WR1_PROG(REG_B8H, 0x0015000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x001c0093U);
        WR1_PROG(REG_B8H, 0x0046000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B8H, 0x00000007U);

        WR1_PROG(REG_A4H, 0x06060010U);

        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00310093U);
        WR1_PROG(REG_B8H, 0x000e0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x004d00a7U);
        WR1_PROG(REG_B8H, 0x00690007U);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x004d00adU);
        WR1_PROG(REG_B8H, 0x00700007U);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000941cU);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x001c004dU);
        WR1_PROG(REG_B8H, 0x00770007U);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00310085U);
        WR1_PROG(REG_B8H, 0x00380000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00310007U);
        WR1_PROG(REG_B8H, 0x003f0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000041dU);
        WR1_PROG(REG_00H, 0x00c00009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B0H, 0x00000424U);
        WR1_PROG(REG_00H, 0x00c00009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        HW_SCE_p_func028(ARG1);

        WR1_PROG(REG_B4H, 0x00310023U);
        WR1_PROG(REG_B8H, 0x007e0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0031002aU);
        WR1_PROG(REG_B8H, 0x00850000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00310077U);
        WR1_PROG(REG_B8H, 0x008c0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0069007eU);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x007e0069U);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x00700085U);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x00850070U);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0xe16b07b8U, 0x2082d3f8U, 0x67d158dbU, 0x12f89ae7U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x0077008cU);
            WR1_PROG(REG_B8H, 0x00a10007U);

            WR1_PROG(REG_A4H, 0x06060013U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            HW_SCE_p_func101(0x8a61ba4aU, 0x2d1d7e96U, 0x9d916798U, 0xc88a1556U);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x0000008cU);
            WR1_PROG(REG_B8H, 0x00a1003fU);

            WR1_PROG(REG_A4H, 0x06060014U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            HW_SCE_p_func101(0x5586121dU, 0x015cffa2U, 0xe8b05504U, 0xdf6f92fcU);
        }

        WR1_PROG(REG_B4H, 0x00310015U);
        WR1_PROG(REG_B8H, 0x004d0000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00230023U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x002a002aU);
        WR1_PROG(REG_B8H, 0x002a0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00310031U);
        WR1_PROG(REG_B8H, 0x00310000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00000800U);
        for(iLoop = 0U; iLoop < 3U; iLoop++)
        {
            HW_SCE_p_func100(0x7074400cU, 0x31a8e744U, 0x36948fadU, 0xe3651eb1U);
            WR1_PROG(REG_94H, 0x000008a5U);

            WR1_PROG(REG_94H, 0x00007c00U);
            WR1_PROG(REG_40H, 0x00600000U);

            if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000000)
            {
                WR1_PROG(REG_B0H, 0x00000848U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000849U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000841U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000842U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0x6a735024U, 0x727817ffU, 0x8fb9ee0cU, 0x53eb6ae3U);
            }
            else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
            {
                WR1_PROG(REG_B0H, 0x0000084aU);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x0000084bU);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000843U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000844U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0x760be45aU, 0x52e8b9afU, 0x8d620afaU, 0x924530a7U);
            }
            else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
            {
                WR1_PROG(REG_B0H, 0x0000084cU);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x0000084dU);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000845U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000846U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0xb4cccaf5U, 0x5e1ff45aU, 0x60c7a020U, 0x2bc1f7a6U);
            }

            WR1_PROG(REG_94H, 0x00000821U);

            for(jLoop = 0U; jLoop < 4U; jLoop++)
            {
                WR1_PROG(REG_94H, 0x000034a1U);

                WR1_PROG(REG_94H, 0x00026ca5U);

                WR1_PROG(REG_94H, 0x00003865U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000010U);

                WR1_PROG(REG_94H, 0x00003885U);

                WR1_PROG(REG_94H, 0x00000842U);

                for(kLoop = 0U; kLoop < 32U; kLoop++)
                {
                    WR1_PROG(REG_94H, 0x000008a5U);

                    WR1_PROG(REG_94H, 0x01816ca3U);
                    WR1_PROG(REG_94H, 0x01816ca4U);
                    WR1_PROG(REG_94H, 0x00016c63U);
                    WR1_PROG(REG_94H, 0x00016c84U);

                    WR1_PROG(REG_B0H, 0x0000941cU);
                    WR1_PROG(REG_00H, 0x00c0002dU);
                    WAIT_STS(REG_04H, 30, 0);
                    WR1_PROG(REG_40H, 0x00001800U);
                    WR1_PROG(REG_14H, 0x000000a5U);
                    WAIT_STS(REG_14H, 31, 1);
                    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                    WR1_PROG(REG_B4H, 0x001c0023U);
                    WR1_PROG(REG_B8H, 0x00150000U);

                    WR1_PROG(REG_A4H, 0x0606000aU);
                    WR1_PROG(REG_A0H, 0x20010001U);
                    WAIT_STS(REG_A8H, 0, 1);
                    WR1_PROG(REG_ACH, 0x00000001U);

                    WR1_PROG(REG_40H, 0x00a10000U);

                    WR1_PROG(REG_B4H, 0x001c0031U);
                    WR1_PROG(REG_B8H, 0x00150000U);

                    WR1_PROG(REG_A4H, 0x0606000aU);
                    WR1_PROG(REG_A0H, 0x20010001U);
                    WAIT_STS(REG_A8H, 0, 1);
                    WR1_PROG(REG_ACH, 0x00000001U);

                    WR1_PROG(REG_40H, 0x00a10000U);

                    HW_SCE_p_func100(0xade3d8b6U, 0x6da67516U, 0x030001b4U, 0x432cbc02U);
                    WR1_PROG(REG_40H, 0x00400000U);

                    if (CHCK_STS(REG_40H, 22, 1))
                    {
                        WR1_PROG(REG_B4H, 0x00000031U);
                        WR1_PROG(REG_B8H, 0x0031003fU);

                        WR1_PROG(REG_A4H, 0x06060014U);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);
                        WR1_PROG(REG_40H, 0x00000d00U);

                        HW_SCE_p_func101(0x4e850fd7U, 0xde154556U, 0xe4bff84aU, 0xe06af391U);
                    }
                    else
                    {
                        HW_SCE_p_func101(0x7d0b2983U, 0x2a3cd0faU, 0x04a8d9afU, 0x4e2faa00U);
                    }

                    WR1_PROG(REG_94H, 0x38000ca5U);
                    WR1_PROG(REG_9CH, 0x00000080U);
                    WR1_PROG(REG_40H, 0x00A70000U);

                    HW_SCE_p_func100(0xe8a56affU, 0x098dbdaaU, 0x87c4eb14U, 0x1d66ff23U);
                    WR1_PROG(REG_40H, 0x00400000U);

                    if (CHCK_STS(REG_40H, 22, 1))
                    {
                        HW_SCE_p_func100(0x056b72aaU, 0xa4777066U, 0x78bde5e1U, 0xe1c5c1d1U);

                        WR1_PROG(REG_B0H, 0x0000941cU);
                        WR1_PROG(REG_00H, 0x00c00031U);
                        WAIT_STS(REG_04H, 30, 0);
                        WR1_PROG(REG_40H, 0x00001800U);

                        WR1_PROG(REG_94H, 0x00007c05U);
                        WR1_PROG(REG_40H, 0x00600000U);

                        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
                        {
                            WR1_PROG(REG_B4H, 0x001c0069U);
                            WR1_PROG(REG_B8H, 0x00540000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c0070U);
                            WR1_PROG(REG_B8H, 0x005b0000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c0077U);
                            WR1_PROG(REG_B8H, 0x00620000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0x66a3d4c4U, 0x2068e4ccU, 0x591853b7U, 0x3246fd8dU);
                        }
                        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
                        {
                            WR1_PROG(REG_B4H, 0x001c007eU);
                            WR1_PROG(REG_B8H, 0x00540000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c0085U);
                            WR1_PROG(REG_B8H, 0x005b0000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c008cU);
                            WR1_PROG(REG_B8H, 0x00620000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0xc53b7df9U, 0x1baedbf7U, 0xe2a8d1aaU, 0x2caf804cU);
                        }
                        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
                        {
                            WR1_PROG(REG_B4H, 0x001c0093U);
                            WR1_PROG(REG_B8H, 0x00540000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c009aU);
                            WR1_PROG(REG_B8H, 0x005b0000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c00a1U);
                            WR1_PROG(REG_B8H, 0x00620000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0xcc3ddb3bU, 0x7da26403U, 0x0b335033U, 0x9fd55887U);
                        }

                        WR1_PROG(REG_B0H, 0x0000941cU);
                        WR1_PROG(REG_00H, 0x00c0002dU);
                        WAIT_STS(REG_04H, 30, 0);
                        WR1_PROG(REG_40H, 0x00001800U);
                        WR1_PROG(REG_14H, 0x000000a5U);
                        WAIT_STS(REG_14H, 31, 1);
                        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                        WR1_PROG(REG_B4H, 0x001c0023U);
                        WR1_PROG(REG_B8H, 0x00150000U);

                        WR1_PROG(REG_A4H, 0x0606000aU);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);

                        WR1_PROG(REG_40H, 0x00a10000U);

                        WR1_PROG(REG_B4H, 0x001c0031U);
                        WR1_PROG(REG_B8H, 0x00150000U);

                        WR1_PROG(REG_A4H, 0x0606000aU);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);

                        WR1_PROG(REG_40H, 0x00a10000U);

                        HW_SCE_p_func100(0x9e866827U, 0x7a4b8298U, 0xe2ce8122U, 0x14eadc42U);
                        WR1_PROG(REG_40H, 0x00400000U);

                        if (CHCK_STS(REG_40H, 22, 1))
                        {
                            WR1_PROG(REG_B4H, 0x001c0054U);
                            WR1_PROG(REG_B8H, 0x00150000U);

                            WR1_PROG(REG_A4H, 0x0606000aU);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_40H, 0x00a10000U);

                            WR1_PROG(REG_B4H, 0x001c0062U);
                            WR1_PROG(REG_B8H, 0x00150000U);

                            WR1_PROG(REG_A4H, 0x0606000aU);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_40H, 0x00a10000U);

                            HW_SCE_p_func100(0x7666825aU, 0xb2f7c2c2U, 0x0fd38b08U, 0xc0045df7U);
                            WR1_PROG(REG_40H, 0x00400000U);

                            if (CHCK_STS(REG_40H, 22, 1))
                            {
                                WR1_PROG(REG_B4H, 0x00540023U);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x00230054U);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x005b002aU);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x002a005bU);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x00620031U);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x00310062U);
                                WR1_PROG(REG_B8H, 0x00150000U);

                                WR1_PROG(REG_A4H, 0x0606000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                HW_SCE_p_func100(0xb0c0c494U, 0x2d5dd9bbU, 0x26714e9cU, 0xf52b4165U);
                                WR1_PROG(REG_40H, 0x00400000U);

                                if (CHCK_STS(REG_40H, 22, 1))
                                {
                                    WR1_PROG(REG_B4H, 0x00620031U);
                                    WR1_PROG(REG_B8H, 0x00310007U);

                                    WR1_PROG(REG_A4H, 0x06060013U);
                                    WR1_PROG(REG_A0H, 0x20010001U);
                                    WAIT_STS(REG_A8H, 0, 1);
                                    WR1_PROG(REG_ACH, 0x00000001U);
                                    WR1_PROG(REG_40H, 0x00000d00U);

                                    HW_SCE_p_func101(0x285bb0c7U, 0xa28efe2cU, 0x3b364cd9U, 0x0a29b7f0U);
                                }
                                else
                                {
                                    WR1_PROG(REG_B4H, 0x00000031U);
                                    WR1_PROG(REG_B8H, 0x0031003fU);

                                    WR1_PROG(REG_A4H, 0x06060014U);
                                    WR1_PROG(REG_A0H, 0x20010001U);
                                    WAIT_STS(REG_A8H, 0, 1);
                                    WR1_PROG(REG_ACH, 0x00000001U);
                                    WR1_PROG(REG_40H, 0x00000d00U);

                                    HW_SCE_p_func101(0x168274a4U, 0x6fc9b961U, 0x1256f79eU, 0xd86fd083U);
                                }
                            }
                            else
                            {
                                HW_SCE_p_func101(0x0b525f9cU, 0xe8be4747U, 0xd01f3a79U, 0x3cba75b9U);
                            }
                        }
                        else
                        {
                            WR1_PROG(REG_B0H, 0x0000941cU);
                            WR1_PROG(REG_00H, 0x00c00031U);
                            WAIT_STS(REG_04H, 30, 0);
                            WR1_PROG(REG_40H, 0x00001800U);

                            WR1_PROG(REG_B4H, 0x001c0054U);
                            WR1_PROG(REG_B8H, 0x00230000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c005bU);
                            WR1_PROG(REG_B8H, 0x002a0000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x001c0062U);
                            WR1_PROG(REG_B8H, 0x00310000U);

                            WR1_PROG(REG_A4H, 0x06060009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0x7ae3e6a8U, 0xdb164439U, 0x029dadcdU, 0x3b66c147U);
                        }
                    }
                    else
                    {
                        HW_SCE_p_func101(0xeb62a22bU, 0x11ebd79dU, 0xe53d17e1U, 0xde4ad9d0U);
                    }

                    WR1_PROG(REG_94H, 0x00002c40U);
                    HW_SCE_p_func101(0x96833176U, 0x31d048d9U, 0xfc09aecdU, 0x95624404U);
                }

                WR1_PROG(REG_94H, 0x38008840U);
                WR1_PROG(REG_94H, 0x00000020U);
                WR1_PROG(REG_9CH, 0x00000080U);
                WR1_PROG(REG_40H, 0x00270000U);

                WR1_PROG(REG_40H, 0x00402000U);

                WR1_PROG(REG_94H, 0x00002c20U);

                HW_SCE_p_func101(0xd3c4b557U, 0x0a650c3fU, 0x9d4f9a0aU, 0xb1df0944U);
            }

            WR1_PROG(REG_94H, 0x38008820U);
            WR1_PROG(REG_94H, 0x00000004U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_94H, 0x00002c00U);

            HW_SCE_p_func101(0xfbadeb86U, 0x0de6df0bU, 0x0a08184eU, 0x9ea3f0aeU);
        }

        WR1_PROG(REG_94H, 0x38008800U);
        WR1_PROG(REG_94H, 0x00000003U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        WR1_PROG(REG_40H, 0x00402000U);

        WR1_PROG(REG_B0H, 0x0000941cU);
        WR1_PROG(REG_00H, 0x00c00031U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x001c000eU);
        WR1_PROG(REG_B8H, 0x00930000U);

        WR1_PROG(REG_A4H, 0x06060009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000941cU);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x001c0031U);
        WR1_PROG(REG_B8H, 0x003f0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0xec66a825U, 0x1d1edde6U, 0x4f3bb5dbU, 0xc1d0f8f5U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_94H, 0x00000800U);

            HW_SCE_p_func101(0x6a49ca30U, 0x271d4721U, 0x7c418d6bU, 0xefcc7fd2U);
        }
        else
        {
            HW_SCE_p_func100(0x715153b8U, 0x1de374b4U, 0x974057f7U, 0x5cf3b3a9U);

            WR1_PROG(REG_B4H, 0x001c0031U);
            WR1_PROG(REG_B8H, 0x00380007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x0000941cU);
            WR1_PROG(REG_00H, 0x00c0002dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

            WR1_PROG(REG_B4H, 0x001c0007U);
            WR1_PROG(REG_B8H, 0x00150000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00150038U);
            WR1_PROG(REG_B8H, 0x001c0007U);

            WR1_PROG(REG_A4H, 0x06060000U);
            WR1_PROG(REG_08H, 0x00020000U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            WR1_PROG(REG_B4H, 0x001c0023U);
            WR1_PROG(REG_B8H, 0x00380007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00930038U);
            WR1_PROG(REG_B8H, 0x00230000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x00380093U);
            WR1_PROG(REG_B8H, 0x00230000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0xdfff5711U, 0x770a7076U, 0xde241c28U, 0xe1b26512U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_94H, 0x00000800U);

                HW_SCE_p_func101(0x77da62c8U, 0xc0d35b10U, 0xdb899502U, 0x6938ab82U);
            }
            else
            {
                WR1_PROG(REG_94H, 0x0000b400U);
                WR1_PROG(REG_94H, 0x22852135U);

                HW_SCE_p_func101(0x17ba12e7U, 0xd737244dU, 0xdf2a0cfbU, 0x4d28c178U);
            }
        }
    }

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x22852135U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00A70000U);

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
