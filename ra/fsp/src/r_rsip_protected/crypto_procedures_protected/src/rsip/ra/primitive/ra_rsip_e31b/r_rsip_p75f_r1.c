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

rsip_ret_t r_rsip_p75f (const uint32_t InData_Cmd[],
                        const uint32_t InData_Msg[],
                        const uint32_t InData_MAC[],
                        const uint32_t InData_length[],
                        uint32_t       MAX_CNT,
                        uint32_t       OutData_MAC[])
{
    r_rsip_chain_wait_transfer_end();
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    WAIT_STS(REG_0118H, 0, 1);

    WR1_PROG(REG_0014H, 0x00020064U);

    r_rsip_func_sub_writeby16words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

    WR1_PROG(REG_0014H, 0x00000000U);
    WAIT_STS(REG_0118H, 8, 0);
    WR1_PROG(REG_0040H, 0x00001600U);

    WAIT_STS(REG_0118H, 4, 1);

    WR1_PROG(REG_0094H, 0x38008880U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_0094H, 0x1000b480U);
    WR1_PROG(REG_0094H, 0x00000001U);

    WR1_PROG(REG_0094H, 0x38008880U);
    WR1_PROG(REG_0094H, 0x00000004U);
    WR1_PROG(REG_0094H, 0x1000b480U);
    WR1_PROG(REG_0094H, 0x00000002U);

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010000U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Cmd[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x38000c00U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xd85fa867U),
                   bswap_32big(0x6656b0d6U),
                   bswap_32big(0xf080b70dU),
                   bswap_32big(0xe9cdabcaU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func100(bswap_32big(0x9348906aU), bswap_32big(0xa446707cU), bswap_32big(0x4e163783U),
                       bswap_32big(0xb1c1878fU));

        WR1_PROG(REG_0094H, 0x00007c04U);
        WR1_PROG(REG_0040H, 0x00600000U);

        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
        {
            r_rsip_func100(bswap_32big(0xc4a38f59U), bswap_32big(0xafdb66bfU), bswap_32big(0xdac2c921U), bswap_32big(0x5e3fe4fdU));
            WR1_PROG(REG_0008H, 0x0000401eU);
            WAIT_STS(REG_0008H, 30, 1);
            RD7_ADDR(REG_002CH, &OutData_MAC[0]);

            r_rsip_func102(bswap_32big(0x853dd0efU), bswap_32big(0xe3eae2faU), bswap_32big(0x2782eee1U), bswap_32big(0x8d370deaU));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
        {
            r_rsip_func100(bswap_32big(0x474879c0U), bswap_32big(0x1e6d77d1U), bswap_32big(0x51bca3ceU), bswap_32big(0x9561f084U));
            WR1_PROG(REG_0008H, 0x00004022U);
            WAIT_STS(REG_0008H, 30, 1);
            RD8_ADDR(REG_002CH, &OutData_MAC[0]);

            r_rsip_func102(bswap_32big(0xfdf8ac3fU), bswap_32big(0x7cf541daU), bswap_32big(0x1a1a52fcU),
                           bswap_32big(0x7439a050U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000005U)
        {
            r_rsip_func100(bswap_32big(0xa9d6a071U), bswap_32big(0x3492c897U), bswap_32big(0x5cdb0b79U),
                           bswap_32big(0x496bc128U));
            WR1_PROG(REG_0008H, 0x00004032U);
            WAIT_STS(REG_0008H, 30, 1);
            RD12_ADDR(REG_002CH, &OutData_MAC[0]);

            r_rsip_func102(bswap_32big(0x56fd5924U), bswap_32big(0xb22efa91U), bswap_32big(0xd6cd929fU),
                           bswap_32big(0xdd7f8b21U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
        {
            r_rsip_func100(bswap_32big(0x4a830708U), bswap_32big(0x60fcb91fU), bswap_32big(0xf759cb07U),
                           bswap_32big(0x1a24ba4dU));
            WR1_PROG(REG_0008H, 0x00004042U);
            WAIT_STS(REG_0008H, 30, 1);
            RD16_ADDR(REG_002CH, &OutData_MAC[0]);

            r_rsip_func102(bswap_32big(0x95a991e8U), bswap_32big(0x1d166a8dU), bswap_32big(0x75aa1788U),
                           bswap_32big(0x092c9a90U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);
        }

        return RSIP_RET_PASS;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x046451bcU), bswap_32big(0x7d554527U), bswap_32big(0x2cee49ecU),
                       bswap_32big(0xf27e3996U));

        WR1_PROG(REG_0014H, 0x000000c7U);
        WR1_PROG(REG_009CH, 0x80010020U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, InData_length[0]);
        WR1_PROG(REG_0024H, 0x00000000U);

        WR1_PROG(REG_0094H, 0x00007c04U);
        WR1_PROG(REG_0040H, 0x00600000U);

        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_0094H, 0x0000b440U);
            WR1_PROG(REG_0094H, 0x0000001cU);

            r_rsip_func101(bswap_32big(0x1d464d3cU), bswap_32big(0xd45a2011U), bswap_32big(0x01969f49U), bswap_32big(0xddca97daU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_0094H, 0x0000b440U);
            WR1_PROG(REG_0094H, 0x00000020U);

            r_rsip_func101(bswap_32big(0x1c9cfe67U), bswap_32big(0x5636c0ccU), bswap_32big(0xe6d51b0dU),
                           bswap_32big(0x16323f54U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_0094H, 0x0000b440U);
            WR1_PROG(REG_0094H, 0x00000030U);

            r_rsip_func101(bswap_32big(0x8aa76c8bU), bswap_32big(0x42978581U), bswap_32big(0x74be5eefU),
                           bswap_32big(0xacd712baU));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_0094H, 0x0000b440U);
            WR1_PROG(REG_0094H, 0x00000040U);

            r_rsip_func101(bswap_32big(0x03a92fefU), bswap_32big(0x0d4beb81U), bswap_32big(0x774d9161U),
                           bswap_32big(0x5899b122U));
        }

        WR1_PROG(REG_0094H, 0x3420a820U);
        WR1_PROG(REG_0094H, 0x00000004U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        WR1_PROG(REG_0094H, 0x34202841U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00270000U);

        r_rsip_func100(bswap_32big(0xe8cf2865U), bswap_32big(0xe1020280U), bswap_32big(0x52ae9459U),
                       bswap_32big(0x90e3191eU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0x7705b7bdU), bswap_32big(0x8910d4ceU), bswap_32big(0xa0523fa1U),
                           bswap_32big(0x3bf635d7U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            r_rsip_func100(bswap_32big(0x207e1cb3U), bswap_32big(0xca600c3dU), bswap_32big(0x6116f968U),
                           bswap_32big(0x3c19e81dU));

            WR1_PROG(REG_0094H, 0x000008c6U);

            WR1_PROG(REG_0094H, 0x000008a5U);

            WR1_PROG(REG_0094H, 0x0000a440U);
            WR1_PROG(REG_0094H, 0x0000000fU);
            WR1_PROG(REG_0094H, 0x00046842U);
            WR1_PROG(REG_0094H, 0x00026c42U);

            WR1_PROG(REG_009CH, 0x81010040U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            for (iLoop = 0U; iLoop < S_RAM[0]; )
            {
                r_rsip_func100(bswap_32big(0xbf0fa660U), bswap_32big(0x3855a3a6U), bswap_32big(0x6076c56bU), bswap_32big(0x68469a78U));

                WR1_PROG(REG_0094H, 0x000008e7U);

                WR1_PROG(REG_0094H, 0x00000863U);

                WR1_PROG(REG_0094H, 0x380088c0U);
                WR1_PROG(REG_0094H, 0x00000004U);
                WR1_PROG(REG_0094H, 0x2000d060U);

                WR1_PROG(REG_0094H, 0x38008880U);
                WR1_PROG(REG_0094H, 0x00000001U);
                WR1_PROG(REG_0094H, 0x2000d060U);

                WR1_PROG(REG_0094H, 0x00007c03U);
                WR1_PROG(REG_0040H, 0x00600000U);

                if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_009CH, 0x80830007U);
                    WR1_PROG(REG_0000H, 0x0345000dU);

                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0014H, 0x000002c1U);
                    WR1_PROG(REG_00D0H, 0x08000045U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR3_ADDR(REG_002CH, &InData_MAC[iLoop]);
                    WR1_PROG(REG_0014H, 0x000000a1U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                    r_rsip_func101(bswap_32big(0x924a34a3U), bswap_32big(0x6deb3f71U), bswap_32big(0xce2cab3bU), bswap_32big(0x446e1c2cU));
                }
                else
                {
                    WR1_PROG(REG_009CH, 0x80840007U);
                    WR1_PROG(REG_0000H, 0x03450011U);

                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    WR1_PROG(REG_0014H, 0x000003c1U);
                    WR1_PROG(REG_00D0H, 0x08000045U);
                    WAIT_STS(REG_0014H, 31, 1);
                    WR4_ADDR(REG_002CH, &InData_MAC[iLoop]);

                    r_rsip_func101(bswap_32big(0x64afd76bU), bswap_32big(0xecafa8b3U), bswap_32big(0x43fbbea0U), bswap_32big(0xbe73fb26U));
                }

                WR1_PROG(REG_0094H, 0x00000800U);
                for (jLoop = 0U; jLoop < 16U; jLoop++)
                {
                    WR1_PROG(REG_0094H, 0x3c0028a1U);
                    WR1_PROG(REG_0094H, 0x12003c07U);
                    WR1_PROG(REG_0094H, 0x00002ce0U);
                    WR1_PROG(REG_0094H, 0x00002ca0U);
                }

                WR1_PROG(REG_00D0H, 0x9c000005U);
                WR1_PROG(REG_0094H, 0x000008e7U);
                WR1_PROG(REG_009CH, 0x81840007U);
                WR1_PROG(REG_0000H, 0x00490011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0094H, 0x0000a4c0U);
                WR1_PROG(REG_0094H, 0x00000004U);

                r_rsip_func101(bswap_32big(0x0f8771faU),
                               bswap_32big(0x7c4e1a3aU),
                               bswap_32big(0x835293bdU),
                               bswap_32big(0x98dcb3bcU));
                iLoop = iLoop + 4U;
            }

            WR1_PROG(REG_0094H, 0x000008c2U);

            WR1_PROG(REG_0094H, 0x00007c06U);
            WR1_PROG(REG_0040H, 0x00602000U);

            r_rsip_func100(bswap_32big(0xdc01305fU), bswap_32big(0x09b25a6bU), bswap_32big(0x69a80750U),
                           bswap_32big(0x1023eeb8U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func102(bswap_32big(0xb46a23dfU),
                               bswap_32big(0x15bbdfbfU),
                               bswap_32big(0xe9a18314U),
                               bswap_32big(0x5b71cba8U));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_FAIL;
            }
            else
            {
                r_rsip_func100(bswap_32big(0x8d342c91U), bswap_32big(0x439b8798U), bswap_32big(0x3dc98ce0U), bswap_32big(0x7cfe2aadU));
                WR1_PROG(REG_003CH, 0x00000030U);

                r_rsip_func102(bswap_32big(0x14ccfe44U), bswap_32big(0x61147231U), bswap_32big(0x893f2f67U), bswap_32big(0x1d8ab0ddU));
                WR1_PROG(REG_006CH, 0x00000040U);
                WAIT_STS(REG_0020H, 12, 0);

                return RSIP_RET_PASS;
            }
        }
    }
}
