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
#include "r_rsip_sub_func.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pe7 (const uint32_t InData_HashType[],
                       const uint32_t InData_KDFInfo[],
                       const uint32_t InData_KDFInfo_Count[],
                       const uint32_t InData_OutDataType[],
                       const uint32_t InData_OutDataLocation[],
                       uint32_t       OutData_HMACKeyIndex[],
                       uint32_t       OutData_KeyIndex[],
                       uint32_t       OutData_EncIV[])
{
    uint32_t iLoop = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00e70001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010040U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_HashType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000001c7U);
    WR1_PROG(REG_009CH, 0x800200a0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_KDFInfo_Count[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_OutDataType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x3000a840U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_0094H, 0x00010020U);
    WR1_PROG(REG_0094H, 0x0000b440U);
    WR1_PROG(REG_0094H, 0x00000001U);
    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x3000a8c0U);
    WR1_PROG(REG_0094H, 0x00000008U);
    WR1_PROG(REG_0094H, 0x00010020U);
    WR1_PROG(REG_0094H, 0x0000b4c0U);
    WR1_PROG(REG_0094H, 0x00000007U);
    WR1_PROG(REG_0094H, 0x00000080U);

    r_rsip_func100(bswap_32big(0x214ab8c2U), bswap_32big(0xb7a597b7U), bswap_32big(0x5d90e4a2U), bswap_32big(0x8614b886U));
    WR1_PROG(REG_0094H, 0x00007c02U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_0094H, 0x0000b400U);
        WR1_PROG(REG_0094H, 0x08000000U);
        WR1_PROG(REG_0094H, 0x34202805U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func101(bswap_32big(0x39fc1de4U), bswap_32big(0xff90214fU), bswap_32big(0xae382fe8U), bswap_32big(0x99da788fU));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_0094H, 0x0000b400U);
        WR1_PROG(REG_0094H, 0x05555555U);
        WR1_PROG(REG_0094H, 0x34202805U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func101(bswap_32big(0x08632d5cU), bswap_32big(0x680b1e88U), bswap_32big(0x4d330243U), bswap_32big(0x3c7320a4U));
    }

    WR1_PROG(REG_0094H, 0x38000ca5U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0094H, 0x380088c0U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0094H, 0x380088c0U);
    WR1_PROG(REG_0094H, 0x00000004U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    WR1_PROG(REG_0094H, 0x380088c0U);
    WR1_PROG(REG_0094H, 0x00000005U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0x388ef30aU), bswap_32big(0x3726a9eaU), bswap_32big(0x883b8bb3U), bswap_32big(0x517fd30fU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x24de64bfU), bswap_32big(0x137d1646U), bswap_32big(0x95b3f4c9U), bswap_32big(0x40abbd61U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x16bf300fU), bswap_32big(0xe1c38b78U), bswap_32big(0xd85f55b8U), bswap_32big(0x6146862cU));
        WR1_PROG(REG_0094H, 0x00007c06U);
        WR1_PROG(REG_0040H, 0x00600000U);

        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
        {
            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x80010080U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000000fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x3190bbf3U), bswap_32big(0x7b2a8221U), bswap_32big(0x6b859bf4U), bswap_32big(0x432f28abU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x80010080U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000001fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x70e80ed3U), bswap_32big(0xfd1bb0b7U), bswap_32big(0x6966840fU), bswap_32big(0xaac310c0U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x80010080U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000000fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x85d369d5U), bswap_32big(0x5f9f730bU), bswap_32big(0x62f18cf8U), bswap_32big(0x35f917eeU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x80010080U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000001fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x2d8a79d3U), bswap_32big(0xe9b0ed4eU), bswap_32big(0xab3dcf0fU), bswap_32big(0xc2d2ac68U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000007U)
        {
            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x80010080U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000002fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xcd866bccU), bswap_32big(0xc8dbab93U), bswap_32big(0xb9c930c1U), bswap_32big(0xf17c056dU));
        }

        WR1_PROG(REG_0094H, 0x0000b4e0U);
        WR1_PROG(REG_0094H, 0x00000010U);
        WR1_PROG(REG_0094H, 0x00003cc7U);

        WR1_PROG(REG_0014H, 0x000000c7U);
        WR1_PROG(REG_009CH, 0x80010020U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, InData_OutDataLocation[0]);
        WR1_PROG(REG_0024H, 0x00000000U);

        WR1_PROG(REG_0094H, 0x30003040U);
        WR1_PROG(REG_0094H, 0x00070020U);

        WR1_PROG(REG_0094H, 0x00003405U);
        WR1_PROG(REG_0094H, 0x00056c00U);
        WR1_PROG(REG_0094H, 0x00003000U);

        WR1_PROG(REG_0094H, 0x00000060U);

        WR1_PROG(REG_0094H, 0x00003405U);
        WR1_PROG(REG_0094H, 0x00046c00U);
        WR1_PROG(REG_0094H, 0x00003465U);
        WR1_PROG(REG_0094H, 0x00056c63U);
        WR1_PROG(REG_0094H, 0x00002403U);
        WR1_PROG(REG_0094H, 0x00003000U);

        WR1_PROG(REG_0094H, 0x00000080U);

        WR1_PROG(REG_0094H, 0x00002481U);

        WR1_PROG(REG_0094H, 0x34202804U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0094H, 0x34202824U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0x4f8633daU), bswap_32big(0x732e428bU), bswap_32big(0xfe933a23U), bswap_32big(0x061c43e2U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0xd4543161U), bswap_32big(0x5748ed3cU), bswap_32big(0x56bee392U), bswap_32big(0x13560b0fU));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            WR1_PROG(REG_0094H, 0x000008c6U);

            WR1_PROG(REG_0094H, 0x00000800U);

            WR1_PROG(REG_0094H, 0x00000863U);

            r_rsip_func100(bswap_32big(0x0ac15d5bU), bswap_32big(0x95498496U), bswap_32big(0x476928a7U), bswap_32big(0x923bb7e2U));
            WR1_PROG(REG_009CH, 0x810100a0U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000014U);
            WR1_PROG(REG_0094H, 0x00003ca7U);

            r_rsip_func100(bswap_32big(0x7052b72eU), bswap_32big(0x24ede0edU), bswap_32big(0x64402bf6U), bswap_32big(0x245c4c10U));
            WR1_PROG(REG_0094H, 0x00007c02U);
            WR1_PROG(REG_0040H, 0x00600000U);

            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
            {
                WR1_PROG(REG_0094H, 0x00000842U);

                for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                {
                    WR1_PROG(REG_0094H, 0x34202880U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    WR1_PROG(REG_0094H, 0x0000a400U);
                    WR1_PROG(REG_0094H, 0x0000001fU);

                    WR1_PROG(REG_0094H, 0x34202801U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0x09510837U), bswap_32big(0xdac5698dU), bswap_32big(0xc5bf9ff9U), bswap_32big(0xd055496fU));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func101(bswap_32big(0xb6a152ffU), bswap_32big(0x14d42056U), bswap_32big(0x7a891ac2U), bswap_32big(0xe7f20123U));
                    }
                    else
                    {
                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x00000018U);
                        WR1_PROG(REG_0094H, 0x00003c47U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x0000001cU);
                        WR1_PROG(REG_0094H, 0x00003cc7U);

                        WR1_PROG(REG_0014H, 0x000000c7U);
                        WR1_PROG(REG_009CH, 0x800100c0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, InData_KDFInfo[iLoop * 13]);
                        WR1_PROG(REG_0024H, 0x00000000U);

                        WR1_PROG(REG_0014H, 0x000000a7U);
                        WR1_PROG(REG_009CH, 0x800100e0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x0000e701U));
                        WR1_PROG(REG_0024H, 0x00000000U);

                        r_rsip_func101(bswap_32big(0x370d1da8U), bswap_32big(0xa37a536eU), bswap_32big(0x7fce3289U), bswap_32big(0x47112b08U));
                        r_rsip_func243();

                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x0156b7a7U);

                        WR1_PROG(REG_0014H, 0x000000a7U);
                        WR1_PROG(REG_009CH, 0x800100e0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x0000e701U));
                        WR1_PROG(REG_0024H, 0x00000000U);

                        r_rsip_func101(bswap_32big(0xdcede50dU), bswap_32big(0xe824b6f1U), bswap_32big(0x189a0fc6U), bswap_32big(0xd0451cb3U));
                        r_rsip_func144();

                        WR1_PROG(REG_0094H, 0x38000c63U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);

                        r_rsip_func100(bswap_32big(0x703c0416U), bswap_32big(0xee96a06aU), bswap_32big(0xb05658fcU), bswap_32big(0x8a638324U));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_00B0H, 0x00001404U);

                            r_rsip_func101(bswap_32big(0x66dd99f8U), bswap_32big(0xe3d3bae3U), bswap_32big(0x24ef3b5dU), bswap_32big(0xd65b45deU));
                        }
                        else
                        {
                            WR1_PROG(REG_0094H, 0x38008860U);
                            WR1_PROG(REG_0094H, 0x00000001U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);

                            r_rsip_func100(bswap_32big(0x3e974de4U), bswap_32big(0x47d526acU), bswap_32big(0x35e99e75U), bswap_32big(0xe1f3770eU));
                            WR1_PROG(REG_0040H, 0x00400000U);

                            if (CHCK_STS(REG_0040H, 22, 1))
                            {
                                WR1_PROG(REG_00B0H, 0x00001408U);

                                r_rsip_func101(bswap_32big(0xe07712f2U), bswap_32big(0xb275e3ecU), bswap_32big(0x358fe4d5U), bswap_32big(0x255ffa4bU));
                            }
                            else
                            {
                                WR1_PROG(REG_00B0H, 0x0000140cU);

                                r_rsip_func101(bswap_32big(0xbe04e130U), bswap_32big(0x4c8f0da4U), bswap_32big(0x87bff119U), bswap_32big(0x94e2ceb4U));
                            }

                            r_rsip_func101(bswap_32big(0x3cd658dfU), bswap_32big(0x04c72537U), bswap_32big(0xb1c2d71eU), bswap_32big(0x3b1812adU));
                        }

                        WR1_PROG(REG_0014H, 0x000000a1U);
                        WR1_PROG(REG_00D0H, 0x08000044U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                        WR1_PROG(REG_0014H, 0x000000a1U);
                        WR1_PROG(REG_00D0H, 0x08000054U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                        WR1_PROG(REG_0014H, 0x000007c1U);
                        WR1_PROG(REG_00D4H, 0x40000100U);
                        WR1_PROG(REG_00D0H, 0xf7008d07U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR4_ADDR(REG_002CH, &InData_KDFInfo[iLoop * 13 + 1]);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR4_ADDR(REG_002CH, &InData_KDFInfo[iLoop * 13 + 5]);

                        WR1_PROG(REG_0000H, 0x00c10021U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x00002c60U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x00000018U);
                        WR1_PROG(REG_0094H, 0x00003847U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x0000001cU);
                        WR1_PROG(REG_0094H, 0x000038c7U);

                        WR1_PROG(REG_0014H, 0x000003c1U);
                        WR1_PROG(REG_00D4H, 0x40000000U);
                        WR1_PROG(REG_00D0H, 0x07008d05U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR4_ADDR(REG_002CH, &InData_KDFInfo[iLoop * 13 + 9]);

                        WR1_PROG(REG_00D0H, 0x9c100005U);
                        WR1_PROG(REG_0000H, 0x00410011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        r_rsip_func100(bswap_32big(0xae37cf9cU), bswap_32big(0xeb4e145eU), bswap_32big(0x934cac46U), bswap_32big(0x53247d8fU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_0094H, 0x0000d040U);
                            r_rsip_func101(bswap_32big(0x8ee84ee1U), bswap_32big(0xdbe4878fU), bswap_32big(0x3867986aU), bswap_32big(0xa1690d44U));
                        }
                        else
                        {
                            r_rsip_func101(bswap_32big(0xc474411fU), bswap_32big(0x693076f9U), bswap_32big(0x040bff45U), bswap_32big(0x5af33480U));
                        }
                    }

                    WR1_PROG(REG_0094H, 0x00002c00U);

                    WR1_PROG(REG_0094H, 0x00002cc0U);

                    r_rsip_func101(bswap_32big(0x69d5f45eU), bswap_32big(0x208c5b8cU), bswap_32big(0x7c7db0d8U), bswap_32big(0x6e9738e0U));
                }

                WR1_PROG(REG_0094H, 0x00000884U);

                r_rsip_func101(bswap_32big(0x9757e4dbU), bswap_32big(0x03a950c2U), bswap_32big(0x58ba8102U), bswap_32big(0xa699214dU));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
            {
                WR1_PROG(REG_0094H, 0x00000842U);

                for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                {
                    WR1_PROG(REG_0094H, 0x34202880U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    WR1_PROG(REG_0094H, 0x0000a400U);
                    WR1_PROG(REG_0094H, 0x0000002fU);

                    WR1_PROG(REG_0094H, 0x34202801U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0xa78098feU), bswap_32big(0x22d5fbedU), bswap_32big(0x0e6b3acfU), bswap_32big(0x185626b9U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func101(bswap_32big(0x6d70adc9U), bswap_32big(0x49947b3bU), bswap_32big(0x6681891bU), bswap_32big(0x3c4c1b76U));
                    }
                    else
                    {
                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x00000018U);
                        WR1_PROG(REG_0094H, 0x00003c47U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x0000001cU);
                        WR1_PROG(REG_0094H, 0x00003cc7U);

                        WR1_PROG(REG_0014H, 0x000000c7U);
                        WR1_PROG(REG_009CH, 0x800100c0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, InData_KDFInfo[iLoop * 17]);
                        WR1_PROG(REG_0024H, 0x00000000U);

                        WR1_PROG(REG_0014H, 0x000000a7U);
                        WR1_PROG(REG_009CH, 0x800100e0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x0000e702U));
                        WR1_PROG(REG_0024H, 0x00000000U);

                        r_rsip_func101(bswap_32big(0xe256d4a5U), bswap_32big(0xe1fc8ceeU), bswap_32big(0xe3dbc8cbU), bswap_32big(0x16835f90U));
                        r_rsip_func243();

                        WR1_PROG(REG_0094H, 0x0000b4c0U);
                        WR1_PROG(REG_0094H, 0x0156b7a7U);

                        WR1_PROG(REG_0014H, 0x000000a7U);
                        WR1_PROG(REG_009CH, 0x800100e0U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x0000e702U));
                        WR1_PROG(REG_0024H, 0x00000000U);

                        r_rsip_func101(bswap_32big(0x4db97938U), bswap_32big(0x089075e9U), bswap_32big(0x3addfdd9U), bswap_32big(0x28059a07U));
                        r_rsip_func144();

                        WR1_PROG(REG_0094H, 0x38000c63U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);

                        r_rsip_func100(bswap_32big(0x30ba955fU), bswap_32big(0x25e72e94U), bswap_32big(0x42345daaU), bswap_32big(0x4eb8b4bfU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_00B0H, 0x00009406U);

                            WR1_PROG(REG_0094H, 0x0000b4e0U);
                            WR1_PROG(REG_0094H, 0x0000001cU);

                            WR1_PROG(REG_0094H, 0x000038a7U);

                            r_rsip_func101(bswap_32big(0x54a3939aU), bswap_32big(0xb659ab14U), bswap_32big(0xebb68773U), bswap_32big(0xbeeb334eU));
                        }
                        else
                        {
                            WR1_PROG(REG_00B0H, 0x0000940cU);

                            r_rsip_func101(bswap_32big(0x88457aa3U), bswap_32big(0x530555a1U), bswap_32big(0x8cc9a8e5U), bswap_32big(0xd7c6f042U));
                        }

                        WR1_PROG(REG_0014H, 0x000000a1U);
                        WR1_PROG(REG_00D0H, 0x08000044U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                        WR1_PROG(REG_0014H, 0x000000a1U);
                        WR1_PROG(REG_00D0H, 0x08000054U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                        WR1_PROG(REG_0014H, 0x00000bc1U);
                        WR1_PROG(REG_00D4H, 0x40000200U);
                        WR1_PROG(REG_00D0H, 0xf7008d07U);

						r_rsip_func_sub_writeby4words_blocking(&InData_KDFInfo[iLoop * 17 + 1], 12);

                        WR1_PROG(REG_0000H, 0x00c10031U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x00002c60U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x00000018U);
                        WR1_PROG(REG_0094H, 0x00003847U);

                        WR1_PROG(REG_0094H, 0x0000b4e0U);
                        WR1_PROG(REG_0094H, 0x0000001cU);
                        WR1_PROG(REG_0094H, 0x000038c7U);

                        WR1_PROG(REG_0014H, 0x000003c1U);
                        WR1_PROG(REG_00D4H, 0x40000000U);
                        WR1_PROG(REG_00D0H, 0x07008d05U);
                        WAIT_STS(REG_0014H, 31, 1);
                        WR4_ADDR(REG_002CH, &InData_KDFInfo[iLoop * 17 + 13]);

                        WR1_PROG(REG_00D0H, 0x9c100005U);
                        WR1_PROG(REG_0000H, 0x00410011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        r_rsip_func100(bswap_32big(0xcd42691eU), bswap_32big(0xcdb78d66U), bswap_32big(0xc8c9b150U), bswap_32big(0xbb54623cU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_0094H, 0x0000d040U);
                            r_rsip_func101(bswap_32big(0x8b1dee1dU), bswap_32big(0xe0297854U), bswap_32big(0x1d42de50U), bswap_32big(0x6fb58ddfU));
                        }
                        else
                        {
                            r_rsip_func101(bswap_32big(0x00d53735U), bswap_32big(0x2e2c4316U), bswap_32big(0x0ef25596U), bswap_32big(0x92b2bef3U));
                        }
                    }

                    WR1_PROG(REG_0094H, 0x00002c00U);

                    WR1_PROG(REG_0094H, 0x00002cc0U);

                    r_rsip_func101(bswap_32big(0xfbcee467U), bswap_32big(0x06666262U), bswap_32big(0x86f930f9U), bswap_32big(0xe10d301aU));
                }

                WR1_PROG(REG_0094H, 0x0000b480U);
                WR1_PROG(REG_0094H, 0x00000001U);

                r_rsip_func101(bswap_32big(0xca6e5f42U), bswap_32big(0x703baac0U), bswap_32big(0x479e8d99U), bswap_32big(0xa8431847U));
            }

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000014U);
            WR1_PROG(REG_0094H, 0x00003807U);

            WR1_PROG(REG_0094H, 0x380008c0U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);
            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x38000c42U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);
            r_rsip_func100(bswap_32big(0x7e6f949cU), bswap_32big(0x4c64f9dfU), bswap_32big(0x1e34c13bU), bswap_32big(0x5e9c950dU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x8dc96b9bU), bswap_32big(0xf54afeb9U), bswap_32big(0x7e937775U), bswap_32big(0xfa3e4a60U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                WR1_PROG(REG_0094H, 0x000034c5U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x000000e7U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x1f973363U), bswap_32big(0xa97415ecU), bswap_32big(0x4bcf1a3eU), bswap_32big(0xe0fd9c63U));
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

                WR1_PROG(REG_0094H, 0x000034a6U);

                WR1_PROG(REG_0094H, 0x000034c0U);

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x0000e703U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0xd79e6896U), bswap_32big(0xcfdf57a1U), bswap_32big(0xcb620514U), bswap_32big(0x9bb0efc2U));
                r_rsip_func243();

                WR1_PROG(REG_0094H, 0x0000b4e0U);
                WR1_PROG(REG_0094H, 0x00000010U);
                WR1_PROG(REG_0094H, 0x00003847U);

                r_rsip_func100(bswap_32big(0xf9e2c6a4U), bswap_32big(0x100d4ee3U), bswap_32big(0x4c6e5b74U), bswap_32big(0xc3b79386U));
                WR1_PROG(REG_0094H, 0x00007c02U);
                WR1_PROG(REG_0040H, 0x00600000U);

                if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_0094H, 0x0000b4c0U);
                    WR1_PROG(REG_0094H, 0x00000005U);

                    r_rsip_func101(bswap_32big(0x00f04b02U), bswap_32big(0xb8a0c033U), bswap_32big(0xc51204dcU), bswap_32big(0x3b5bbb0fU));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                {
                    WR1_PROG(REG_0094H, 0x0000b4c0U);
                    WR1_PROG(REG_0094H, 0x00000007U);

                    r_rsip_func101(bswap_32big(0x0c22ecd0U), bswap_32big(0x1a211bd5U), bswap_32big(0x3c7ddac3U), bswap_32big(0xa26a1154U));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
                {
                    WR1_PROG(REG_0094H, 0x0000b4c0U);
                    WR1_PROG(REG_0094H, 0x010a499aU);

                    r_rsip_func101(bswap_32big(0xe4c70d11U), bswap_32big(0x85af8edeU), bswap_32big(0x774341d4U), bswap_32big(0x70df142aU));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
                {
                    WR1_PROG(REG_0094H, 0x0000b4c0U);
                    WR1_PROG(REG_0094H, 0x0000001bU);

                    r_rsip_func101(bswap_32big(0xb67ca1e5U), bswap_32big(0xa9f42b43U), bswap_32big(0xa71803ceU), bswap_32big(0xb48dc4e4U));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000007U)
                {
                    WR1_PROG(REG_0094H, 0x0000b4c0U);
                    WR1_PROG(REG_0094H, 0x00000028U);

                    r_rsip_func101(bswap_32big(0xa641b8fbU), bswap_32big(0x6268ff7dU), bswap_32big(0xee3175d8U), bswap_32big(0xfb6f5686U));
                }

                WR1_PROG(REG_0014H, 0x000000a7U);
                WR1_PROG(REG_009CH, 0x800100e0U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x0000e703U));
                WR1_PROG(REG_0024H, 0x00000000U);

                r_rsip_func101(bswap_32big(0x5bc1dd74U), bswap_32big(0x3b3057a1U), bswap_32big(0x67315dbaU), bswap_32big(0xbfeb705cU));
                r_rsip_func144();

                r_rsip_func100(bswap_32big(0x29e47f29U), bswap_32big(0xe01b1728U), bswap_32big(0x50837beeU), bswap_32big(0x7800b37bU));
                WR1_PROG(REG_0094H, 0x00007c04U);
                WR1_PROG(REG_0040H, 0x00600000U);

                if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_0094H, 0x00008c20U);
                    WR1_PROG(REG_0094H, 0x0000001fU);

                    WR1_PROG(REG_0094H, 0x38008860U);
                    WR1_PROG(REG_0094H, 0x00000001U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0xdf321408U), bswap_32big(0x5a7bef06U), bswap_32big(0xa24a961dU), bswap_32big(0xf19c5543U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_0094H, 0x0000b460U);
                        WR1_PROG(REG_0094H, 0x00000020U);
                        WR1_PROG(REG_00B0H, 0x00001804U);

                        r_rsip_func101(bswap_32big(0xed9327a9U), bswap_32big(0x32e33427U), bswap_32big(0x48ff5432U), bswap_32big(0xbf1dc393U));
                    }
                    else
                    {
                        WR1_PROG(REG_0094H, 0x38008860U);
                        WR1_PROG(REG_0094H, 0x00000002U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);

                        r_rsip_func100(bswap_32big(0xd61f6254U), bswap_32big(0x3916a047U), bswap_32big(0x85984a46U), bswap_32big(0x01cb42ebU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            WR1_PROG(REG_0094H, 0x0000b460U);
                            WR1_PROG(REG_0094H, 0x00000040U);
                            WR1_PROG(REG_00B0H, 0x00003808U);

                            r_rsip_func101(bswap_32big(0x72d8f7a1U), bswap_32big(0xe33300b3U), bswap_32big(0xa4ed4d58U), bswap_32big(0xb4637105U));
                        }
                        else
                        {
                            WR1_PROG(REG_0094H, 0x0000b460U);
                            WR1_PROG(REG_0094H, 0x00000060U);
                            WR1_PROG(REG_00B0H, 0x0000b80cU);

                            r_rsip_func101(bswap_32big(0x098d9b7aU), bswap_32big(0x0aef6f86U), bswap_32big(0xff83d1f5U), bswap_32big(0x0b934ad0U));
                        }

                        r_rsip_func101(bswap_32big(0x3b183cdbU), bswap_32big(0xd35b46a9U), bswap_32big(0x5ca204a1U), bswap_32big(0x265e67c0U));
                    }

                    r_rsip_func101(bswap_32big(0xe059646fU), bswap_32big(0x99ab6093U), bswap_32big(0x1760f635U), bswap_32big(0xb4db9631U));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                {
                    WR1_PROG(REG_0094H, 0x000034e5U);
                    WR1_PROG(REG_0094H, 0x00046ce7U);
                    WR1_PROG(REG_0094H, 0x00056ca5U);
                    WR1_PROG(REG_0094H, 0x000024a7U);
                    WR1_PROG(REG_0094H, 0x00002825U);

                    WR1_PROG(REG_0094H, 0x38008860U);
                    WR1_PROG(REG_0094H, 0x00000001U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0x8c657356U), bswap_32big(0x4cf17670U), bswap_32big(0xbe0cafdaU), bswap_32big(0x0e8e8d86U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_0094H, 0x0000b460U);
                        WR1_PROG(REG_0094H, 0x00000030U);
                        WR1_PROG(REG_00B0H, 0x00009806U);

                        r_rsip_func101(bswap_32big(0xd8735fbaU), bswap_32big(0x9dcc146dU), bswap_32big(0x476533daU), bswap_32big(0x94c28fbfU));
                    }
                    else
                    {
                        WR1_PROG(REG_0094H, 0x0000b460U);
                        WR1_PROG(REG_0094H, 0x00000060U);
                        WR1_PROG(REG_00B0H, 0x0000b80cU);

                        r_rsip_func101(bswap_32big(0x1ad6bc96U), bswap_32big(0x8fd05d11U), bswap_32big(0x729ab072U), bswap_32big(0x5cd6f094U));
                    }

                    r_rsip_func101(bswap_32big(0xd40846faU), bswap_32big(0xfe592f2cU), bswap_32big(0x5947c9d8U), bswap_32big(0x1a80e123U));
                }

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0094H, 0x000008a5U);

                r_rsip_func100(bswap_32big(0x4cfb4772U), bswap_32big(0x62fec1c6U), bswap_32big(0xc82b3edcU), bswap_32big(0x2c1cb1b3U));
                WR1_PROG(REG_009CH, 0x81010060U);
                WR1_PROG(REG_0008H, 0x00005006U);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &S_RAM[0]);
                S_RAM[0] = bswap_32big(S_RAM[0]);

                for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                {
                    WR1_PROG(REG_0094H, 0x342028a1U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    WR1_PROG(REG_0094H, 0x3420a8e0U);
                    WR1_PROG(REG_0094H, 0x00000020U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00A70000U);

                    r_rsip_func100(bswap_32big(0xc01067e1U), bswap_32big(0x22020f14U), bswap_32big(0x2ab9da53U), bswap_32big(0x2a944220U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        WR1_PROG(REG_0000H, 0x1000000dU);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0000H, 0x10030005U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        r_rsip_func101(bswap_32big(0xaee2e013U), bswap_32big(0x50aa458dU), bswap_32big(0x89f67f9fU), bswap_32big(0x5d0584c9U));
                    }
                    else
                    {
                        WR1_PROG(REG_009CH, 0x800100c0U);
                        WR1_PROG(REG_0000H, 0x1340000dU);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0000H, 0x13430005U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x02003cc7U);

                        WR1_PROG(REG_0094H, 0x00002ce0U);

                        WR1_PROG(REG_0094H, 0x380088e0U);
                        WR1_PROG(REG_0094H, 0x00000020U);
                        WR1_PROG(REG_0094H, 0x00030020U);
                        WR1_PROG(REG_0094H, 0x000034c5U);
                        WR1_PROG(REG_0094H, 0x00002cc0U);
                        WR1_PROG(REG_0094H, 0x00000080U);

                        r_rsip_func101(bswap_32big(0xedefd6ebU), bswap_32big(0xa7920d57U), bswap_32big(0x8c8ad021U), bswap_32big(0x15b3505bU));
                    }

                    WR1_PROG(REG_0094H, 0x00002ca0U);

                    r_rsip_func101(bswap_32big(0x90bd0d7eU), bswap_32big(0x1fc3b896U), bswap_32big(0xcecca632U), bswap_32big(0x5951ac1aU));
                }

                WR1_PROG(REG_0094H, 0x380008a3U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);
                WR1_PROG(REG_0040H, 0x00402000U);

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0094H, 0x3420a840U);
                WR1_PROG(REG_0094H, 0x00000002U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                r_rsip_func100(bswap_32big(0x9e20132eU), bswap_32big(0x71a32ec2U), bswap_32big(0x2c96100cU), bswap_32big(0xd5cdbe8dU));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    WR1_PROG(REG_0094H, 0x38000c42U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    r_rsip_func100(bswap_32big(0x76317656U), bswap_32big(0xc9a4ca3dU), bswap_32big(0x2308d1ddU), bswap_32big(0x094a2216U));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func100(bswap_32big(0x11c6debfU), bswap_32big(0x0f160c52U), bswap_32big(0x79da1c0dU), bswap_32big(0x3b6ecd35U));
                        WR1_PROG(REG_00D4H, 0x40000000U);
                        WR1_PROG(REG_00D0H, 0xe7009d05U);

                        WR1_PROG(REG_009CH, 0x81840007U);
                        WR1_PROG(REG_0000H, 0x00490011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0008H, 0x00001012U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[1]);

                        r_rsip_func100(bswap_32big(0x6226cf10U), bswap_32big(0xd65a309fU), bswap_32big(0xd75b0c24U), bswap_32big(0x7eb08a82U));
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
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[5]);

                        r_rsip_func101(bswap_32big(0x57218603U), bswap_32big(0xd525cae4U), bswap_32big(0x37d064a4U), bswap_32big(0xabd1f931U));
                    }
                    else
                    {
                        r_rsip_func100(bswap_32big(0x4fb63197U), bswap_32big(0x85c98feaU), bswap_32big(0xd6b2f841U), bswap_32big(0x424ca909U));
                        WR1_PROG(REG_00D4H, 0x40000100U);
                        WR1_PROG(REG_00D0H, 0xe7009d07U);

                        WR1_PROG(REG_009CH, 0x81880007U);
                        WR1_PROG(REG_0000H, 0x00490021U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0008H, 0x00001022U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[1]);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[5]);

                        r_rsip_func100(bswap_32big(0x16d8aeffU), bswap_32big(0xea5baaa7U), bswap_32big(0xe3379a82U), bswap_32big(0xe5abdf6aU));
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
                        RD4_ADDR(REG_002CH, &OutData_KeyIndex[9]);

                        r_rsip_func101(bswap_32big(0xf1ea8260U), bswap_32big(0xc41145a7U), bswap_32big(0x65a18ed5U), bswap_32big(0x1eb66589U));
                    }

                    r_rsip_func100(bswap_32big(0x8f1da958U), bswap_32big(0xbb257b38U), bswap_32big(0x3d50f49aU), bswap_32big(0xaef93e14U));
                    WR1_PROG(REG_009CH, 0x81010000U);
                    WR1_PROG(REG_0008H, 0x00005006U);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD1_ADDR(REG_002CH, &OutData_KeyIndex[0]);

                    r_rsip_func102(bswap_32big(0xf05628f6U), bswap_32big(0xbdc3097aU), bswap_32big(0x02c0ed8bU), bswap_32big(0x3dafdedaU));
                    WR1_PROG(REG_006CH, 0x00000040U);
                    WAIT_STS(REG_0020H, 12, 0);

                    return RSIP_RET_PASS;
                }
                else
                {
                    WR1_PROG(REG_0094H, 0x3420a840U);
                    WR1_PROG(REG_0094H, 0x00000006U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00A70000U);

                    r_rsip_func100(bswap_32big(0x60d7899eU), bswap_32big(0x0486d5ccU), bswap_32big(0xf6176767U), bswap_32big(0xdabe314bU));
                    WR1_PROG(REG_0040H, 0x00400000U);

                    if (CHCK_STS(REG_0040H, 22, 1))
                    {
                        r_rsip_func100(bswap_32big(0x905529a3U), bswap_32big(0xde3fd302U), bswap_32big(0x99f1c90eU), bswap_32big(0x8ba4dc6dU));
                        WR1_PROG(REG_00D4H, 0x40000100U);
                        WR1_PROG(REG_00D0H, 0xe7009d07U);

                        WR1_PROG(REG_009CH, 0x81880007U);
                        WR1_PROG(REG_0000H, 0x00490021U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0008H, 0x00001022U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_HMACKeyIndex[1]);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_HMACKeyIndex[5]);

                        WR1_PROG(REG_0094H, 0x38008840U);
                        WR1_PROG(REG_0094H, 0x00000006U);
                        WR1_PROG(REG_009CH, 0x00000080U);
                        WR1_PROG(REG_0040H, 0x00270000U);

                        r_rsip_func100(bswap_32big(0x148633acU), bswap_32big(0x4ec17e87U), bswap_32big(0xdd3c7d3aU), bswap_32big(0xcae55d7eU));
                        WR1_PROG(REG_0040H, 0x00400000U);

                        if (CHCK_STS(REG_0040H, 22, 1))
                        {
                            r_rsip_func100(bswap_32big(0xf0a24eddU), bswap_32big(0x0f60aba6U), bswap_32big(0x1c404dccU), bswap_32big(0x31841842U));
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
                            RD4_ADDR(REG_002CH, &OutData_HMACKeyIndex[9]);

                            r_rsip_func101(bswap_32big(0xe61692acU), bswap_32big(0x4cc34fd4U), bswap_32big(0x1a534bddU), bswap_32big(0xfcee96fcU));
                        }
                        else
                        {
                            r_rsip_func100(bswap_32big(0x7f2b4a09U), bswap_32big(0x82c2c808U), bswap_32big(0x06706b8fU), bswap_32big(0xcba4880aU));
                            WR1_PROG(REG_0094H, 0x00007c04U);
                            WR1_PROG(REG_0040H, 0x00600000U);

                            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                            {
                                WR1_PROG(REG_0094H, 0x00003426U);

                                WR1_PROG(REG_0094H, 0x38008860U);
                                WR1_PROG(REG_0094H, 0x00000020U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0x64e283d8U), bswap_32big(0xf1ef2852U), bswap_32big(0x2871788eU), bswap_32big(0x4eaabd3aU));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_00B0H, 0x00001804U);

                                    r_rsip_func101(bswap_32big(0xf3436fe6U), bswap_32big(0x51ffba3cU), bswap_32big(0x73e3ae97U), bswap_32big(0xaba9534bU));
                                }
                                else
                                {
                                    WR1_PROG(REG_0094H, 0x38008860U);
                                    WR1_PROG(REG_0094H, 0x00000040U);
                                    WR1_PROG(REG_009CH, 0x00000080U);
                                    WR1_PROG(REG_0040H, 0x00270000U);

                                    r_rsip_func100(bswap_32big(0xa83ab831U), bswap_32big(0x7275b0e3U), bswap_32big(0xa7b523b2U), bswap_32big(0xb95a7660U));
                                    WR1_PROG(REG_0040H, 0x00400000U);

                                    if (CHCK_STS(REG_0040H, 22, 1))
                                    {
                                        WR1_PROG(REG_00B0H, 0x00003808U);

                                        r_rsip_func101(bswap_32big(0x4b831294U), bswap_32big(0xa71a6e99U), bswap_32big(0x1c5d8a62U), bswap_32big(0x306613b2U));
                                    }
                                    else
                                    {
                                        WR1_PROG(REG_00B0H, 0x0000b80cU);

                                        r_rsip_func101(bswap_32big(0x22ddde4aU), bswap_32big(0x8f05ec7bU), bswap_32big(0x2c75b0cdU), bswap_32big(0x0f73f2c4U));
                                    }

                                    r_rsip_func101(bswap_32big(0xb9afab11U), bswap_32big(0xc619859cU), bswap_32big(0xd4582864U), bswap_32big(0x97ea8927U));
                                }

                                r_rsip_func101(bswap_32big(0x2f52430bU), bswap_32big(0xb47d38ddU), bswap_32big(0x5866caa2U), bswap_32big(0x7722665eU));
                            }
                            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                            {
                                WR1_PROG(REG_0094H, 0x00003426U);

                                WR1_PROG(REG_0094H, 0x38008860U);
                                WR1_PROG(REG_0094H, 0x00000030U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                r_rsip_func100(bswap_32big(0x325db121U), bswap_32big(0x331302e1U), bswap_32big(0x75b47602U), bswap_32big(0xe7e97a17U));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_00B0H, 0x00009806U);

                                    r_rsip_func101(bswap_32big(0xebd396d0U), bswap_32big(0x0ac14146U), bswap_32big(0x3a6c7ee3U), bswap_32big(0x37bea8fcU));
                                }
                                else
                                {
                                    WR1_PROG(REG_00B0H, 0x0000b80cU);

                                    r_rsip_func101(bswap_32big(0x77d88fbfU), bswap_32big(0xf07e6578U), bswap_32big(0x5f4066c5U), bswap_32big(0x4476a1beU));
                                }

                                r_rsip_func101(bswap_32big(0xb03caf48U), bswap_32big(0x008f7bc5U), bswap_32big(0xd9c8b0c3U), bswap_32big(0x802963fdU));
                            }

                            WR1_PROG(REG_0094H, 0x000008a5U);

                            r_rsip_func100(bswap_32big(0x766ede6dU), bswap_32big(0xf33d7d9bU), bswap_32big(0xdd132f55U), bswap_32big(0xd2e9c7eaU));
                            WR1_PROG(REG_009CH, 0x81010060U);
                            WR1_PROG(REG_0008H, 0x00005006U);
                            WAIT_STS(REG_0008H, 30, 1);
                            RD1_ADDR(REG_002CH, &S_RAM[0]);
                            S_RAM[0] = bswap_32big(S_RAM[0]);

                            for (iLoop = 0U; iLoop < S_RAM[0]; iLoop++)
                            {
                                WR1_PROG(REG_0094H, 0x342028a1U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00270000U);

                                WR1_PROG(REG_0094H, 0x3420a8e0U);
                                WR1_PROG(REG_0094H, 0x00000010U);
                                WR1_PROG(REG_009CH, 0x00000080U);
                                WR1_PROG(REG_0040H, 0x00A70000U);

                                r_rsip_func100(bswap_32big(0x1e594442U), bswap_32big(0xe7fc956dU), bswap_32big(0x16cd1d5bU), bswap_32big(0x23287abaU));
                                WR1_PROG(REG_0040H, 0x00400000U);

                                if (CHCK_STS(REG_0040H, 22, 1))
                                {
                                    WR1_PROG(REG_0000H, 0x1000000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x10030005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    r_rsip_func101(bswap_32big(0x7598ef32U), bswap_32big(0x1f77aa4cU), bswap_32big(0x28582ea2U), bswap_32big(0x9e9a72ebU));
                                }
                                else
                                {
                                    WR1_PROG(REG_009CH, 0x800100c0U);
                                    WR1_PROG(REG_0000H, 0x1340000dU);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);
                                    WR1_PROG(REG_0000H, 0x13430005U);
                                    WAIT_STS(REG_0004H, 30, 0);
                                    WR1_PROG(REG_0040H, 0x00001800U);

                                    WR1_PROG(REG_0094H, 0x02003cc7U);

                                    WR1_PROG(REG_0094H, 0x00002ce0U);

                                    r_rsip_func101(bswap_32big(0xa0f3d522U), bswap_32big(0x95949fcdU), bswap_32big(0x1b489829U), bswap_32big(0x63a675e6U));
                                }

                                WR1_PROG(REG_0094H, 0x00002ca0U);

                                r_rsip_func101(bswap_32big(0xec0a5468U), bswap_32big(0x73768653U), bswap_32big(0x8c12cc1eU), bswap_32big(0xe3f9921fU));
                            }

                            WR1_PROG(REG_0094H, 0x380008a3U);
                            WR1_PROG(REG_009CH, 0x00000080U);
                            WR1_PROG(REG_0040H, 0x00270000U);
                            WR1_PROG(REG_0040H, 0x00402000U);

                            WR1_PROG(REG_0094H, 0x000008e7U);

                            r_rsip_func100(bswap_32big(0x91dfa1e3U), bswap_32big(0xaca9c108U), bswap_32big(0xdb6982b3U), bswap_32big(0x6f1501ddU));
                            WR1_PROG(REG_00D4H, 0x40000000U);
                            WR1_PROG(REG_00D0H, 0xe7008d05U);

                            WR1_PROG(REG_009CH, 0x81840007U);
                            WR1_PROG(REG_0000H, 0x00490011U);
                            WAIT_STS(REG_0004H, 30, 0);
                            WR1_PROG(REG_0040H, 0x00001800U);
                            WR1_PROG(REG_0008H, 0x00001012U);
                            WAIT_STS(REG_0008H, 30, 1);
                            RD4_ADDR(REG_002CH, &OutData_HMACKeyIndex[9]);

                            r_rsip_func100(bswap_32big(0xbcaf8115U), bswap_32big(0xe68bd893U), bswap_32big(0x3443104fU), bswap_32big(0x4c7d4ea0U));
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
                            RD4_ADDR(REG_002CH, &OutData_HMACKeyIndex[13]);

                            r_rsip_func101(bswap_32big(0xb8e4dc3dU), bswap_32big(0x53137bd1U), bswap_32big(0x17ab4200U), bswap_32big(0xebbd946aU));
                        }

                        r_rsip_func100(bswap_32big(0xa5f29897U), bswap_32big(0xd0befa35U), bswap_32big(0x2251208fU), bswap_32big(0x89b01ddcU));
                        WR1_PROG(REG_009CH, 0x81010000U);
                        WR1_PROG(REG_0008H, 0x00005006U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD1_ADDR(REG_002CH, &OutData_HMACKeyIndex[0]);

                        r_rsip_func102(bswap_32big(0x9adc8fe5U), bswap_32big(0x9531cfd0U), bswap_32big(0xe4e0cb25U), bswap_32big(0x4d943a47U));
                        WR1_PROG(REG_006CH, 0x00000040U);
                        WAIT_STS(REG_0020H, 12, 0);

                        return RSIP_RET_PASS;
                    }
                    else
                    {
                        r_rsip_func100(bswap_32big(0x3d2ed8dbU), bswap_32big(0xda86cce1U), bswap_32big(0x07a25ef7U), bswap_32big(0xc2f7aa1fU));
                        WR1_PROG(REG_00D4H, 0x40000000U);
                        WR1_PROG(REG_00D0H, 0xe7009d05U);

                        WR1_PROG(REG_009CH, 0x81840007U);
                        WR1_PROG(REG_0000H, 0x00490011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_0008H, 0x00001012U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD4_ADDR(REG_002CH, &OutData_EncIV[1]);

                        r_rsip_func100(bswap_32big(0x0eb032e6U), bswap_32big(0xc468ba83U), bswap_32big(0x1cd64343U), bswap_32big(0x886823bfU));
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
                        RD4_ADDR(REG_002CH, &OutData_EncIV[5]);

                        r_rsip_func100(bswap_32big(0xea57584fU), bswap_32big(0x705efbc9U), bswap_32big(0x85611c36U), bswap_32big(0x5e06325eU));
                        WR1_PROG(REG_009CH, 0x81010000U);
                        WR1_PROG(REG_0008H, 0x00005006U);
                        WAIT_STS(REG_0008H, 30, 1);
                        RD1_ADDR(REG_002CH, &OutData_EncIV[0]);

                        r_rsip_func102(bswap_32big(0x095c7311U), bswap_32big(0x8a1cbc1dU), bswap_32big(0x58ee15f7U), bswap_32big(0xa23e76b3U));
                        WR1_PROG(REG_006CH, 0x00000040U);
                        WAIT_STS(REG_0020H, 12, 0);

                        return RSIP_RET_PASS;
                    }
                }
            }
        }
    }
}
