/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSub (const uint32_t InData_CurveType[],
                                                const uint32_t InData_KeyMode[],
                                                const uint32_t InData_KeyIndex[],
                                                const uint32_t InData_Key[],
                                                const uint32_t InData_PubKey[],
                                                const uint32_t InData_DomainParam[],
                                                uint32_t       OutData_R[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x009b0001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_KeyMode[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x34abc66cU, 0x50c00b3dU, 0x6b93a5a4U, 0x3c2ea16aU);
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
        WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x4f4a9454U, 0xa3d7b052U, 0x73ac1b6fU, 0x267af140U);
        HW_SCE_p_func043();

        HW_SCE_p_func076();

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x92e53bd6U, 0x9fea7060U, 0xb373851bU, 0x61494d7dU);
        HW_SCE_p_func044();

        WR1_PROG(REG_14H, 0x00000bc1U);
        WR1_PROG(REG_D4H, 0x40000200U);
        WR1_PROG(REG_D0H, 0xf7009d07U);

        hw_sce_func_sub_writeby4words_blocking(&InData_KeyIndex[1], 12U);
        iLoop = 12U;

        WR1_PROG(REG_B0H, 0x00009446U);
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

        HW_SCE_p_func101(0x768aaa8cU, 0xa111bc18U, 0xe06ea231U, 0xffce0822U);
    }
    else
    {
        WR1_PROG(REG_14H, 0x00000bc5U);
        WR1_PROG(REG_B0H, 0x00009446U);
        WAIT_STS(REG_14H, 31, 1);
        WR12_ADDR(REG_2CH, &InData_Key[0]);

        HW_SCE_p_func101(0xd6c10488U, 0xea058659U, 0x12addaecU, 0xd1ef0bc0U);
    }

    HW_SCE_p_func100(0x290dbbb3U, 0x82ca4a78U, 0x5fec82c4U, 0x902fb101U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xe99a5403U, 0x2f62f66eU, 0x1c3a7855U, 0x0504cbdbU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
    }
    else
    {
        WR1_PROG(REG_B0H, 0x00009415U);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x00150046U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0x97264041U, 0xae50e02aU, 0xbf0d47e0U, 0x40ba2bfeU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x7fbb0727U, 0x19beddc5U, 0x47a44d2eU, 0xd3840d03U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_94H, 0x00003401U);

            HW_SCE_p_func027(InData_DomainParam);

            WR1_PROG(REG_B8H, 0x00000007U);

            WR1_PROG(REG_A4H, 0x06060010U);

            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_14H, 0x000017c5U);
            WR1_PROG(REG_B0H, 0x00009415U);
            WAIT_STS(REG_14H, 31, 1);
            WR12_ADDR(REG_2CH, &InData_PubKey[0]);

            WR1_PROG(REG_B0H, 0x0000941cU);
            WAIT_STS(REG_14H, 31, 1);
            WR12_ADDR(REG_2CH, &InData_PubKey[12]);

            WR1_PROG(REG_B4H, 0x004d0015U);
            WR1_PROG(REG_B8H, 0x00230007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x004d001cU);
            WR1_PROG(REG_B8H, 0x002a0007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00230023U);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00850015U);
            WR1_PROG(REG_B8H, 0x001c0007U);

            WR1_PROG(REG_A4H, 0x06060005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0023001cU);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x008c0015U);
            WR1_PROG(REG_B8H, 0x001c0007U);

            WR1_PROG(REG_A4H, 0x06060005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x002a002aU);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x001c0015U);
            WR1_PROG(REG_B8H, 0x00310000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x0015001cU);
            WR1_PROG(REG_B8H, 0x00310000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0xf672b1f1U, 0xc181afc9U, 0xa1d3cc63U, 0x741fbf31U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x2f5f4685U, 0x2f3ec419U, 0xa05e05c8U, 0x9e27e7dcU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_FAIL;
            }
            else
            {
                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0xc4a7dc71U, 0x68bb3906U, 0x98137048U, 0xff33a5b8U);
                HW_SCE_p_func089();

                HW_SCE_p_func100(0x02f99b08U, 0xca25ef2dU, 0x45ce98b8U, 0x90b2908cU);
                WR1_PROG(REG_40H, 0x00400000U);

                if (CHCK_STS(REG_40H, 22, 1))
                {
                    HW_SCE_p_func102(0x4feeafa2U, 0x2c657b33U, 0x10b53a5eU, 0xdc0008f8U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_ERR_CRYPTO_SCE_FAIL;
                }
                else
                {
                    HW_SCE_p_func100(0x1c1e2487U, 0xe0e7dd40U, 0xf689cb44U, 0x29969babU);
                    WR1_PROG(REG_B0H, 0x00009838U);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD12_ADDR(REG_2CH, &OutData_R[0]);

                    HW_SCE_p_func100(0xa9286729U, 0x6afb663fU, 0xa1a69e77U, 0x0c253ca9U);
                    WR1_PROG(REG_B0H, 0x0000983fU);
                    WR1_PROG(REG_08H, 0x00006032U);
                    WAIT_STS(REG_08H, 30, 1);
                    RD12_ADDR(REG_2CH, &OutData_R[12]);

                    HW_SCE_p_func102(0xe833b96dU, 0x031ca59cU, 0xc322b3f7U, 0x0af6fe51U);
                    WR1_PROG(REG_6CH, 0x00000040U);
                    WAIT_STS(REG_20H, 12, 0);

                    return FSP_SUCCESS;
                }
            }
        }
    }
}

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubStart (const uint32_t InData_CurveType[],
                                                     const uint32_t InData_KeyMode[],
                                                     const uint32_t InData_KeyIndex[],
                                                     const uint32_t InData_Key[],
                                                     const uint32_t InData_PubKey[],
                                                     const uint32_t InData_DomainParam[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x009b0001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_A0H, 0x20010000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_CurveType[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x00003420U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_KeyMode[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0x34abc66cU, 0x50c00b3dU, 0x6b93a5a4U, 0x3c2ea16aU);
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
        WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x4f4a9454U, 0xa3d7b052U, 0x73ac1b6fU, 0x267af140U);
        HW_SCE_p_func043();

        HW_SCE_p_func076();

        WR1_PROG(REG_14H, 0x000000a7U);
        WR1_PROG(REG_9CH, 0x800100e0U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
        WR1_PROG(REG_24H, 0x00000000U);

        HW_SCE_p_func101(0x92e53bd6U, 0x9fea7060U, 0xb373851bU, 0x61494d7dU);
        HW_SCE_p_func044();

        WR1_PROG(REG_14H, 0x00000bc1U);
        WR1_PROG(REG_D4H, 0x40000200U);
        WR1_PROG(REG_D0H, 0xf7009d07U);

        hw_sce_func_sub_writeby4words_blocking(&InData_KeyIndex[1], 12U);
        iLoop = 12U;

        WR1_PROG(REG_B0H, 0x00009446U);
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

        HW_SCE_p_func101(0x768aaa8cU, 0xa111bc18U, 0xe06ea231U, 0xffce0822U);
    }
    else
    {
        WR1_PROG(REG_14H, 0x00000bc5U);
        WR1_PROG(REG_B0H, 0x00009446U);
        WAIT_STS(REG_14H, 31, 1);
        WR12_ADDR(REG_2CH, &InData_Key[0]);

        HW_SCE_p_func101(0xd6c10488U, 0xea058659U, 0x12addaecU, 0xd1ef0bc0U);
    }

    HW_SCE_p_func100(0x290dbbb3U, 0x82ca4a78U, 0x5fec82c4U, 0x902fb101U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0xe99a5403U, 0x2f62f66eU, 0x1c3a7855U, 0x0504cbdbU);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_KEY_SET_FAIL;
    }
    else
    {
        WR1_PROG(REG_B0H, 0x00009415U);
        WR1_PROG(REG_00H, 0x00c0002dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_14H, 0x000000a5U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000001U));

        WR1_PROG(REG_B4H, 0x00150046U);
        WR1_PROG(REG_B8H, 0x00230000U);

        WR1_PROG(REG_A4H, 0x0606000aU);
        WR1_PROG(REG_A0H, 0x20010001U);
        WAIT_STS(REG_A8H, 0, 1);
        WR1_PROG(REG_ACH, 0x00000001U);

        WR1_PROG(REG_40H, 0x00210000U);

        HW_SCE_p_func100(0x97264041U, 0xae50e02aU, 0xbf0d47e0U, 0x40ba2bfeU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x7fbb0727U, 0x19beddc5U, 0x47a44d2eU, 0xd3840d03U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_94H, 0x00003401U);

            HW_SCE_p_func027(InData_DomainParam);

            WR1_PROG(REG_B8H, 0x00000007U);

            WR1_PROG(REG_A4H, 0x06060010U);

            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_14H, 0x000017c5U);
            WR1_PROG(REG_B0H, 0x00009415U);
            WAIT_STS(REG_14H, 31, 1);
            WR12_ADDR(REG_2CH, &InData_PubKey[0]);

            WR1_PROG(REG_B0H, 0x0000941cU);
            WAIT_STS(REG_14H, 31, 1);
            WR12_ADDR(REG_2CH, &InData_PubKey[12]);

            WR1_PROG(REG_B4H, 0x004d0015U);
            WR1_PROG(REG_B8H, 0x00230007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x004d001cU);
            WR1_PROG(REG_B8H, 0x002a0007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00230023U);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x00850015U);
            WR1_PROG(REG_B8H, 0x001c0007U);

            WR1_PROG(REG_A4H, 0x06060005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x0023001cU);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x008c0015U);
            WR1_PROG(REG_B8H, 0x001c0007U);

            WR1_PROG(REG_A4H, 0x06060005U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x002a002aU);
            WR1_PROG(REG_B8H, 0x00150007U);

            WR1_PROG(REG_A4H, 0x06060002U);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_B4H, 0x001c0015U);
            WR1_PROG(REG_B8H, 0x00310000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            WR1_PROG(REG_B4H, 0x0015001cU);
            WR1_PROG(REG_B8H, 0x00310000U);

            WR1_PROG(REG_A4H, 0x0606000aU);
            WR1_PROG(REG_A0H, 0x20010001U);
            WAIT_STS(REG_A8H, 0, 1);
            WR1_PROG(REG_ACH, 0x00000001U);

            WR1_PROG(REG_40H, 0x00210000U);

            HW_SCE_p_func100(0xf672b1f1U, 0xc181afc9U, 0xa1d3cc63U, 0x741fbf31U);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x2f5f4685U, 0x2f3ec419U, 0xa05e05c8U, 0x9e27e7dcU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_FAIL;
            }
            else
            {
                WR1_PROG(REG_14H, 0x000000a7U);
                WR1_PROG(REG_9CH, 0x800100e0U);
                WAIT_STS(REG_14H, 31, 1);
                WR1_PROG(REG_2CH, change_endian_long(0x0000009bU));
                WR1_PROG(REG_24H, 0x00000000U);

                HW_SCE_p_func101(0xc4a7dc71U, 0x68bb3906U, 0x98137048U, 0xff33a5b8U);

                return HW_SCE_p_func089_lp_start();
            }
        }
    }
}

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubWait0 (void)
{
    return HW_SCE_p_func089_lp_wait_0();
}

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubEnd (uint32_t OutData_R[])
{
    fsp_err_t err = HW_SCE_p_func089_lp_end();

    if (FSP_SUCCESS != err)
    {
        return err;
    }

    HW_SCE_p_func100(0x02f99b08U, 0xca25ef2dU, 0x45ce98b8U, 0x90b2908cU);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func102(0x4feeafa2U, 0x2c657b33U, 0x10b53a5eU, 0xdc0008f8U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        HW_SCE_p_func100(0x1c1e2487U, 0xe0e7dd40U, 0xf689cb44U, 0x29969babU);
        WR1_PROG(REG_B0H, 0x00009838U);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_R[0]);

        HW_SCE_p_func100(0xa9286729U, 0x6afb663fU, 0xa1a69e77U, 0x0c253ca9U);
        WR1_PROG(REG_B0H, 0x0000983fU);
        WR1_PROG(REG_08H, 0x00006032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_R[12]);

        HW_SCE_p_func102(0xe833b96dU, 0x031ca59cU, 0xc322b3f7U, 0x0af6fe51U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);

        return FSP_SUCCESS;
    }
}
