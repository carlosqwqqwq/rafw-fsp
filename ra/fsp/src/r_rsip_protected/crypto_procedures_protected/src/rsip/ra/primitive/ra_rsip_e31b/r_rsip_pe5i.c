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

rsip_ret_t r_rsip_pe5i (const uint32_t InData_KeyType[],
                        const uint32_t InData_KeyIndex[],
                        const uint32_t InData_HashType[],
                        const uint32_t InData_MsgLen[])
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

    WR1_PROG(REG_0070H, 0x00e50001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000001c7U);
    WR1_PROG(REG_009CH, 0x80010020U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_KeyType[0]);
    WR1_PROG(REG_0024H, 0x00000000U);
    WR1_PROG(REG_009CH, 0x80010080U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_HashType[0]);

    WR1_PROG(REG_00F0H, 0x00000001U);

    r_rsip_func100(bswap_32big(0xd5bfe958U), bswap_32big(0x7b033109U), bswap_32big(0x07a537faU), bswap_32big(0x28491e79U));
    WR1_PROG(REG_0094H, 0x3420a880U);
    WR1_PROG(REG_0094H, 0x00000002U);
    WR1_PROG(REG_0094H, 0x2000b480U);
    WR1_PROG(REG_0094H, 0x00000001U);

    WR1_PROG(REG_0094H, 0x00007c04U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_00F4H, 0x00000050U);

        r_rsip_func101(bswap_32big(0x0f54c280U), bswap_32big(0x95ef572fU), bswap_32big(0xf5580c95U), bswap_32big(0x62ea6f3eU));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_00F4H, 0x000000a0U);

        r_rsip_func101(bswap_32big(0x8a97b7cdU), bswap_32big(0x3056ea60U), bswap_32big(0x16787bc7U), bswap_32big(0x726fa245U));
    }

    WR1_PROG(REG_00F8H, 0x00000003U);

    WR1_PROG(REG_0094H, 0x38000c21U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0xfea9ef4bU), bswap_32big(0x0346cf0aU), bswap_32big(0x5fc586ccU), bswap_32big(0x8b6e93f0U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x30003080U);
        WR1_PROG(REG_0094H, 0x00070020U);

        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x0000001bU);

        WR1_PROG(REG_0094H, 0x0000b460U);
        WR1_PROG(REG_0094H, 0x00000008U);

        WR1_PROG(REG_0094H, 0x00030040U);

        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x00000028U);

        WR1_PROG(REG_0094H, 0x0000b460U);
        WR1_PROG(REG_0094H, 0x0000000cU);

        WR1_PROG(REG_0094H, 0x00000080U);
        r_rsip_func101(bswap_32big(0xbdf7454eU), bswap_32big(0x0c085079U), bswap_32big(0x2d2b0f94U), bswap_32big(0x10ed2b65U));
    }
    else
    {
        WR1_PROG(REG_0094H, 0x30003080U);
        WR1_PROG(REG_0094H, 0x00070020U);

        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x015570a5U);

        WR1_PROG(REG_0094H, 0x0000b460U);
        WR1_PROG(REG_0094H, 0x00000010U);

        WR1_PROG(REG_0094H, 0x00030040U);

        WR1_PROG(REG_0094H, 0x0000b4a0U);
        WR1_PROG(REG_0094H, 0x012d7abdU);

        WR1_PROG(REG_0094H, 0x0000b460U);
        WR1_PROG(REG_0094H, 0x00000010U);

        WR1_PROG(REG_0094H, 0x00000080U);
        r_rsip_func101(bswap_32big(0xc086e963U), bswap_32big(0x802cb17cU), bswap_32big(0xe9d78670U), bswap_32big(0x8cce4f0aU));
    }

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x800100c0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_KeyIndex[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000e501U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0xaf3d88d6U), bswap_32big(0xe49581b3U), bswap_32big(0xb768740dU), bswap_32big(0xb320148fU));
    r_rsip_func243();

    WR1_PROG(REG_0094H, 0x000034c5U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000e501U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x7bd28d2dU), bswap_32big(0x136ebc0bU), bswap_32big(0x1d338da0U), bswap_32big(0x069d7cbaU));
    r_rsip_func144();

    r_rsip_func100(bswap_32big(0x5c7ec9e3U), bswap_32big(0xf23f5484U), bswap_32big(0x60ad2f2bU), bswap_32big(0x6adeb200U));
    WR1_PROG(REG_009CH, 0x81010060U);
    WR1_PROG(REG_0008H, 0x00005006U);
    WAIT_STS(REG_0008H, 30, 1);
    RD1_ADDR(REG_002CH, &S_RAM[0]);
    S_RAM[0] = bswap_32big(S_RAM[0]);

    WR1_PROG(REG_0094H, 0x000008e7U);
    WR1_PROG(REG_0014H, 0x000000a1U);
    WR1_PROG(REG_00D0H, 0x08000044U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

    WR1_PROG(REG_0014H, 0x000000a1U);
    WR1_PROG(REG_00D0H, 0x08000054U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

    for (iLoop = 0U; iLoop < S_RAM[0]; )
    {
        WR1_PROG(REG_0014H, 0x000003c1U);
        WR1_PROG(REG_00D4H, 0x40000000U);
        WR1_PROG(REG_00D0H, 0xf7008d05U);
        WAIT_STS(REG_0014H, 31, 1);
        WR4_ADDR(REG_002CH, &InData_KeyIndex[iLoop + 1]);

        WR1_PROG(REG_0000H, 0x01410011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_0094H, 0x0000a4e0U);
        WR1_PROG(REG_0094H, 0x00000004U);

        r_rsip_func101(bswap_32big(0xc509665aU), bswap_32big(0x0f1086ceU), bswap_32big(0x4b4ce6d2U), bswap_32big(0x263d631aU));
        iLoop = iLoop + 4U;
    }

    WR1_PROG(REG_0094H, 0x380008e3U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);
    WR1_PROG(REG_0040H, 0x00402000U);

    WR1_PROG(REG_0014H, 0x000003c1U);
    WR1_PROG(REG_00D4H, 0x40000000U);
    WR1_PROG(REG_00D0H, 0x07008d05U);
    WAIT_STS(REG_0014H, 31, 1);
    WR4_ADDR(REG_002CH, &InData_KeyIndex[iLoop + 1]);

    WR1_PROG(REG_00D0H, 0x9c100005U);
    WR1_PROG(REG_0000H, 0x00410011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    r_rsip_func100(bswap_32big(0xec985cbbU), bswap_32big(0x1d8a2f8dU), bswap_32big(0xbf3cc932U), bswap_32big(0xf8f1e5ffU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xde49c1e4U), bswap_32big(0x19c7c25fU), bswap_32big(0x1d8759adU), bswap_32big(0x9d43bda6U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_KEY_FAIL;
    }
    else
    {
        if ((InData_MsgLen[0] == 0) && (InData_MsgLen[1] == 0))
        {
            WR1_PROG(REG_0014H, 0x00000020U);
            WR1_PROG(REG_0104H, 0x00000000U);
            WR1_PROG(REG_0014H, 0x00000020U);
            WR1_PROG(REG_0100H, 0x00000080U);

            WR1_PROG(REG_00FCH, 0x00000001U);

            WAIT_STS(REG_0118H, 8, 0);

            WR1_PROG(REG_0014H, 0x00000020U);
            WR1_PROG(REG_0104H, 0x00000000U);
            WR1_PROG(REG_0014H, 0x00000020U);
            WR1_PROG(REG_0100H, 0x00000000U);

            WR1_PROG(REG_00FCH, 0x00000100U);

            r_rsip_func101(bswap_32big(0xd6b97c05U), bswap_32big(0x87df740dU), bswap_32big(0xc7dadd9cU), bswap_32big(0xdb67610bU));
        }
        else
        {
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0104H, InData_MsgLen[0]);
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0100H, InData_MsgLen[1]);

            WR1_PROG(REG_00FCH, 0x00000001U);

            r_rsip_func101(bswap_32big(0x4f800d18U), bswap_32big(0xa4a2bf28U), bswap_32big(0x7a84314cU), bswap_32big(0xd4448804U));
        }

        return RSIP_RET_PASS;
    }
}
