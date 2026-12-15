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

rsip_ret_t r_rsip_p8f (const uint32_t InData_Cmd[],
                       const uint32_t InData_KeyIndex[],
                       const uint32_t InData_WrappedKeyType[],
                       const uint32_t InData_WrappedKeyIndex[],
                       uint32_t       OutData_Text[],
                       const uint32_t KEY_INDEX_SIZE,
                       const uint32_t WRAPPED_KEY_SIZE)
{
    int32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x008f0001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000001c7U);
    WR1_PROG(REG_009CH, 0x800200c0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Cmd[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_WrappedKeyType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x00003407U);

    WR1_PROG(REG_0094H, 0x3420a8c0U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x3420a800U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000001U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xb57e6793U),
                   bswap_32big(0xd767a7b8U),
                   bswap_32big(0xc7e486a6U),
                   bswap_32big(0x96911f9cU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xd51ed527U), bswap_32big(0xffb0cb44U), bswap_32big(0xc5e8e54bU),
                       bswap_32big(0xc825868cU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x00003486U);

        WR1_PROG(REG_0094H, 0x38000c84U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0xebd55bebU), bswap_32big(0xa27d1a0dU), bswap_32big(0xa057c9e8U),
                       bswap_32big(0x51ad1cc7U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x0000b4a0U);
            WR1_PROG(REG_0094H, 0x00000005U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000008fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x99b4b667U), bswap_32big(0x558fc1dcU), bswap_32big(0x3816f8f9U),
                           bswap_32big(0x1d899da8U));
            r_rsip_func440(InData_KeyIndex);

            r_rsip_func101(bswap_32big(0x81cc96eeU), bswap_32big(0x2c8153e3U), bswap_32big(0x5321b10fU),
                           bswap_32big(0x6aa5810eU));
        }
        else
        {
            WR1_PROG(REG_0094H, 0x0000b4a0U);
            WR1_PROG(REG_0094H, 0x00000007U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000008fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xbcbc8296U), bswap_32big(0x504e975bU), bswap_32big(0x9e59b134U),
                           bswap_32big(0x6de122c0U));
            r_rsip_func441(InData_KeyIndex);

            r_rsip_func101(bswap_32big(0x877530beU), bswap_32big(0x2b9a2b51U), bswap_32big(0x52780abdU),
                           bswap_32big(0xde6831b5U));
        }

        r_rsip_func100(bswap_32big(0xf6dd14caU), bswap_32big(0x0ec5ffecU), bswap_32big(0xfe92e970U),
                       bswap_32big(0x8476fda0U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0xc6fb5b3bU), bswap_32big(0x29b5309cU), bswap_32big(0xb87d6c3aU),
                           bswap_32big(0xa3e634b2U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_KEY_FAIL;
        }
        else
        {
            r_rsip_func030();

            WR1_PROG(REG_0094H, 0x00003427U);

            WR1_PROG(REG_0094H, 0x0000b460U);
            WR1_PROG(REG_0094H, 0x00000010U);

            WR1_PROG(REG_0094H, 0x00003ca3U);

            WR1_PROG(REG_0094H, 0x00003466U);

            WR1_PROG(REG_0014H, 0x000000c7U);
            WR1_PROG(REG_009CH, 0x800100c0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_WrappedKeyIndex[0]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000008fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x4cca58b5U), bswap_32big(0x41cdb077U), bswap_32big(0x825e46c5U),
                           bswap_32big(0x1a93078eU));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x000034c3U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000008fU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xb94ed2eeU), bswap_32big(0x32bebae5U), bswap_32big(0xa812df92U),
                           bswap_32big(0x1bce4ed5U));
            r_rsip_func144();

            WR1_PROG(REG_0094H, 0x000034e1U);

            WR1_PROG(REG_0094H, 0x0000b460U);
            WR1_PROG(REG_0094H, 0x00000010U);

            WR1_PROG(REG_0094H, 0x000038a3U);

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000054U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0094H, 0x00000863U);

            WR1_PROG(REG_0094H, 0x0000b420U);
            WR1_PROG(REG_0094H, 0x00000010U);

            WR1_PROG(REG_0094H, 0x00000842U);

            WR1_PROG(REG_0094H, 0x0000b400U);
            WR1_PROG(REG_0094H, 0x00000004U);

            WR1_PROG(REG_0094H, 0x0000a8e0U);
            WR1_PROG(REG_0094H, 0x00000005U);

            for (iLoop = 0U; iLoop < (int32_t)KEY_INDEX_SIZE - 5; )
            {
                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0xf7008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_WrappedKeyIndex[iLoop + 1]);

                WR1_PROG(REG_009CH, 0x80840003U);
                WR1_PROG(REG_0000H, 0x03410011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x00002461U);

                WR1_PROG(REG_0094H, 0x00002440U);

                r_rsip_func101(bswap_32big(0x84027bb9U),
                               bswap_32big(0x97cd4086U),
                               bswap_32big(0xdf7e9209U),
                               bswap_32big(0x7529e685U));
                iLoop = iLoop + 4;
            }

            WR1_PROG(REG_0094H, 0x38000847U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x40000000U);
            WR1_PROG(REG_00D0H, 0x07008d05U);
            WAIT_STS(REG_0014H, 31, 1);
            WR4_ADDR(REG_002CH, &InData_WrappedKeyIndex[iLoop + 1]);

            WR1_PROG(REG_00D0H, 0x9c100005U);
            WR1_PROG(REG_0000H, 0x00410011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func100(bswap_32big(0xd456ccc6U), bswap_32big(0x3efbb284U), bswap_32big(0xdb885c80U),
                           bswap_32big(0x724bab53U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0x8afe9505U),
                               bswap_32big(0x8d3ea8beU),
                               bswap_32big(0x7bafbff6U),
                               bswap_32big(0x68a225c6U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_KEY_FAIL;
            }
            else
            {
                WR1_PROG(REG_0094H, 0x38000c84U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                r_rsip_func100(bswap_32big(0xcb74cb2fU),
                               bswap_32big(0x236b0fbdU),
                               bswap_32big(0xf722ff03U),
                               bswap_32big(0x3ee62cf7U));
                WR1_PROG(REG_0040H, 0x00400000U);

                if (CHCK_STS(REG_0040H, 22, 1))
                {
                    r_rsip_func100(bswap_32big(0xf6d66c9dU),
                                   bswap_32big(0x3f6f345eU),
                                   bswap_32big(0xd1c4830eU),
                                   bswap_32big(0xc464192dU));

                    WR1_PROG(REG_00D0H, 0x08000085U);
                    WR1_PROG(REG_00B0H, 0x00000801U);
                    WR1_PROG(REG_0000H, 0x00430009U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_00B0H, 0x00000802U);
                    WR1_PROG(REG_0000H, 0x00430009U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_00D4H, 0x00000000U);

                    r_rsip_func101(bswap_32big(0x19b87247U),
                                   bswap_32big(0x780d8304U),
                                   bswap_32big(0xd04f7377U),
                                   bswap_32big(0x7b87f7a5U));
                }
                else
                {
                    r_rsip_func100(bswap_32big(0x02ba18f6U),
                                   bswap_32big(0x4ee57478U),
                                   bswap_32big(0x6f2bba21U),
                                   bswap_32big(0x3c9a3f05U));

                    WR1_PROG(REG_00D0H, 0x08000085U);
                    WR1_PROG(REG_00B0H, 0x0000181eU);
                    WR1_PROG(REG_0000H, 0x00430011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func100(bswap_32big(0xdfed9f08U),
                                   bswap_32big(0x4b7692acU),
                                   bswap_32big(0xdc353e84U),
                                   bswap_32big(0x1c8d3e52U));
                    WR1_PROG(REG_00D0H, 0x08000095U);
                    WR1_PROG(REG_0000H, 0x00430011U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_00D4H, 0x40000000U);

                    r_rsip_func101(bswap_32big(0x0e1024b3U),
                                   bswap_32big(0x7021196bU),
                                   bswap_32big(0x2033f964U),
                                   bswap_32big(0xeea5f245U));
                }

                WR1_PROG(REG_0094H, 0x0000b400U);
                WR1_PROG(REG_0094H, 0xa6a6a6a6U);
                WR1_PROG(REG_0094H, 0x00003420U);

                WR1_PROG(REG_0094H, 0x0000b480U);
                WR1_PROG(REG_0094H, 0x00000001U);

                WR1_PROG(REG_0094H, 0x000008c6U);

                WR1_PROG(REG_0094H, 0x00036ca5U);

                for (jLoop = 0U; jLoop <= 5U; jLoop++)
                {
                    WR1_PROG(REG_0094H, 0x000008e7U);

                    for (iLoop = 1; iLoop <= ((int32_t)WRAPPED_KEY_SIZE - 2) / 2; iLoop++)
                    {
                        WR1_PROG(REG_00D0H, 0x0a008105U);
                        WR1_PROG(REG_009CH, 0x81020000U);
                        WR1_PROG(REG_0000H, 0x00490009U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);
                        WR1_PROG(REG_009CH, 0x81820007U);
                        WR1_PROG(REG_0000H, 0x00490009U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_009CH, 0x80040000U);
                        WR1_PROG(REG_0000H, 0x03410011U);
                        WAIT_STS(REG_0004H, 30, 0);
                        WR1_PROG(REG_0040H, 0x00001800U);

                        WR1_PROG(REG_0094H, 0x00000824U);

                        WR1_PROG(REG_0094H, 0x00003c47U);
                        WR1_PROG(REG_0094H, 0x0000a4e0U);
                        WR1_PROG(REG_0094H, 0x00000004U);
                        WR1_PROG(REG_0094H, 0x00003c67U);
                        WR1_PROG(REG_0094H, 0x0000a4e0U);
                        WR1_PROG(REG_0094H, 0x00000004U);

                        WR1_PROG(REG_0094H, 0x00002c80U);

                        r_rsip_func101(bswap_32big(0x4aa91872U),
                                       bswap_32big(0x45719322U),
                                       bswap_32big(0xec84a8c3U),
                                       bswap_32big(0x88e38962U));
                    }

                    WR1_PROG(REG_0094H, 0x380008e5U);
                    WR1_PROG(REG_009CH, 0x00000080U);
                    WR1_PROG(REG_0040H, 0x00270000U);

                    WR1_PROG(REG_0040H, 0x00402000U);

                    WR1_PROG(REG_0094H, 0x00002cc0U);

                    r_rsip_func101(bswap_32big(0x97645728U),
                                   bswap_32big(0xab58f6b5U),
                                   bswap_32big(0x56ffa4c1U),
                                   bswap_32big(0x25fdc315U));
                }

                WR1_PROG(REG_0094H, 0x380088c0U);
                WR1_PROG(REG_0094H, 0x00000006U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                r_rsip_func100(bswap_32big(0xd5001315U),
                               bswap_32big(0x2db4002eU),
                               bswap_32big(0xd3dd7366U),
                               bswap_32big(0x32e5234dU));
                WR1_PROG(REG_009CH, 0x81020000U);
                WR1_PROG(REG_0008H, 0x0000500aU);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &OutData_Text[0]);
                WAIT_STS(REG_0008H, 30, 1);
                RD1_ADDR(REG_002CH, &OutData_Text[1]);

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0094H, 0x00000863U);

                WR1_PROG(REG_0094H, 0x000368a5U);

                for (iLoop = 2U; iLoop < (int32_t)WRAPPED_KEY_SIZE; )
                {
                    WR1_PROG(REG_0094H, 0x000008c6U);
                    WR1_PROG(REG_0094H, 0x34202865U);
                    WR1_PROG(REG_0094H, 0x2000d0c0U);

                    WR1_PROG(REG_0094H, 0x00007c06U);
                    WR1_PROG(REG_0040H, 0x00602000U);

                    r_rsip_func100(bswap_32big(0xbdb585fdU),
                                   bswap_32big(0x9d45a008U),
                                   bswap_32big(0x5d0e13e8U),
                                   bswap_32big(0x7fd186daU));
                    WR1_PROG(REG_009CH, 0x81820007U);
                    WR1_PROG(REG_0008H, 0x0000500aU);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD1_ADDR(REG_002CH, &OutData_Text[iLoop]);
                    WAIT_STS(REG_0008H, 30, 1);
                    RD1_ADDR(REG_002CH, &OutData_Text[iLoop + 1]);

                    WR1_PROG(REG_0094H, 0x0000a4e0U);
                    WR1_PROG(REG_0094H, 0x00000008U);

                    WR1_PROG(REG_0094H, 0x00002c60U);

                    r_rsip_func101(bswap_32big(0x4ab949dcU),
                                   bswap_32big(0xdc9b73d0U),
                                   bswap_32big(0xd4384f8dU),
                                   bswap_32big(0x6b3f7f5eU));
                    iLoop = iLoop + 2;
                }

                WR1_PROG(REG_0094H, 0x38000865U);
                WR1_PROG(REG_009CH, 0x00000080U);
                WR1_PROG(REG_0040H, 0x00270000U);

                WR1_PROG(REG_0040H, 0x00402000U);

                r_rsip_func102(bswap_32big(0xba55a60fU),
                               bswap_32big(0x027a4732U),
                               bswap_32big(0x63d49133U),
                               bswap_32big(0xc7ed8571U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_PASS;
            }
        }
    }
}
