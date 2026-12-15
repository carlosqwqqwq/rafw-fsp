/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_primitive.h"
#include "r_rsip_reg.h"
#include "r_rsip_util.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pe1 (const uint32_t InData_Sel_KeyType[],
                       const uint32_t InData_Certificate[],
                       const uint32_t InData_CertificateLength[],
                       const uint32_t InData_CertificatePubKey[],
                       const uint32_t InData_EncCertificateInfo[],
                       uint32_t       OutData_KeyIndex[])
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00e10001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010000U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Sel_KeyType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x3420a800U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000005U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xc615df14U), bswap_32big(0x5080c5cfU), bswap_32big(0x45fd4f75U), bswap_32big(0x99f9ad81U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xeea63a11U), bswap_32big(0xabb37724U), bswap_32big(0xe2e92cc3U), bswap_32big(0xfd676ebaU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x3000a800U);
        WR1_PROG(REG_0094H, 0x00000007U);
        WR1_PROG(REG_0094H, 0x00010020U);
        WR1_PROG(REG_0094H, 0x0000b400U);
        WR1_PROG(REG_0094H, 0x00000007U);
        WR1_PROG(REG_0094H, 0x00000080U);

        WR1_PROG(REG_0014H, 0x000000c7U);
        WR1_PROG(REG_009CH, 0x800100c0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, InData_EncCertificateInfo[0]);
        WR1_PROG(REG_0024H, 0x00000000U);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x0000e101U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x52553b81U), bswap_32big(0xdfbf1071U), bswap_32big(0xda7b3c7fU), bswap_32big(0x2c04308aU));
        r_rsip_func243();

        WR1_PROG(REG_0094H, 0x38008800U);
        WR1_PROG(REG_0094H, 0x00000003U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0094H, 0x38008800U);
        WR1_PROG(REG_0094H, 0x00000006U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0xc4278dd3U), bswap_32big(0xee005c6aU), bswap_32big(0xfbe3f53dU), bswap_32big(0x20a2e699U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x01bed25dU);

            WR1_PROG(REG_0094H, 0x0000b460U);
            WR1_PROG(REG_0094H, 0x00000008U);

            WR1_PROG(REG_00B0H, 0x00001404U);

            r_rsip_func101(bswap_32big(0x6b97adf5U), bswap_32big(0x3e86d199U), bswap_32big(0x81a356a9U), bswap_32big(0x8149651cU));
        }
        else
        {
            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x01a7f00bU);

            WR1_PROG(REG_0094H, 0x0000b460U);
            WR1_PROG(REG_0094H, 0x0000000cU);

            WR1_PROG(REG_00B0H, 0x00009406U);

            r_rsip_func101(bswap_32big(0xd0e63edcU), bswap_32big(0x5d314396U), bswap_32big(0xa50dc9e8U), bswap_32big(0x3352e711U));
        }

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x0000e101U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x0647d83aU), bswap_32big(0xc81d065fU), bswap_32big(0x2b47287dU), bswap_32big(0xf7e518deU));
        r_rsip_func144();

        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x08000044U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_0014H, 0x000000a1U);
        WR1_PROG(REG_00D0H, 0x08000054U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

        WR1_PROG(REG_0094H, 0x00000884U);

        WR1_PROG(REG_0094H, 0x0000b440U);
        WR1_PROG(REG_0094H, 0x00000010U);
        WR1_PROG(REG_0094H, 0x00003c62U);

        r_rsip_func100(bswap_32big(0x3669be8fU), bswap_32big(0xf62bbc0bU), bswap_32big(0x394974e3U), bswap_32big(0x18f68df2U));
        WR1_PROG(REG_009CH, 0x81010060U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        for (iLoop = 0U; iLoop < S_RAM[0]; )
        {
            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x40000000U);
            WR1_PROG(REG_00D0H, 0xf7008d05U);
            WAIT_STS(REG_0014H, 31, 1);
            WR4_ADDR(REG_002CH, &InData_EncCertificateInfo[1 + iLoop]);

            WR1_PROG(REG_0000H, 0x00c10011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0094H, 0x0000a480U);
            WR1_PROG(REG_0094H, 0x00000004U);

            r_rsip_func101(bswap_32big(0x16428f9aU), bswap_32big(0x547cb9c7U), bswap_32big(0xf72e0e34U), bswap_32big(0xe0f45ef5U));
            iLoop = iLoop + 4U;
        }

        WR1_PROG(REG_0094H, 0x38000864U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0040H, 0x00402000U);

        WR1_PROG(REG_0014H, 0x000003c1U);
        WR1_PROG(REG_00D4H, 0x40000000U);
        WR1_PROG(REG_00D0H, 0x07008d05U);
        WAIT_STS(REG_0014H, 31, 1);
        WR4_ADDR(REG_002CH, &InData_EncCertificateInfo[1 + iLoop]);

        WR1_PROG(REG_00D0H, 0x9c100005U);
        WR1_PROG(REG_0000H, 0x00410011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        r_rsip_func100(bswap_32big(0x507efc16U), bswap_32big(0x1ca2a9ddU), bswap_32big(0x7f798b6fU), bswap_32big(0x122900baU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0xd8cf0207U), bswap_32big(0xfe284bc3U), bswap_32big(0xe6e34085U), bswap_32big(0x54634ecdU));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            WR1_PROG(REG_0014H, 0x000000c7U);
            WR1_PROG(REG_009CH, 0x80010040U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_CertificateLength[0]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0014H, 0x000003c7U);
            WR1_PROG(REG_009CH, 0x80040060U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_CertificatePubKey[0]);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_CertificatePubKey[1]);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_CertificatePubKey[2]);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_CertificatePubKey[3]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0094H, 0x0000b420U);
            WR1_PROG(REG_0094H, 0x00000014U);
            WR1_PROG(REG_0094H, 0x00003c01U);

            WR1_PROG(REG_00F0H, 0x00000001U);

            WR1_PROG(REG_0094H, 0x000008e7U);

            WR1_PROG(REG_0094H, 0x38008800U);
            WR1_PROG(REG_0094H, 0x00000003U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0094H, 0x38008800U);
            WR1_PROG(REG_0094H, 0x00000006U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            r_rsip_func100(bswap_32big(0xc86e991dU), bswap_32big(0x28f2bfd0U), bswap_32big(0x173b27beU), bswap_32big(0x3db1f06fU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_00F4H, 0x00000050U);

                WR1_PROG(REG_0094H, 0x0000b400U);
                WR1_PROG(REG_0094H, 0x0000001fU);

                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x0000001fU);

                r_rsip_func101(bswap_32big(0x0117a853U), bswap_32big(0x64585472U), bswap_32big(0x6f81d98cU), bswap_32big(0x84877eb4U));
            }
            else
            {
                WR1_PROG(REG_00F4H, 0x000000a0U);

                WR1_PROG(REG_0094H, 0x0000b400U);
                WR1_PROG(REG_0094H, 0x0000002fU);

                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x0000002fU);

                r_rsip_func101(bswap_32big(0x8585cde3U), bswap_32big(0x7f11fd55U), bswap_32big(0x77ec8b5dU), bswap_32big(0xa65e060cU));
            }

            WR1_PROG(REG_0094H, 0x3c0028a6U);
            WR1_PROG(REG_0094H, 0x1000d0e0U);

            WR1_PROG(REG_0094H, 0x00002425U);
            WR1_PROG(REG_0094H, 0x08002826U);
            WR1_PROG(REG_0094H, 0x2000d0e0U);

            WR1_PROG(REG_0094H, 0x3c002864U);
            WR1_PROG(REG_0094H, 0x1000d0e0U);

            WR1_PROG(REG_0094H, 0x3c002885U);
            WR1_PROG(REG_0094H, 0x1000d0e0U);

            WR1_PROG(REG_0094H, 0x00002403U);
            WR1_PROG(REG_0094H, 0x08002804U);
            WR1_PROG(REG_0094H, 0x2000d0e0U);

            WR1_PROG(REG_0094H, 0x3c0028c2U);
            WR1_PROG(REG_0094H, 0x1000d0e0U);

            WR1_PROG(REG_0094H, 0x38000ce7U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x6c73a429U), bswap_32big(0xb5bec5c4U), bswap_32big(0xf174052eU), bswap_32big(0x2a626081U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x993d88a3U), bswap_32big(0x8cef0255U), bswap_32big(0x8ac6c6e1U), bswap_32big(0x01909e01U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                r_rsip_func100(bswap_32big(0xb99ca19aU), bswap_32big(0x178c2145U), bswap_32big(0xba5b482eU), bswap_32big(0xcc3c6f3cU));
                WR1_PROG(REG_0094H, 0x00000800U);
                WR1_PROG(REG_0094H, 0x00003422U);

                WR1_PROG(REG_0094H, 0x01836c01U);
                WR1_PROG(REG_0094H, 0x00036c21U);

                WR1_PROG(REG_009CH, 0x81020000U);
                WR1_PROG(REG_0008H, 0x0000500aU);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0 + 1]);
                S_RAM[0 + 1] = bswap_32big(S_RAM[0 + 1]);

                r_rsip_func100(bswap_32big(0x176f6be9U), bswap_32big(0xd456e0f0U), bswap_32big(0x5cc08149U), bswap_32big(0xe1c495e6U));
                WR1_PROG(REG_0014H, 0x00000040U);
                WR1_PROG(REG_0104H, S_RAM[0]);
                WR1_PROG(REG_0014H, 0x00000040U);
                WR1_PROG(REG_0100H, S_RAM[0 + 1]);

                WR1_PROG(REG_0094H, 0x00003403U);
                WR1_PROG(REG_0094H, 0x00046800U);
                WR1_PROG(REG_0094H, 0x00026c00U);

                WR1_PROG(REG_009CH, 0x81010000U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                WR1_PROG(REG_0094H, 0x00000821U);

                WAIT_STS(REG_0118H, 0, 1);

                for (iLoop = 0U; iLoop < S_RAM[0]; )
                {
                    WR1_PROG(REG_0014H, 0x000003c4U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR4_ADDR(REG_002CH, &InData_Certificate[iLoop]);

                    WR1_PROG(REG_0094H, 0x0000a420U);
                    WR1_PROG(REG_0094H, 0x00000004U);

                    r_rsip_func101(bswap_32big(0x4bae3fbcU), bswap_32big(0x107c185fU), bswap_32big(0xc5c626fcU), bswap_32big(0xd7981e4dU));
                    iLoop = iLoop + 4U;
                }

                r_rsip_func100(bswap_32big(0xd89944dcU), bswap_32big(0x92f86566U), bswap_32big(0xbcaaf4b4U), bswap_32big(0xb36fdf77U));

                WR1_PROG(REG_0094H, 0x38000801U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x00003402U);
                WR1_PROG(REG_0094H, 0x0000a400U);
                WR1_PROG(REG_0094H, 0x00000003U);
                WR1_PROG(REG_0094H, 0x00026800U);

                WR1_PROG(REG_009CH, 0x81010000U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                WR1_PROG(REG_0094H, 0x000034e1U);
                WR1_PROG(REG_0094H, 0x00026ce7U);

                WR1_PROG(REG_0094H, 0x00003040U);

                WR1_PROG(REG_0094H, 0x00000884U);
                WR1_PROG(REG_0094H, 0x00003c04U);

                WR1_PROG(REG_0094H, 0x0000b480U);
                WR1_PROG(REG_0094H, 0x00000014U);
                WR1_PROG(REG_0094H, 0x00003804U);

                WR1_PROG(REG_0094H, 0x38008800U);
                WR1_PROG(REG_0094H, 0x00000003U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0094H, 0x38008800U);
                WR1_PROG(REG_0094H, 0x00000006U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                r_rsip_func100(bswap_32big(0x95b95cb5U), bswap_32big(0x3922b3f1U), bswap_32big(0x153658a6U), bswap_32big(0x55aacc3fU));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_00B0H, 0x0000340eU);

                    for (iLoop = iLoop; iLoop < S_RAM[0]; iLoop++)
                    {
                        WR1_PROG(REG_0014H, 0x000000c7U);
                        WR1_PROG(REG_009CH, 0x800100c0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, InData_Certificate[iLoop]);
                        WR1_PROG(REG_0024H, 0x00000000U);

                        WR1_PROG(REG_0094H, 0x0000b480U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00003c24U);

                        WR1_PROG(REG_0094H, 0x00000821U);

                        for (jLoop = 0U; jLoop < 4U; jLoop++)
                        {
                            WR1_PROG(REG_0094H, 0x00002c20U);

                            WR1_PROG(REG_0094H, 0x01886c06U);
                            WR1_PROG(REG_0094H, 0x00086cc6U);

                            WR1_PROG(REG_0094H, 0x00003485U);
                            WR1_PROG(REG_0094H, 0x0000a480U);
                            WR1_PROG(REG_0094H, 0x0000001fU);

                            WR1_PROG(REG_0094H, 0x3c0028e5U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0xc96dc7efU), bswap_32big(0x970065d8U), bswap_32big(0xdb393543U), bswap_32big(0x6fc4946fU));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_0094H, 0x3c002887U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0xdadcb606U), bswap_32big(0x54170a32U), bswap_32big(0x23848b4fU), bswap_32big(0xdb069238U));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_009CH, 0x81010000U);
                                    WR1_PROG(REG_0000H, 0x1009000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x10c90005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    r_rsip_func101(bswap_32big(0xfe6ca211U), bswap_32big(0xff9b1ed7U), bswap_32big(0x2032d424U), bswap_32big(0x20643609U));
                                }

                                r_rsip_func101(bswap_32big(0x6633d4daU), bswap_32big(0x84cb871eU), bswap_32big(0x34b8bd53U), bswap_32big(0x4527935aU));
                            }

                            WR1_PROG(REG_0094H, 0x00003483U);
                            WR1_PROG(REG_0094H, 0x0000a480U);
                            WR1_PROG(REG_0094H, 0x0000001fU);

                            WR1_PROG(REG_0094H, 0x3c0028e3U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0x64063245U), bswap_32big(0x4eb3eee4U), bswap_32big(0xfb65d6f1U), bswap_32big(0x175e5f40U));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_0094H, 0x3c002887U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0x40f29092U), bswap_32big(0x7bd7d5e7U), bswap_32big(0x1881fec6U), bswap_32big(0xf720fed1U));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_009CH, 0x81010000U);
                                    WR1_PROG(REG_0000H, 0x1009000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x10c90005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    r_rsip_func101(bswap_32big(0xdab39114U), bswap_32big(0x417c3866U), bswap_32big(0xc858d2c3U), bswap_32big(0x55a9afd1U));
                                }

                                r_rsip_func101(bswap_32big(0x7167eb3bU), bswap_32big(0x165a2461U), bswap_32big(0xd46c6fd6U), bswap_32big(0x60754c32U));
                            }

                            WR1_PROG(REG_0094H, 0x3c002847U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0xab971fcaU), bswap_32big(0x458b0ea9U), bswap_32big(0x185f8c71U), bswap_32big(0x58e5f35aU));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_009CH, 0x81010000U);
                                WR1_PROG(REG_0000H, 0x1009000dU);
                                WAIT_STS(REG_0004H, 30, 0);
                                WR1_PROG(REG_0040H, 0x00001800U);
                                WR1_PROG(REG_0000H, 0x11490005U);
                                WAIT_STS(REG_0004H, 30, 0);
                                WR1_PROG(REG_0040H, 0x00001800U);

                                r_rsip_func101(bswap_32big(0xaf263ed0U), bswap_32big(0x3acb10d2U), bswap_32big(0x4a1d8048U), bswap_32big(0x9bdc6e24U));
                            }

                            WR1_PROG(REG_0094H, 0x00002ce0U);

                            r_rsip_func101(bswap_32big(0x1effc9d6U), bswap_32big(0x0a94cf47U), bswap_32big(0x220a7528U), bswap_32big(0x0a3177eeU));
                        }

                        WR1_PROG(REG_0094H, 0x38008820U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);
                        WR1_PROG(REG_0040H, 0x00402000U);

                        WR1_PROG(REG_0094H, 0x0000b480U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00003824U);

                        WR1_PROG(REG_0094H, 0x00002c20U);

                        r_rsip_func101(bswap_32big(0xcc8c644cU), bswap_32big(0xb6cc5fccU), bswap_32big(0x6151af46U), bswap_32big(0x663fcca3U));
                    }

                    r_rsip_func101(bswap_32big(0xabc60f91U), bswap_32big(0xbf90fccbU), bswap_32big(0xa4aafa27U), bswap_32big(0xd8464c93U));
                }
                else
                {
                    WR1_PROG(REG_00B0H, 0x0000b412U);

                    for (iLoop = iLoop; iLoop < S_RAM[0]; iLoop++)
                    {
                        WR1_PROG(REG_0014H, 0x000000c7U);
                        WR1_PROG(REG_009CH, 0x800100c0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, InData_Certificate[iLoop]);
                        WR1_PROG(REG_0024H, 0x00000000U);

                        WR1_PROG(REG_0094H, 0x0000b480U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00003c24U);

                        WR1_PROG(REG_0094H, 0x00000821U);

                        for (jLoop = 0U; jLoop < 4U; jLoop++)
                        {
                            WR1_PROG(REG_0094H, 0x00002c20U);

                            WR1_PROG(REG_0094H, 0x01886c06U);
                            WR1_PROG(REG_0094H, 0x00086cc6U);

                            WR1_PROG(REG_0094H, 0x00003485U);
                            WR1_PROG(REG_0094H, 0x0000a480U);
                            WR1_PROG(REG_0094H, 0x0000002fU);

                            WR1_PROG(REG_0094H, 0x3c0028e5U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0x615bd342U), bswap_32big(0xbd63fb5bU), bswap_32big(0x27e83016U), bswap_32big(0xac988bd7U));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_0094H, 0x3c002887U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0xa5ed1ae4U), bswap_32big(0x2b1a62ceU), bswap_32big(0xdc1406deU), bswap_32big(0xe6dc42ceU));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_009CH, 0x81010000U);
                                    WR1_PROG(REG_0000H, 0x1009000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x10c90005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    r_rsip_func101(bswap_32big(0x9b1b23b2U), bswap_32big(0x31912c33U), bswap_32big(0xcf1ee1feU), bswap_32big(0xd687f448U));
                                }

                                r_rsip_func101(bswap_32big(0x1c3fcffaU), bswap_32big(0x7f55318eU), bswap_32big(0xea4f28c6U), bswap_32big(0xe93520ebU));
                            }

                            WR1_PROG(REG_0094H, 0x00003483U);
                            WR1_PROG(REG_0094H, 0x0000a480U);
                            WR1_PROG(REG_0094H, 0x0000002fU);

                            WR1_PROG(REG_0094H, 0x3c0028e3U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0x005f59f5U), bswap_32big(0xe3112855U), bswap_32big(0xe90547d1U), bswap_32big(0x361a7a90U));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_0094H, 0x3c002887U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0x919b98edU), bswap_32big(0xa08ce103U), bswap_32big(0x77425ce9U), bswap_32big(0x2440f802U));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_009CH, 0x81010000U);
                                    WR1_PROG(REG_0000H, 0x1009000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x10c90005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    r_rsip_func101(bswap_32big(0x0e07d8c7U), bswap_32big(0x56346457U), bswap_32big(0x5ac9345aU), bswap_32big(0xab99b8fbU));
                                }

                                r_rsip_func101(bswap_32big(0x472d09c3U), bswap_32big(0x552b02afU), bswap_32big(0x6738d5d9U), bswap_32big(0xc131bcceU));
                            }

                            WR1_PROG(REG_0094H, 0x3c002847U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0xaa048bddU), bswap_32big(0x3a9a3c2eU), bswap_32big(0x7a32167eU), bswap_32big(0xf7eeb6e9U));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_009CH, 0x81010000U);
                                WR1_PROG(REG_0000H, 0x1009000dU);
                                WAIT_STS(REG_0004H, 30, 0);
                                WR1_PROG(REG_0040H, 0x00001800U);
                                WR1_PROG(REG_0000H, 0x11490005U);
                                WAIT_STS(REG_0004H, 30, 0);
                                WR1_PROG(REG_0040H, 0x00001800U);

                                r_rsip_func101(bswap_32big(0x432b1fe0U), bswap_32big(0x836424bfU), bswap_32big(0xcb1d844aU), bswap_32big(0x3cc15074U));
                            }

                            WR1_PROG(REG_0094H, 0x00002ce0U);

                            r_rsip_func101(bswap_32big(0x9799618eU), bswap_32big(0xfc8652e2U), bswap_32big(0xf1a27cd7U), bswap_32big(0x6b0ad197U));
                        }

                        WR1_PROG(REG_0094H, 0x38008820U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);
                        WR1_PROG(REG_0040H, 0x00402000U);

                        WR1_PROG(REG_0094H, 0x0000b480U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00003824U);

                        WR1_PROG(REG_0094H, 0x00002c20U);

                        r_rsip_func101(bswap_32big(0xada804e5U), bswap_32big(0xf47889cbU), bswap_32big(0x68a07580U), bswap_32big(0x932f767eU));
                    }

                    r_rsip_func101(bswap_32big(0x8494fd2aU), bswap_32big(0xa60bb05aU), bswap_32big(0xffe752f2U), bswap_32big(0xc54fcebdU));
                }

                WR1_PROG(REG_0094H, 0x00000884U);
                WR1_PROG(REG_0094H, 0x00003804U);

                WR1_PROG(REG_0094H, 0x38000801U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x00002c40U);

                r_rsip_func100(bswap_32big(0xb1653c2fU), bswap_32big(0x1ce64eb9U), bswap_32big(0x9f0029a9U), bswap_32big(0x4fa00dd1U));
                WR1_PROG(REG_0094H, 0x00003402U);
                WR1_PROG(REG_0094H, 0x00008c00U);
                WR1_PROG(REG_0094H, 0x00000003U);

                WR1_PROG(REG_0094H, 0x0000b440U);
                WR1_PROG(REG_0094H, 0x00000004U);
                WR1_PROG(REG_0094H, 0x00002840U);
                WR1_PROG(REG_0094H, 0x00008c40U);
                WR1_PROG(REG_0094H, 0x00000003U);

                WR1_PROG(REG_009CH, 0x81010040U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                WR1_PROG(REG_0094H, 0x000008a5U);

                WR1_PROG(REG_0094H, 0x00000863U);

                for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                {
                    WR1_PROG(REG_009CH, 0x81010060U);
                    WR1_PROG(REG_0000H, 0x11490005U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);
                    WR1_PROG(REG_0000H, 0x1009000dU);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0094H, 0x00086c63U);

                    WR1_PROG(REG_0094H, 0x00002ca0U);

                    r_rsip_func101(bswap_32big(0x6964b561U), bswap_32big(0xc5d1880bU), bswap_32big(0xa1cdf0b1U), bswap_32big(0x9482bb41U));
                }

                WR1_PROG(REG_0094H, 0x38000845U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x000008a5U);

                WR1_PROG(REG_0094H, 0x00000800U);

                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x00000014U);
                WR1_PROG(REG_0094H, 0x00003881U);

                WR1_PROG(REG_0094H, 0x38008880U);
                WR1_PROG(REG_0094H, 0x00000003U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0094H, 0x38008880U);
                WR1_PROG(REG_0094H, 0x00000006U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                r_rsip_func100(bswap_32big(0x964cd74aU), bswap_32big(0xf22220c8U), bswap_32big(0x7a4d2f21U), bswap_32big(0xbc2bb35bU));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_00B0H, 0x00001804U);

                    r_rsip_func101(bswap_32big(0x8fc57623U), bswap_32big(0x8eb9aef5U), bswap_32big(0x98e05dfdU), bswap_32big(0x4a8e1b27U));
                }
                else
                {
                    WR1_PROG(REG_00B0H, 0x00009806U);

                    r_rsip_func101(bswap_32big(0x1fc47be4U), bswap_32big(0xfb8df9e0U), bswap_32big(0x6669247cU), bswap_32big(0xb74966e1U));
                }

                r_rsip_func100(bswap_32big(0x64ee27f1U), bswap_32big(0xa08dc1dcU), bswap_32big(0x9757b0cdU), bswap_32big(0xdcbc913cU));
                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x00000010U);
                WR1_PROG(REG_009CH, 0x81810001U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                {
                    WR1_PROG(REG_009CH, 0x80010020U);
                    WR1_PROG(REG_0000H, 0x03450005U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_009CH, 0x80010040U);
                    WR1_PROG(REG_0000H, 0x03430005U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0094H, 0x08002822U);
                    WR1_PROG(REG_0094H, 0x2000d000U);

                    WR1_PROG(REG_0094H, 0x00002ca0U);

                    r_rsip_func101(bswap_32big(0xd46a6520U), bswap_32big(0x772c558fU), bswap_32big(0xb535e30aU), bswap_32big(0xc59534a1U));
                }

                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x00000010U);
                WR1_PROG(REG_0094H, 0x00003841U);

                WR1_PROG(REG_0094H, 0x380008a2U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x38000c00U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00A70000U);

                r_rsip_func100(bswap_32big(0x91cbd714U), bswap_32big(0x9d16c7adU), bswap_32big(0x9fae43b7U), bswap_32big(0xe31decc5U));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    r_rsip_func102(bswap_32big(0xcf9985eeU), bswap_32big(0x74b5b79bU), bswap_32big(0xe56d1165U), bswap_32big(0xc44e8214U));
                    WR1_PROG(REG_006CH, 0x00000040U);
                    WAIT_STS(REG_0020H, 12, 0);

                    return RSIP_RET_FAIL;
                }
                else
                {
                    WR1_PROG(REG_0014H, 0x000000a7U);
                    WR1_PROG(REG_009CH, 0x800100e0U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x000000e1U));
                    WR1_PROG(REG_0024H, 0x00000000U);

                    r_rsip_func101(bswap_32big(0xc6c6eb8cU), bswap_32big(0xe359c5e7U), bswap_32big(0x6cb8d287U), bswap_32big(0x39a98d8cU));
                    r_rsip_func103();

                    WR1_PROG(REG_0014H, 0x000000a1U);
                    WR1_PROG(REG_00D0H, 0x0c200104U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                    WR1_PROG(REG_009CH, 0x80010000U);
                    WR1_PROG(REG_0000H, 0x03410005U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);
                    WR1_PROG(REG_0000H, 0x0001000dU);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0094H, 0x000034c0U);

                    WR1_PROG(REG_0014H, 0x000000a7U);
                    WR1_PROG(REG_009CH, 0x800100e0U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x0000e102U));
                    WR1_PROG(REG_0024H, 0x00000000U);

                    r_rsip_func101(bswap_32big(0x6f5457ffU), bswap_32big(0x127490daU), bswap_32big(0x3df152daU), bswap_32big(0x852ff5d0U));
                    r_rsip_func243();

                    WR1_PROG(REG_0094H, 0x38008880U);
                    WR1_PROG(REG_0094H, 0x00000003U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    WR1_PROG(REG_0094H, 0x38008880U);
                    WR1_PROG(REG_0094H, 0x00000006U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0xa4abbfb3U), bswap_32big(0x4d58c649U), bswap_32big(0x53ec83c8U), bswap_32big(0x8e329ed5U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_00B0H, 0x0000380eU);

                        WR1_PROG(REG_0094H, 0x0000b460U);
                        WR1_PROG(REG_0094H, 0x00000010U);

                        WR1_PROG(REG_0094H, 0x38008880U);
                        WR1_PROG(REG_0094H, 0x00000003U);
                        WR1_PROG(REG_0094H, 0x00030020U);
                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x00000016U);
                        WR1_PROG(REG_0094H, 0x00000060U);
                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x0000001cU);
                        WR1_PROG(REG_0094H, 0x00000080U);

                        r_rsip_func101(bswap_32big(0xbd12a426U), bswap_32big(0xb57cd55dU), bswap_32big(0x99d77996U), bswap_32big(0x7ca3ef75U));
                    }
                    else
                    {
                        WR1_PROG(REG_00B0H, 0x0000b812U);

                        WR1_PROG(REG_0094H, 0x0000b460U);
                        WR1_PROG(REG_0094H, 0x00000018U);

                        WR1_PROG(REG_0094H, 0x38008880U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00030020U);
                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x00000018U);
                        WR1_PROG(REG_0094H, 0x00000060U);
                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x0000001eU);
                        WR1_PROG(REG_0094H, 0x00000080U);

                        r_rsip_func101(bswap_32big(0x6d1be560U), bswap_32big(0x50a42e2dU), bswap_32big(0x21a89909U), bswap_32big(0x5b1177f1U));
                    }

                    WR1_PROG(REG_0014H, 0x000000a7U);
                    WR1_PROG(REG_009CH, 0x800100e0U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x0000e102U));
                    WR1_PROG(REG_0024H, 0x00000000U);

                    r_rsip_func101(bswap_32big(0xb09ae798U), bswap_32big(0xe04820b2U), bswap_32big(0x8f315e0eU), bswap_32big(0x9b7a5884U));
                    r_rsip_func144();

                    r_rsip_func100(bswap_32big(0x42c56b0fU), bswap_32big(0xecd10023U), bswap_32big(0x18191a4aU), bswap_32big(0x672d40acU));
                    WR1_PROG(REG_0014H, 0x000000a1U);
                    WR1_PROG(REG_00D0H, 0x08000044U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                    WR1_PROG(REG_0014H, 0x000000a1U);
                    WR1_PROG(REG_00D0H, 0x08000054U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                    WR1_PROG(REG_009CH, 0x81010060U);
                    WR1_PROG(REG_0008H, 0x00005006U);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD1_ADDR(REG_002CH, &S_RAM[0]);
                    S_RAM[0] = bswap_32big(S_RAM[0]);

                    WR1_PROG(REG_0094H, 0x00000884U);
                    WR1_PROG(REG_0094H, 0x000008a5U);

                    for (iLoop = 0U; iLoop < S_RAM[0]; )
                    {
                        WR1_PROG(REG_0094H, 0x342028a3U);
                        WR1_PROG(REG_0094H, 0x2000d080U);
                        WR1_PROG(REG_0094H, 0x00007c04U);
                        WR1_PROG(REG_0040H, 0x00602000U);

                        r_rsip_func100(bswap_32big(0x645a663bU), bswap_32big(0x42059fd4U), bswap_32big(0xa711fcc7U), bswap_32big(0xe4484fb9U));
                        WR1_PROG(REG_00D4H, 0x40000000U);
                        WR1_PROG(REG_00D0H, 0xe8008105U);
                        WR1_PROG(REG_0000H, 0x00430011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0008H, 0x00001012U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[1 + iLoop]);

                        WR1_PROG(REG_0094H, 0x0000a4a0U);
                        WR1_PROG(REG_0094H, 0x00000004U);

                        r_rsip_func101(bswap_32big(0x17cccbd9U), bswap_32big(0x0f96d222U), bswap_32big(0xfbf399f2U), bswap_32big(0xce38a317U));
                        iLoop = iLoop + 4U;
                    }

                    WR1_PROG(REG_0094H, 0x380008a3U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);
                    WR1_PROG(REG_0040H, 0x00402000U);

                    r_rsip_func100(bswap_32big(0xd4fc5a09U), bswap_32big(0x83437dafU), bswap_32big(0x6e28d375U), bswap_32big(0xca9c7ad1U));
                    WR1_PROG(REG_0014H, 0x000000a1U);
                    WR1_PROG(REG_00D0H, 0x0c000104U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                    WR1_PROG(REG_00D4H, 0x40000000U);
                    WR1_PROG(REG_00D0H, 0x09108105U);
                    WR1_PROG(REG_0000H, 0x00410011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0008H, 0x00001012U);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD4_ADDR(REG_002CH, &OutData_KeyIndex[1 + iLoop]);

                    r_rsip_func100(bswap_32big(0x09b3e58fU), bswap_32big(0x0f1c0270U), bswap_32big(0x5ef75393U), bswap_32big(0x07a90f3fU));
                    WR1_PROG(REG_009CH, 0x81010000U);
                    WR1_PROG(REG_0008H, 0x00005006U);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD1_ADDR(REG_002CH, &OutData_KeyIndex[0]);

                    r_rsip_func102(bswap_32big(0xd3f0788dU), bswap_32big(0xbad5474cU), bswap_32big(0x9343ab18U), bswap_32big(0x3641768dU));
                    WR1_PROG(REG_006CH, 0x00000040U);
                    WAIT_STS(REG_0020H, 12, 0);

                    return RSIP_RET_PASS;
                }
            }
        }
    }
}
