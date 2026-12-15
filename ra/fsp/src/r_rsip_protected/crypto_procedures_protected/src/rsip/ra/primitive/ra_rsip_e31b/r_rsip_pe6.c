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

rsip_ret_t r_rsip_pe6 (const uint32_t InData_HashType[],
                       const uint32_t InData_KDFInfo[],
                       const uint32_t InData_KDFInfo_Count[],
                       const uint32_t InData_OutDataLength[],
                       uint32_t       OutData_KeyIndex[])
{
    uint32_t OFS_ADR = 0U;
    uint32_t iLoop   = 0U;
    uint32_t jLoop   = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00e60001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010080U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_HashType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x3000a880U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_0094H, 0x00010020U);
    WR1_PROG(REG_0094H, 0x0000b480U);
    WR1_PROG(REG_0094H, 0x00000001U);
    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x30003080U);
    WR1_PROG(REG_0094H, 0x00070020U);
    WR1_PROG(REG_0094H, 0x0000b4c0U);
    WR1_PROG(REG_0094H, 0x00000002U);

    WR1_PROG(REG_0094H, 0x0000b4e0U);
    WR1_PROG(REG_0094H, 0x00000020U);

    WR1_PROG(REG_0094H, 0x0000b460U);
    WR1_PROG(REG_0094H, 0x0000000dU);

    WR1_PROG(REG_0094H, 0x00030040U);
    WR1_PROG(REG_0094H, 0x0000b4c0U);
    WR1_PROG(REG_0094H, 0x00000002U);

    WR1_PROG(REG_0094H, 0x0000b4e0U);
    WR1_PROG(REG_0094H, 0x00000030U);

    WR1_PROG(REG_0094H, 0x0000b460U);
    WR1_PROG(REG_0094H, 0x00000011U);

    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x800100a0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_KDFInfo_Count[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x38000ca5U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0094H, 0x342028c5U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0x7f5d2212U), bswap_32big(0x6f972f68U), bswap_32big(0xf72d3c19U), bswap_32big(0x923f244dU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x14c2afe3U), bswap_32big(0xeaddcf79U), bswap_32big(0x0895f0d7U), bswap_32big(0xbf42bd52U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0014H, 0x000000c7U);
        WR1_PROG(REG_009CH, 0x800100c0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, InData_OutDataLength[0]);
        WR1_PROG(REG_0024H, 0x00000000U);

        WR1_PROG(REG_0094H, 0x300030a0U);
        WR1_PROG(REG_0094H, 0x00030020U);
        WR1_PROG(REG_0094H, 0x00003407U);

        WR1_PROG(REG_0094H, 0x00000060U);
        WR1_PROG(REG_0094H, 0x0000b400U);
        WR1_PROG(REG_0094H, 0x00000040U);

        WR1_PROG(REG_0094H, 0x00000080U);

        WR1_PROG(REG_0094H, 0x342028c7U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0094H, 0x34202806U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0x6c32f7ccU), bswap_32big(0xf751e29cU), bswap_32big(0x8408d6eeU), bswap_32big(0xb5e4bb78U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0x46e583f5U), bswap_32big(0x864b3f4bU), bswap_32big(0x8970abb6U), bswap_32big(0xe2e2bfc4U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            r_rsip_func100(bswap_32big(0xc17982adU), bswap_32big(0x8c0e4270U), bswap_32big(0x1778c9adU), bswap_32big(0x64d3022aU));
            WR1_PROG(REG_009CH, 0x810100a0U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            r_rsip_func100(bswap_32big(0xff97e0b2U), bswap_32big(0x8c451136U), bswap_32big(0x91145c07U), bswap_32big(0x38b9b462U));
            WR1_PROG(REG_009CH, 0x81010060U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0 + 1]);
            S_RAM[0 + 1] = bswap_32big(S_RAM[0 + 1]);
            OFS_ADR = S_RAM[0 + 1];

            WR1_PROG(REG_0094H, 0x0000b420U);
            WR1_PROG(REG_0094H, 0x00000010U);

            WR1_PROG(REG_0094H, 0x00003cc1U);

            WR1_PROG(REG_0094H, 0x00000800U);

            WR1_PROG(REG_0094H, 0x00000821U);

            for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
            {
                WR1_PROG(REG_0014H, 0x000000c7U);
                WR1_PROG(REG_009CH, 0x800100c0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_KDFInfo[iLoop * OFS_ADR]);
                WR1_PROG(REG_0024H, 0x00000000U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x0000e601U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0xe31e4d8eU), bswap_32big(0x3636eb33U), bswap_32big(0xb56729ddU), bswap_32big(0x34701bfaU));
                r_rsip_func243();

                WR1_PROG(REG_0094H, 0x0000b4c0U);
                WR1_PROG(REG_0094H, 0x0156b7a7U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x0000e601U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x98f0cefcU), bswap_32big(0xd4f813deU), bswap_32big(0x392f4540U), bswap_32big(0x1a8a54a9U));
                r_rsip_func144();

                WR1_PROG(REG_0094H, 0x38000c00U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                r_rsip_func100(bswap_32big(0xd6e0fcc1U), bswap_32big(0xbec7920aU), bswap_32big(0x95e87d72U), bswap_32big(0x1d2cdfc8U));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_0094H, 0x38000c84U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0x2de49020U), bswap_32big(0xf767f26dU), bswap_32big(0xbcf18880U), bswap_32big(0xfe975eddU));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_00B0H, 0x00001404U);

                        r_rsip_func101(bswap_32big(0x044e781dU), bswap_32big(0x340f3a09U), bswap_32big(0xe0c0250dU), bswap_32big(0xb518ad17U));
                    }
                    else
                    {
                        WR1_PROG(REG_00B0H, 0x00009406U);

                        r_rsip_func101(bswap_32big(0x12a771dfU), bswap_32big(0x3dd25335U), bswap_32big(0x3b3328c6U), bswap_32big(0x0b5acd13U));
                    }

                    r_rsip_func101(bswap_32big(0x3b78db72U), bswap_32big(0xc571f47cU), bswap_32big(0xf406cfa7U), bswap_32big(0x627102ceU));
                }
                else
                {
                    WR1_PROG(REG_0094H, 0x38000c84U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0x91359354U), bswap_32big(0x1921051fU), bswap_32big(0x84f8eee6U), bswap_32big(0x9a885589U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_00B0H, 0x00001408U);

                        r_rsip_func101(bswap_32big(0xbfb41263U), bswap_32big(0xf7f1841dU), bswap_32big(0xed95d015U), bswap_32big(0xeae151e2U));
                    }
                    else
                    {
                        WR1_PROG(REG_00B0H, 0x0000940cU);

                        r_rsip_func101(bswap_32big(0x3691aca7U), bswap_32big(0xb2ab53c6U), bswap_32big(0xdfd7cb85U), bswap_32big(0x4808ee8bU));
                    }

                    r_rsip_func101(bswap_32big(0xc7275aefU), bswap_32big(0x524c757eU), bswap_32big(0x4543d427U), bswap_32big(0x0d9e86d1U));
                }

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x08000044U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x08000054U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_0094H, 0x00000842U);

                for (jLoop = 0U; jLoop < OFS_ADR - 5U; )
                {
                    WR1_PROG(REG_0014H, 0x000003c1U);
                    WR1_PROG(REG_00D4H, 0x40000000U);
                    WR1_PROG(REG_00D0H, 0xf7008d05U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR4_ADDR(REG_002CH, &InData_KDFInfo[1 + jLoop + iLoop * OFS_ADR]);

                    WR1_PROG(REG_0000H, 0x00c10011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0094H, 0x0000a440U);
                    WR1_PROG(REG_0094H, 0x00000004U);

                    r_rsip_func101(bswap_32big(0x74955587U), bswap_32big(0x7860f36eU), bswap_32big(0x63431618U), bswap_32big(0x37d59277U));
                    jLoop = jLoop + 4U;
                }

                WR1_PROG(REG_0094H, 0x000034e3U);
                WR1_PROG(REG_0094H, 0x0000a8e0U);
                WR1_PROG(REG_0094H, 0x00000005U);

                WR1_PROG(REG_0094H, 0x380008e2U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x07008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_KDFInfo[1 + jLoop + iLoop * OFS_ADR]);

                WR1_PROG(REG_00D0H, 0x9c100005U);
                WR1_PROG(REG_0000H, 0x00410011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x00002c00U);

                r_rsip_func100(bswap_32big(0x24e77f40U), bswap_32big(0x427de5dbU), bswap_32big(0x10ef091dU), bswap_32big(0xb1512bedU));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_0094H, 0x0000d020U);
                    r_rsip_func101(bswap_32big(0xf272b5edU), bswap_32big(0xa4875fb9U), bswap_32big(0x5a914c67U), bswap_32big(0x21a8c7fcU));
                }
                else
                {
                    r_rsip_func101(bswap_32big(0xff287b91U), bswap_32big(0xebd1c231U), bswap_32big(0x9956654dU), bswap_32big(0x99fef886U));
                }
            }

            WR1_PROG(REG_0094H, 0x38000805U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);
            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x38000c21U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);
            r_rsip_func100(bswap_32big(0xd8f09a9eU), bswap_32big(0x922a5e86U), bswap_32big(0x9c2aecedU), bswap_32big(0x28cf7934U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x75b3af6eU), bswap_32big(0x16a44edbU), bswap_32big(0x9dd06994U), bswap_32big(0x0d7c2a5eU));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                WR1_PROG(REG_0094H, 0x0000b420U);
                WR1_PROG(REG_0094H, 0x00000010U);
                WR1_PROG(REG_0094H, 0x000038a1U);

                r_rsip_func100(bswap_32big(0x1085ee74U), bswap_32big(0xeb12cd8fU), bswap_32big(0xdecd8a87U), bswap_32big(0xfef1025bU));
                WR1_PROG(REG_009CH, 0x810100a0U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                WR1_PROG(REG_0094H, 0x00003465U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x000000e6U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0xe6dbb3dbU), bswap_32big(0x4993ac1dU), bswap_32big(0xcaa2dd9cU), bswap_32big(0x222eb1ebU));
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
                WR1_PROG(REG_002CH, bswap_32big(0x0000e602U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0xb86ae370U), bswap_32big(0xf00166c2U), bswap_32big(0xd927d21cU), bswap_32big(0x5596be9bU));
                r_rsip_func243();

                WR1_PROG(REG_0094H, 0x30003080U);
                WR1_PROG(REG_0094H, 0x00070020U);
                WR1_PROG(REG_0094H, 0x0000b4c0U);
                WR1_PROG(REG_0094H, 0x015570a5U);
                WR1_PROG(REG_0094H, 0x00000060U);
                WR1_PROG(REG_0094H, 0x0000b4c0U);
                WR1_PROG(REG_0094H, 0x012d7abdU);
                WR1_PROG(REG_0094H, 0x00000080U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x0000e602U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x574e60aeU), bswap_32big(0xa6031af0U), bswap_32big(0xf0fdb871U), bswap_32big(0xff80b4fcU));
                r_rsip_func144();

                r_rsip_func100(bswap_32big(0xf76e7820U), bswap_32big(0x0c6e4247U), bswap_32big(0x1e2e6aadU), bswap_32big(0xc0adb89fU));
                WR1_PROG(REG_00B0H, 0x00001804U);
                WR1_PROG(REG_00D4H, 0x40000100U);
                WR1_PROG(REG_00D0H, 0xe7009d07U);
                WR1_PROG(REG_0000H, 0x00430021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0008H, 0x00001022U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[1]);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[5]);

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0094H, 0x000034a3U);

                WR1_PROG(REG_0094H, 0x3420a8a0U);
                WR1_PROG(REG_0094H, 0x00000021U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00A70000U);

                r_rsip_func100(bswap_32big(0x4382b9f0U), bswap_32big(0x0c5d2f06U), bswap_32big(0xffe5ed56U), bswap_32big(0xf0fb39b8U));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_00B0H, 0x00001808U);
                    WR1_PROG(REG_009CH, 0x80880007U);
                    WR1_PROG(REG_0000H, 0x03430021U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func101(bswap_32big(0xbbfe8908U), bswap_32big(0xe01947c6U), bswap_32big(0xafc75a1fU), bswap_32big(0xfd58f810U));
                }

                WR1_PROG(REG_0094H, 0x00000842U);

                WR1_PROG(REG_0094H, 0x0000b460U);
                WR1_PROG(REG_0094H, 0x00000040U);
                WR1_PROG(REG_0094H, 0x00002865U);

                WR1_PROG(REG_0094H, 0x00000884U);

                WR1_PROG(REG_0094H, 0x00003425U);
                WR1_PROG(REG_0094H, 0x0000a820U);
                WR1_PROG(REG_0094H, 0x00000020U);

                for (iLoop = S_RAM[0]; iLoop < 64U; iLoop++)
                {
                    WR1_PROG(REG_0094H, 0x02003c41U);
                    WR1_PROG(REG_0094H, 0x00002c80U);
                    WR1_PROG(REG_0094H, 0x00002c20U);
                    r_rsip_func101(bswap_32big(0xe089b66eU), bswap_32big(0xc148bec8U), bswap_32big(0x046e6c06U), bswap_32big(0xaaff9e0fU));
                }

                WR1_PROG(REG_0094H, 0x38000883U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                r_rsip_func100(bswap_32big(0x48c5d2c1U), bswap_32big(0xe9ab7c2eU), bswap_32big(0xf77cbd7bU), bswap_32big(0x015386b1U));
                WR1_PROG(REG_0094H, 0x000008e7U);
                WR1_PROG(REG_00D4H, 0x40000100U);
                WR1_PROG(REG_00D0H, 0xe7008d07U);

                WR1_PROG(REG_009CH, 0x81880007U);
                WR1_PROG(REG_0000H, 0x00490021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);
                WR1_PROG(REG_0008H, 0x00001022U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[9]);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[13]);

                r_rsip_func100(bswap_32big(0x91b1fd7eU), bswap_32big(0x72caef62U), bswap_32big(0x79e045b7U), bswap_32big(0x2e849a6fU));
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
                RD4_ADDR(REG_002CH, &OutData_KeyIndex[17]);

                r_rsip_func100(bswap_32big(0xb705700aU), bswap_32big(0x890f314aU), bswap_32big(0x7076cc5aU), bswap_32big(0xed53cfe0U));
                WR1_PROG(REG_009CH, 0x81010000U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &OutData_KeyIndex[0]);

                r_rsip_func102(bswap_32big(0x020d793dU), bswap_32big(0x206eb04dU), bswap_32big(0xbb5104afU), bswap_32big(0xbed11782U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_PASS;
            }
        }
    }
}
