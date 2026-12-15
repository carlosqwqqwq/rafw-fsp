/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

void HW_SCE_p_func073 (const uint32_t ARG1[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;
    uint32_t kLoop = 0U;

    HW_SCE_p_func070(ARG1);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_B8H, 0x0000000aU);

    WR1_PROG(REG_A4H, 0x04040010U);

    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B0H, 0x0000141eU);
    WR1_PROG(REG_00H, 0x00c0001dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B4H, 0x001e000aU);
    WR1_PROG(REG_B8H, 0x00140000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x00690014U);
    WR1_PROG(REG_B8H, 0x00190000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x001e0069U);
    WR1_PROG(REG_B8H, 0x00190000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);
    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x006e0014U);
    WR1_PROG(REG_B8H, 0x00190000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    WR1_PROG(REG_B4H, 0x001e006eU);
    WR1_PROG(REG_B8H, 0x00190000U);

    WR1_PROG(REG_A4H, 0x0404000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_40H, 0x00210000U);

    HW_SCE_p_func100(0x8d5f0e0eU, 0xa09e5858U, 0x68cd64ccU, 0x631a99f5U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_94H, 0x00000800U);

        HW_SCE_p_func101(0x88b2f3fdU, 0xc62fd98cU, 0xdfdfbfcfU, 0xd715a9f5U);
    }
    else
    {
        HW_SCE_p_func100(0x73bfc38cU, 0x5f6da3ebU, 0xc2b4b488U, 0xe6412f41U);

        WR1_PROG(REG_B4H, 0x001e0014U);
        WR1_PROG(REG_B8H, 0x00190000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0019006eU);
        WR1_PROG(REG_B8H, 0x000f000aU);

        WR1_PROG(REG_A4H, 0x04040000U);
        WR1_PROG(REG_08H, 0x00020000U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);
        WR1_PROG(REG_40H, 0x00000d00U);

        WR1_PROG(REG_B4H, 0x005a000fU);
        WR1_PROG(REG_B8H, 0x0014000aU);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00001423U);
        WR1_PROG(REG_00H, 0x00c00021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x00230072U);
        WR1_PROG(REG_B8H, 0x000f0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0014000fU);
        WR1_PROG(REG_B8H, 0x000f000aU);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00140069U);
        WR1_PROG(REG_B8H, 0x0032000aU);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B8H, 0x00000005U);

        WR1_PROG(REG_A4H, 0x04040010U);

        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00230069U);
        WR1_PROG(REG_B8H, 0x000a0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00370076U);
        WR1_PROG(REG_B8H, 0x004b0005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0037007aU);
        WR1_PROG(REG_B8H, 0x00500005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00001414U);
        WR1_PROG(REG_00H, 0x00c0001dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x00140037U);
        WR1_PROG(REG_B8H, 0x00550005U);

        WR1_PROG(REG_A4H, 0x04040002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0023005fU);
        WR1_PROG(REG_B8H, 0x00280000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00230005U);
        WR1_PROG(REG_B8H, 0x002d0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00000415U);
        WR1_PROG(REG_00H, 0x00c00009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B0H, 0x0000041aU);
        WR1_PROG(REG_00H, 0x00c00009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        HW_SCE_p_func071(ARG1);

        WR1_PROG(REG_B4H, 0x00230019U);
        WR1_PROG(REG_B8H, 0x005a0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x0023001eU);
        WR1_PROG(REG_B8H, 0x005f0000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00230055U);
        WR1_PROG(REG_B8H, 0x00640000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x0000046fU);
        WR1_PROG(REG_00H, 0x00c00009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x004b005aU);
        WR1_PROG(REG_B8H, 0x00140000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x005a004bU);
        WR1_PROG(REG_B8H, 0x00140000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x0050005fU);
        WR1_PROG(REG_B8H, 0x00140000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        WR1_PROG(REG_B4H, 0x005f0050U);
        WR1_PROG(REG_B8H, 0x00140000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0xe867e89cU, 0x89687257U, 0x429002b3U, 0x27426f7fU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_B4H, 0x00550064U);
            WR1_PROG(REG_B8H, 0x00730005U);

            WR1_PROG(REG_A4H, 0x04040013U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            HW_SCE_p_func101(0x85fa90c8U, 0x35ac526dU, 0x070f8068U, 0xf737cff5U);
        }
        else
        {
            WR1_PROG(REG_B4H, 0x00000064U);
            WR1_PROG(REG_B8H, 0x0073002dU);

            WR1_PROG(REG_A4H, 0x04040014U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            HW_SCE_p_func101(0x61f83874U, 0x91ee79a6U, 0x1dd3862bU, 0x763de813U);
        }

        WR1_PROG(REG_B4H, 0x0023000fU);
        WR1_PROG(REG_B8H, 0x00370000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00190019U);
        WR1_PROG(REG_B8H, 0x00190000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x001e001eU);
        WR1_PROG(REG_B8H, 0x001e0000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00230023U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_94H, 0x00000800U);
        for(iLoop = 0U; iLoop < 2U; iLoop++)
        {
            WR1_PROG(REG_94H, 0x000008a5U);

            WR1_PROG(REG_94H, 0x38000c00U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            HW_SCE_p_func100(0x4342f344U, 0xaa4861e6U, 0x5f9331b3U, 0x973c3774U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_B0H, 0x00000834U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000835U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x0000082fU);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000830U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0xbafb210fU, 0x03c92c14U, 0x386de9b3U, 0x0bcdfe09U);
            }
            else
            {
                WR1_PROG(REG_B0H, 0x00000836U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000837U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000831U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4a0U);
                WR1_PROG(REG_94H, 0x00000008U);

                WR1_PROG(REG_B0H, 0x00000832U);
                WR1_PROG(REG_9CH, 0x80820005U);
                WR1_PROG(REG_00H, 0x03430009U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0x16dfe351U, 0x3c97cb43U, 0x7e3b0745U, 0xbffcb9f3U);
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

                    WR1_PROG(REG_B0H, 0x00001414U);
                    WR1_PROG(REG_00H, 0x00c0001dU);
                    WAIT_STS(REG_04H, 30, 0);
                    WR1_PROG(REG_40H, 0x00001800U);
                    WR1_PROG(REG_14H, 0x000000a5U);
                    WAIT_STS(REG_14H, 31, 1);
                    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                    WR1_PROG(REG_B4H, 0x00140019U);
                    WR1_PROG(REG_B8H, 0x000f0000U);

                    WR1_PROG(REG_A4H, 0x0404000aU);
                    WR1_PROG(REG_A0H, 0x20010001U);
                    WAIT_STS(REG_A8H, 0, 1);
                    WR1_PROG(REG_ACH, 0x00000001U);

                    WR1_PROG(REG_40H, 0x00a10000U);

                    WR1_PROG(REG_B4H, 0x00140023U);
                    WR1_PROG(REG_B8H, 0x000f0000U);

                    WR1_PROG(REG_A4H, 0x0404000aU);
                    WR1_PROG(REG_A0H, 0x20010001U);
                    WAIT_STS(REG_A8H, 0, 1);
                    WR1_PROG(REG_ACH, 0x00000001U);

                    WR1_PROG(REG_40H, 0x00a10000U);

                    HW_SCE_p_func100(0x6541cac8U, 0xfcd3ffc8U, 0x071ffa77U, 0xc71c8064U);
                    WR1_PROG(REG_40H, 0x00400000U);

                    if (CHCK_STS(REG_40H, 22, 1))
                    {
                        WR1_PROG(REG_B4H, 0x00000023U);
                        WR1_PROG(REG_B8H, 0x0023002dU);

                        WR1_PROG(REG_A4H, 0x04040014U);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);
                        WR1_PROG(REG_40H, 0x00000d00U);

                        HW_SCE_p_func101(0x5ec3e123U, 0x520b0a16U, 0x76981308U, 0x62389e41U);
                    }
                    else
                    {
                        HW_SCE_p_func101(0x1fa7615aU, 0x0a6b575fU, 0xad4276a8U, 0x8f398e22U);
                    }

                    WR1_PROG(REG_94H, 0x38000ca5U);
                    WR1_PROG(REG_9CH, 0x00000080U);
                    WR1_PROG(REG_40H, 0x00A70000U);

                    HW_SCE_p_func100(0xa2bf2998U, 0xff728e2aU, 0x78279615U, 0x2f73d119U);
                    WR1_PROG(REG_40H, 0x00400000U);

                    if (CHCK_STS(REG_40H, 22, 1))
                    {
                        HW_SCE_p_func100(0xcfc575bdU, 0x0386b14bU, 0xbc841ddcU, 0xf2904512U);

                        WR1_PROG(REG_B0H, 0x00001414U);
                        WR1_PROG(REG_00H, 0x00c00021U);
                        WAIT_STS(REG_04H, 30, 0);
                        WR1_PROG(REG_40H, 0x00001800U);

                        WR1_PROG(REG_94H, 0x00007c05U);
                        WR1_PROG(REG_40H, 0x00600000U);

                        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
                        {
                            WR1_PROG(REG_B4H, 0x0014004bU);
                            WR1_PROG(REG_B8H, 0x003c0000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140050U);
                            WR1_PROG(REG_B8H, 0x00410000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140055U);
                            WR1_PROG(REG_B8H, 0x00460000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0x55f94327U, 0xec619745U, 0xd6cf9516U, 0xf8740ae8U);
                        }
                        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
                        {
                            WR1_PROG(REG_B4H, 0x0014005aU);
                            WR1_PROG(REG_B8H, 0x003c0000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x0014005fU);
                            WR1_PROG(REG_B8H, 0x00410000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140064U);
                            WR1_PROG(REG_B8H, 0x00460000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0xc63dfc0cU, 0xf76748f4U, 0x9980928dU, 0x414e7297U);
                        }
                        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000003U)
                        {
                            WR1_PROG(REG_B4H, 0x00140069U);
                            WR1_PROG(REG_B8H, 0x003c0000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x0014006eU);
                            WR1_PROG(REG_B8H, 0x00410000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140073U);
                            WR1_PROG(REG_B8H, 0x00460000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0xfb0b771fU, 0xc39e155eU, 0xb62b14cdU, 0x70d0fda9U);
                        }

                        WR1_PROG(REG_B0H, 0x00001414U);
                        WR1_PROG(REG_00H, 0x00c0001dU);
                        WAIT_STS(REG_04H, 30, 0);
                        WR1_PROG(REG_40H, 0x00001800U);
                        WR1_PROG(REG_14H, 0x000000a5U);
                        WAIT_STS(REG_14H, 31, 1);
                        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                        WR1_PROG(REG_B4H, 0x00140019U);
                        WR1_PROG(REG_B8H, 0x000f0000U);

                        WR1_PROG(REG_A4H, 0x0404000aU);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);

                        WR1_PROG(REG_40H, 0x00a10000U);

                        WR1_PROG(REG_B4H, 0x00140023U);
                        WR1_PROG(REG_B8H, 0x000f0000U);

                        WR1_PROG(REG_A4H, 0x0404000aU);
                        WR1_PROG(REG_A0H, 0x20010001U);
                        WAIT_STS(REG_A8H, 0, 1);
                        WR1_PROG(REG_ACH, 0x00000001U);

                        WR1_PROG(REG_40H, 0x00a10000U);

                        HW_SCE_p_func100(0x17edd659U, 0x78741349U, 0xee114047U, 0xdb712c6bU);
                        WR1_PROG(REG_40H, 0x00400000U);

                        if (CHCK_STS(REG_40H, 22, 1))
                        {
                            WR1_PROG(REG_B4H, 0x0014003cU);
                            WR1_PROG(REG_B8H, 0x000f0000U);

                            WR1_PROG(REG_A4H, 0x0404000aU);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_40H, 0x00a10000U);

                            WR1_PROG(REG_B4H, 0x00140046U);
                            WR1_PROG(REG_B8H, 0x000f0000U);

                            WR1_PROG(REG_A4H, 0x0404000aU);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_40H, 0x00a10000U);

                            HW_SCE_p_func100(0x7071c276U, 0xb777fd6fU, 0xd5fca4b3U, 0xd15f5a6cU);
                            WR1_PROG(REG_40H, 0x00400000U);

                            if (CHCK_STS(REG_40H, 22, 1))
                            {
                                WR1_PROG(REG_B4H, 0x003c0019U);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x0019003cU);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x0041001eU);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x001e0041U);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x00460023U);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                WR1_PROG(REG_B4H, 0x00230046U);
                                WR1_PROG(REG_B8H, 0x000f0000U);

                                WR1_PROG(REG_A4H, 0x0404000aU);
                                WR1_PROG(REG_A0H, 0x20010001U);
                                WAIT_STS(REG_A8H, 0, 1);
                                WR1_PROG(REG_ACH, 0x00000001U);

                                WR1_PROG(REG_40H, 0x00210000U);

                                HW_SCE_p_func100(0xc64ca584U, 0xa902d9caU, 0x34b54ccfU, 0x16fd4ec6U);
                                WR1_PROG(REG_40H, 0x00400000U);

                                if (CHCK_STS(REG_40H, 22, 1))
                                {
                                    WR1_PROG(REG_B4H, 0x00460023U);
                                    WR1_PROG(REG_B8H, 0x00230005U);

                                    WR1_PROG(REG_A4H, 0x04040013U);
                                    WR1_PROG(REG_A0H, 0x20010001U);
                                    WAIT_STS(REG_A8H, 0, 1);
                                    WR1_PROG(REG_ACH, 0x00000001U);
                                    WR1_PROG(REG_40H, 0x00000d00U);

                                    HW_SCE_p_func101(0x2014dc60U, 0x4af2da8eU, 0x69350b74U, 0x8b59dc98U);
                                }
                                else
                                {
                                    WR1_PROG(REG_B4H, 0x00000023U);
                                    WR1_PROG(REG_B8H, 0x0023002dU);

                                    WR1_PROG(REG_A4H, 0x04040014U);
                                    WR1_PROG(REG_A0H, 0x20010001U);
                                    WAIT_STS(REG_A8H, 0, 1);
                                    WR1_PROG(REG_ACH, 0x00000001U);
                                    WR1_PROG(REG_40H, 0x00000d00U);

                                    HW_SCE_p_func101(0x61db6a8cU, 0x581c4126U, 0x1e629cbfU, 0xa4cc79f6U);
                                }
                            }
                            else
                            {
                                HW_SCE_p_func101(0x0a1983d7U, 0x4a4bcc61U, 0x3e22aaacU, 0x8baaf093U);
                            }
                        }
                        else
                        {
                            WR1_PROG(REG_B0H, 0x00001414U);
                            WR1_PROG(REG_00H, 0x00c00021U);
                            WAIT_STS(REG_04H, 30, 0);
                            WR1_PROG(REG_40H, 0x00001800U);

                            WR1_PROG(REG_B4H, 0x0014003cU);
                            WR1_PROG(REG_B8H, 0x00190000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140041U);
                            WR1_PROG(REG_B8H, 0x001e0000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            WR1_PROG(REG_B4H, 0x00140046U);
                            WR1_PROG(REG_B8H, 0x00230000U);

                            WR1_PROG(REG_A4H, 0x04040009U);
                            WR1_PROG(REG_A0H, 0x20010001U);
                            WAIT_STS(REG_A8H, 0, 1);
                            WR1_PROG(REG_ACH, 0x00000001U);

                            HW_SCE_p_func101(0x480fc393U, 0xaf4e094fU, 0x31224924U, 0xf4401ee8U);
                        }
                    }
                    else
                    {
                        HW_SCE_p_func101(0x0b7e72d9U, 0xcdbe85a4U, 0xc63aa175U, 0x09aa09bdU);
                    }

                    WR1_PROG(REG_94H, 0x00002c40U);
                    HW_SCE_p_func101(0xd304d776U, 0x9b4d927fU, 0x9cba768cU, 0x1a50ad18U);
                }

                WR1_PROG(REG_94H, 0x38008840U);
                WR1_PROG(REG_94H, 0x00000020U);
                WR1_PROG(REG_9CH, 0x00000080U);
                WR1_PROG(REG_40H, 0x00270000U);

                WR1_PROG(REG_40H, 0x00402000U);

                WR1_PROG(REG_94H, 0x00002c20U);

                HW_SCE_p_func101(0x33b52478U, 0x0e51cabeU, 0xff26b64cU, 0xd322efbbU);
            }

            WR1_PROG(REG_94H, 0x38008820U);
            WR1_PROG(REG_94H, 0x00000004U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            WR1_PROG(REG_40H, 0x00402000U);

            WR1_PROG(REG_94H, 0x00002c00U);

            HW_SCE_p_func101(0x5bfb9ff6U, 0x97520d8aU, 0xc58755abU, 0x6639f87bU);
        }

        WR1_PROG(REG_94H, 0x38008800U);
        WR1_PROG(REG_94H, 0x00000002U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        WR1_PROG(REG_40H, 0x00402000U);

        WR1_PROG(REG_B0H, 0x00001414U);
        WR1_PROG(REG_00H, 0x00c00021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_B4H, 0x0014000aU);
        WR1_PROG(REG_B8H, 0x00690000U);

        WR1_PROG(REG_A4H, 0x04040009U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B0H, 0x00001414U);
        WR1_PROG(REG_00H, 0x00c0001dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x00140023U);
        WR1_PROG(REG_B8H, 0x002d0000U);

        WR1_PROG(REG_A4H, 0x0404000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0xbf81f92aU, 0x7de4d21eU, 0x84aff9cbU, 0x3c4c34c4U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_94H, 0x00000800U);

            HW_SCE_p_func101(0xa2e37da8U, 0xb2cfd31cU, 0x2f68e510U, 0x92345e77U);
        }
        else
        {
            HW_SCE_p_func100(0xd0eb4242U, 0x0bdbecd2U, 0x455a455dU, 0xd5a75581U);

            WR1_PROG(REG_B4H, 0x00140023U);
            WR1_PROG(REG_B8H, 0x00280005U);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B0H, 0x00001414U);
            WR1_PROG(REG_00H, 0x00c0001dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

            WR1_PROG(REG_B4H, 0x00140005U);
            WR1_PROG(REG_B8H, 0x000f0000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x000f0028U);
            WR1_PROG(REG_B8H, 0x00140005U);

            WR1_PROG(REG_A4H, 0x04040000U);
            WR1_PROG(REG_08H, 0x00020000U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            WR1_PROG(REG_B4H, 0x00140019U);
            WR1_PROG(REG_B8H, 0x00280005U);

            WR1_PROG(REG_A4H, 0x04040002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00690028U);
            WR1_PROG(REG_B8H, 0x00190000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x00280069U);
            WR1_PROG(REG_B8H, 0x00190000U);

            WR1_PROG(REG_A4H, 0x0404000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0x48cb17ffU, 0x4560fee3U, 0xa6037328U, 0x748a1061U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_94H, 0x00000800U);

                HW_SCE_p_func101(0xf8f2ccabU, 0x1268d5f5U, 0x964a5005U, 0x19119159U);
            }
            else
            {
                WR1_PROG(REG_94H, 0x0000b400U);
                WR1_PROG(REG_94H, 0x4cbaf781U);

                HW_SCE_p_func101(0xc5b6edabU, 0xe8703f09U, 0x0fc8dc6dU, 0xfc07bcb5U);
            }
        }
    }

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x4cbaf781U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00A70000U);

    WR1_PROG(REG_94H, 0x00007c07U);
    WR1_PROG(REG_40H, 0x00602000U);
}
