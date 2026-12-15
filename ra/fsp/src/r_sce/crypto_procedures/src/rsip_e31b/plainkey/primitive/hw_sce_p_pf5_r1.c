/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static const uint32_t * gsp_pf5_key_mode;
static const uint32_t * gsp_pf5_key_index;
static const uint32_t * gsp_pf5_key;
static const uint32_t * gsp_pf5_msg_dgst;

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSub (const uint32_t InData_CurveType[],
                                                const uint32_t InData_KeyMode[],
                                                const uint32_t InData_KeyIndex[],
                                                const uint32_t InData_Key[],
                                                const uint32_t InData_MsgDgst[],
                                                const uint32_t InData_DomainParam[],
                                                uint32_t       OutData_Signature[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00f50001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func027(InData_DomainParam);

    WR1_PROG(REG_B0H, 0x00009415U);
    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f501U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xc7ace4ebU, 0x8349d07dU, 0x484836b6U, 0x7b269661U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f502U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x09bf874cU, 0x0e130a3bU, 0x40a69854U, 0x584a9e85U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f503U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x49029a9bU, 0xc2d873f2U, 0x1ec43cb7U, 0xcdd8f1b6U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x00009438U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B0H, 0x00009423U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B4H, 0x0023000eU);
    WR1_PROG(REG_B8H, 0x001c0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B8H, 0x0000001cU);

    WR1_PROG(REG_A4H, 0x06060010U);

    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x00380015U);
    WR1_PROG(REG_B8H, 0x003f001cU);

    WR1_PROG(REG_A4H, 0x06060002U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x0038003fU);
    WR1_PROG(REG_B8H, 0x00460000U);

    WR1_PROG(REG_A4H, 0x06060009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    HW_SCE_p_func028(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x35bdee3dU, 0x3348c8b5U, 0x22a994ceU, 0x97480327U);
    HW_SCE_p_func089();

    HW_SCE_p_func100(0x33553f7cU, 0x55030ceaU, 0x8cafe36fU, 0x75207080U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x7c6c77aaU, 0xe71768f4U, 0xe0e829c5U, 0xa75ac7b6U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_B8H, 0x0000000eU);

        WR1_PROG(REG_A4H, 0x06060010U);

        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x007e0038U);
        WR1_PROG(REG_B8H, 0x003f000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_14H, 0x000000a5U);
        WR1_PROG(REG_B0H, 0x00009415U);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x0015003fU);
        WR1_PROG(REG_B8H, 0x0038000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00150038U);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0x19c77610U, 0x18438853U, 0xe2947b96U, 0x9e6b62daU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0xbedf74e6U, 0xcd948b1fU, 0xda78d528U, 0x4f093802U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            HW_SCE_p_func100(0xc02a242aU, 0x9975407fU, 0xd36a15eaU, 0x7363ed25U);
            WR1_PROG(REG_B0H, 0x0000941cU);
            WR1_PROG(REG_00H, 0x00c0002dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

            WR1_PROG(REG_B4H, 0x001c000eU);
            WR1_PROG(REG_B8H, 0x00150000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00150046U);
            WR1_PROG(REG_B8H, 0x001c000eU);

            WR1_PROG(REG_A4H, 0x06060000U);
            WR1_PROG(REG_08H, 0x00020000U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            WR1_PROG(REG_B4H, 0x007e001cU);
            WR1_PROG(REG_B8H, 0x0015000eU);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_14H, 0x00000bc5U);
            WR1_PROG(REG_B0H, 0x0000941cU);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[0]);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[4]);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[8]);

            WR1_PROG(REG_14H, 0x000000c7U);
            WR1_PROG(REG_9CH, 0x80010000U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_KeyMode[0]);
            WR1_PROG(REG_24H, 0x00000000U);

            WR1_PROG(REG_94H, 0x38000c00U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            HW_SCE_p_func100(0x7fdbf124U, 0xb11c90a0U, 0x12e8f3ecU, 0x920cd2a0U);
            WR1_PROG(REG_40H, 0x00400000U);
            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_14H, 0x000000c7U);
                WR1_PROG(REG_9CH, 0x800100c0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, InData_KeyIndex[0]);
                WR1_PROG(REG_24H, 0x00000000U);

                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0x1226a555U, 0x6fccd87aU, 0xb1a89ddbU, 0x70471a5fU);
                HW_SCE_p_func043();

                HW_SCE_p_func076();

                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0xfe7c60eeU, 0xe929aaa1U, 0x936dcf70U, 0x788f4f97U);
                HW_SCE_p_func044();

                WR1_PROG(REG_14H, 0x00000bc1U);
                WR1_PROG(REG_D4H, 0x40000200U);
                WR1_PROG(REG_D0H, 0xf7009d07U);

                hw_sce_func_sub_writeby4words_blocking(&InData_KeyIndex[1], 12U);
                iLoop = 12U;

                WR1_PROG(REG_B0H, 0x0000942aU);
                WR1_PROG(REG_00H, 0x00c10031U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_14H, 0x000003c1U);
                WR1_PROG(REG_D4H, 0x40000000U);
                WR1_PROG(REG_D0H, 0x07008d05U);
                WAIT_STS(REG_14H, 31, 1);
                WR4_ADDR(REG_2CH, &InData_KeyIndex[1 + iLoop]);

                WR1_PROG(REG_D0H, 0x9c100005U);
                WR1_PROG(REG_00H, 0x00410011U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0xae169cdeU, 0x3116609eU, 0x2de3149fU, 0xc2b76892U);
            }
            else
            {
                WR1_PROG(REG_14H, 0x00000bc5U);
                WR1_PROG(REG_B0H, 0x0000942aU);
                WAIT_STS(REG_14H, 31, 1);
                WR12_ADDR(REG_2CH, &InData_Key[0]);

                HW_SCE_p_func101(0xe48777c7U, 0xf85f3d07U, 0xd647c62bU, 0x973f8ed8U);
            }

            HW_SCE_p_func100(0xd2a807fbU, 0x2a65eed6U, 0x10e0e566U, 0x058b4becU);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x5ea1c8f6U, 0x133d9660U, 0x7dfa4eaeU, 0xe9f91b32U);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
            }
            else
            {
                WR1_PROG(REG_B4H, 0x007e002aU);
                WR1_PROG(REG_B8H, 0x0023000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x00380023U);
                WR1_PROG(REG_B8H, 0x002a000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x002a001cU);
                WR1_PROG(REG_B8H, 0x0023000eU);

                WR1_PROG(REG_A4H, 0x06060005U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x00230015U);
                WR1_PROG(REG_B8H, 0x002a000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B0H, 0x00009415U);
                WR1_PROG(REG_00H, 0x00c0002dU);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_14H, 0x000000a5U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                WR1_PROG(REG_B4H, 0x0015002aU);
                WR1_PROG(REG_B8H, 0x001c0000U);

                WR1_PROG(REG_A4H, 0x0606000aU);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_40H, 0x00210000U);

                HW_SCE_p_func100(0x14fc2e74U, 0xf56db8b4U, 0x6f301807U, 0x312f8f41U);
                WR1_PROG(REG_40H, 0x00400000U);

                if (CHCK_STS(REG_40H, 22, 1))
                {
                    HW_SCE_p_func102(0x6174116aU, 0x30c2ed5fU, 0x122e1d1eU, 0x47c9c229U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_ERR_CRYPTO_SCE_FAIL;
                }
                else
                {
                    HW_SCE_p_func100(0xa5009174U, 0x526eb547U, 0x2b6edf2cU, 0xa96567d7U);
                    WR1_PROG(REG_B0H, 0x00009838U);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[0]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[4]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[8]);

                    HW_SCE_p_func100(0xbc25f570U, 0xdadae73cU, 0x25162af9U, 0x51b4f319U);
                    WR1_PROG(REG_B0H, 0x0000982aU);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[12]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[16]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[20]);

                    HW_SCE_p_func102(0x40bf8f82U, 0x643c7939U, 0xffb812f1U, 0x0112fee1U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_SUCCESS;
                }
            }
        }
    }
}

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubStart (const uint32_t InData_CurveType[],
                                                     const uint32_t InData_KeyMode[],
                                                     const uint32_t InData_KeyIndex[],
                                                     const uint32_t InData_Key[],
                                                     const uint32_t InData_MsgDgst[],
                                                     const uint32_t InData_DomainParam[])
{
    gsp_pf5_key_mode  = InData_KeyMode;
    gsp_pf5_key_index = InData_KeyIndex;
    gsp_pf5_key       = InData_Key;
    gsp_pf5_msg_dgst  = InData_MsgDgst;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00f50001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func027(InData_DomainParam);

    WR1_PROG(REG_B0H, 0x00009415U);
    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x0000f501U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0xc7ace4ebU, 0x8349d07dU, 0x484836b6U, 0x7b269661U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f502U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x09bf874cU, 0x0e130a3bU, 0x40a69854U, 0x584a9e85U);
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
    WR1_PROG(REG_2CH, change_endian_long(0x0000f503U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x49029a9bU, 0xc2d873f2U, 0x1ec43cb7U, 0xcdd8f1b6U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));
    WR1_PROG(REG_00H, 0x00c10011U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_B0H, 0x00009438U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

    WR1_PROG(REG_B0H, 0x00009423U);
    WR1_PROG(REG_00H, 0x00c0002dU);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_14H, 0x000000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

    WR1_PROG(REG_B4H, 0x0023000eU);
    WR1_PROG(REG_B8H, 0x001c0000U);

    WR1_PROG(REG_A4H, 0x0606000aU);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_A0H, 0x20010000U);
    WR1_PROG(REG_B8H, 0x0000001cU);

    WR1_PROG(REG_A4H, 0x06060010U);

    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x00380015U);
    WR1_PROG(REG_B8H, 0x003f001cU);

    WR1_PROG(REG_A4H, 0x06060002U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    WR1_PROG(REG_B4H, 0x0038003fU);
    WR1_PROG(REG_B8H, 0x00460000U);

    WR1_PROG(REG_A4H, 0x06060009U);
    WR1_PROG(REG_A0H, 0x20010001U);
    WAIT_STS(REG_A8H, 0, 1);
    WR1_PROG(REG_ACH, 0x00000001U);

    HW_SCE_p_func028(InData_DomainParam);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x35bdee3dU, 0x3348c8b5U, 0x22a994ceU, 0x97480327U);

    return HW_SCE_p_func089_lp_start();
}

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubWait0 (void)
{
    return HW_SCE_p_func089_lp_wait_0();
}

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubEnd (uint32_t OutData_Signature[])
{
    const uint32_t * InData_KeyMode  = gsp_pf5_key_mode;
    const uint32_t * InData_KeyIndex = gsp_pf5_key_index;
    const uint32_t * InData_Key      = gsp_pf5_key;
    const uint32_t * InData_MsgDgst  = gsp_pf5_msg_dgst;

    uint32_t iLoop = 0U;

    fsp_err_t err = HW_SCE_p_func089_lp_end();

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    HW_SCE_p_func100(0x33553f7cU, 0x55030ceaU, 0x8cafe36fU, 0x75207080U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x7c6c77aaU, 0xe71768f4U, 0xe0e829c5U, 0xa75ac7b6U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_B8H, 0x0000000eU);

        WR1_PROG(REG_A4H, 0x06060010U);

        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x007e0038U);
        WR1_PROG(REG_B8H, 0x003f000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_14H, 0x000000a5U);
        WR1_PROG(REG_B0H, 0x00009415U);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x0015003fU);
        WR1_PROG(REG_B8H, 0x0038000eU);

        WR1_PROG(REG_A4H, 0x06060002U);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_B4H, 0x00150038U);
        WR1_PROG(REG_B8H, 0x001c0000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0x19c77610U, 0x18438853U, 0xe2947b96U, 0x9e6b62daU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0xbedf74e6U, 0xcd948b1fU, 0xda78d528U, 0x4f093802U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            HW_SCE_p_func100(0xc02a242aU, 0x9975407fU, 0xd36a15eaU, 0x7363ed25U);
            WR1_PROG(REG_B0H, 0x0000941cU);
            WR1_PROG(REG_00H, 0x00c0002dU);
            WAIT_STS(REG_04H, 30, 0);
            WR1_PROG(REG_40H, 0x00001800U);
            WR1_PROG(REG_14H, 0x000000a5U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, change_endian_long(0x00000002U));

            WR1_PROG(REG_B4H, 0x001c000eU);
            WR1_PROG(REG_B8H, 0x00150000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00150046U);
            WR1_PROG(REG_B8H, 0x001c000eU);

            WR1_PROG(REG_A4H, 0x06060000U);
            WR1_PROG(REG_08H, 0x00020000U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);
            WR1_PROG(REG_40H, 0x00000d00U);

            WR1_PROG(REG_B4H, 0x007e001cU);
            WR1_PROG(REG_B8H, 0x0015000eU);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_14H, 0x00000bc5U);
            WR1_PROG(REG_B0H, 0x0000941cU);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[0]);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[4]);
            WAIT_STS(REG_14H, 31, 1);
            WR4_ADDR(REG_2CH, &InData_MsgDgst[8]);

            WR1_PROG(REG_14H, 0x000000c7U);
            WR1_PROG(REG_9CH, 0x80010000U);
            WAIT_STS(REG_14H, 31, 1);
            WR1_PROG(REG_2CH, InData_KeyMode[0]);
            WR1_PROG(REG_24H, 0x00000000U);

            WR1_PROG(REG_94H, 0x38000c00U);
            WR1_PROG(REG_9CH, 0x00000080U);
            WR1_PROG(REG_40H, 0x00270000U);

            HW_SCE_p_func100(0x7fdbf124U, 0xb11c90a0U, 0x12e8f3ecU, 0x920cd2a0U);
            WR1_PROG(REG_40H, 0x00400000U);
            if (CHCK_STS(REG_40H, 22, 1))
            {
                WR1_PROG(REG_14H, 0x000000c7U);
                WR1_PROG(REG_9CH, 0x800100c0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, InData_KeyIndex[0]);
                WR1_PROG(REG_24H, 0x00000000U);

                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0x1226a555U, 0x6fccd87aU, 0xb1a89ddbU, 0x70471a5fU);
                HW_SCE_p_func043();

                HW_SCE_p_func076();

                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x000000f5U));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0xfe7c60eeU, 0xe929aaa1U, 0x936dcf70U, 0x788f4f97U);
                HW_SCE_p_func044();

                WR1_PROG(REG_14H, 0x00000bc1U);
                WR1_PROG(REG_D4H, 0x40000200U);
                WR1_PROG(REG_D0H, 0xf7009d07U);

                hw_sce_func_sub_writeby4words_blocking(&InData_KeyIndex[1], 12U);
                iLoop = 12U;

                WR1_PROG(REG_B0H, 0x0000942aU);
                WR1_PROG(REG_00H, 0x00c10031U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_14H, 0x000003c1U);
                WR1_PROG(REG_D4H, 0x40000000U);
                WR1_PROG(REG_D0H, 0x07008d05U);
                WAIT_STS(REG_14H, 31, 1);
                WR4_ADDR(REG_2CH, &InData_KeyIndex[1 + iLoop]);

                WR1_PROG(REG_D0H, 0x9c100005U);
                WR1_PROG(REG_00H, 0x00410011U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                HW_SCE_p_func101(0xae169cdeU, 0x3116609eU, 0x2de3149fU, 0xc2b76892U);
            }
            else
            {
                WR1_PROG(REG_14H, 0x00000bc5U);
                WR1_PROG(REG_B0H, 0x0000942aU);
                WAIT_STS(REG_14H, 31, 1);
                WR12_ADDR(REG_2CH, &InData_Key[0]);

                HW_SCE_p_func101(0xe48777c7U, 0xf85f3d07U, 0xd647c62bU, 0x973f8ed8U);
            }

            HW_SCE_p_func100(0xd2a807fbU, 0x2a65eed6U, 0x10e0e566U, 0x058b4becU);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x5ea1c8f6U, 0x133d9660U, 0x7dfa4eaeU, 0xe9f91b32U);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
            }
            else
            {
                WR1_PROG(REG_B4H, 0x007e002aU);
                WR1_PROG(REG_B8H, 0x0023000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x00380023U);
                WR1_PROG(REG_B8H, 0x002a000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x002a001cU);
                WR1_PROG(REG_B8H, 0x0023000eU);

                WR1_PROG(REG_A4H, 0x06060005U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B4H, 0x00230015U);
                WR1_PROG(REG_B8H, 0x002a000eU);

                WR1_PROG(REG_A4H, 0x06060002U);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_B0H, 0x00009415U);
                WR1_PROG(REG_00H, 0x00c0002dU);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);
                WR1_PROG(REG_14H, 0x000000a5U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

                WR1_PROG(REG_B4H, 0x0015002aU);
                WR1_PROG(REG_B8H, 0x001c0000U);

                WR1_PROG(REG_A4H, 0x0606000aU);
                WR1_PROG(REG_A0H, 0x20010001U);
                WAIT_STS(REG_A8H, 0, 1);
                WR1_PROG(REG_ACH, 0x00000001U);

                WR1_PROG(REG_40H, 0x00210000U);

                HW_SCE_p_func100(0x14fc2e74U, 0xf56db8b4U, 0x6f301807U, 0x312f8f41U);
                WR1_PROG(REG_40H, 0x00400000U);

                if (CHCK_STS(REG_40H, 22, 1))
                {
                    HW_SCE_p_func102(0x6174116aU, 0x30c2ed5fU, 0x122e1d1eU, 0x47c9c229U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_ERR_CRYPTO_SCE_FAIL;
                }
                else
                {
                    HW_SCE_p_func100(0xa5009174U, 0x526eb547U, 0x2b6edf2cU, 0xa96567d7U);
                    WR1_PROG(REG_B0H, 0x00009838U);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[0]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[4]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[8]);

                    HW_SCE_p_func100(0xbc25f570U, 0xdadae73cU, 0x25162af9U, 0x51b4f319U);
                    WR1_PROG(REG_B0H, 0x0000982aU);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[12]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[16]);
                    WAIT_STS(REG_08H, 30, 1);
                    RD4_ADDR(REG_2CH, &OutData_Signature[20]);

                    HW_SCE_p_func102(0x40bf8f82U, 0x643c7939U, 0xffb812f1U, 0x0112fee1U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_SUCCESS;
                }
            }
        }
    }
}
