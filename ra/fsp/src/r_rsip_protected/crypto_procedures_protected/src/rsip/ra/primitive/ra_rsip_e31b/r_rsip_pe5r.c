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

rsip_ret_t r_rsip_pe5r (const uint32_t InData_KeyType[],
                        const uint32_t InData_KeyIndex[],
                        const uint32_t InData_HashType[],
                        const uint32_t InData_State[])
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
        WR1_PROG(REG_00F4H, 0x00001050U);

        r_rsip_func101(bswap_32big(0xdf6e1a9aU), bswap_32big(0x880b9fd7U), bswap_32big(0xad9c069eU), bswap_32big(0x2be9492dU));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_00F4H, 0x000010a0U);

        r_rsip_func101(bswap_32big(0x41bef255U), bswap_32big(0x0497c452U), bswap_32big(0x718e78e0U), bswap_32big(0x6a5e4495U));
    }

    WR1_PROG(REG_00F8H, 0x00000003U);

    WR1_PROG(REG_0094H, 0x38000c21U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00270000U);

    r_rsip_func100(bswap_32big(0x71a1138bU), bswap_32big(0x8c2959aaU), bswap_32big(0xd94e4186U), bswap_32big(0x90523153U));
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
        r_rsip_func101(bswap_32big(0x5a60e3f2U), bswap_32big(0x096fd399U), bswap_32big(0x2819978cU), bswap_32big(0x494f3ac5U));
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
        r_rsip_func101(bswap_32big(0x5456603aU), bswap_32big(0x4ec243f1U), bswap_32big(0x407e5914U), bswap_32big(0x0b50be58U));
    }

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x800100c0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_KeyIndex[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000e502U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x3d1864e2U), bswap_32big(0x075e7372U), bswap_32big(0x266bdae4U), bswap_32big(0xd2b91eecU));
    r_rsip_func243();

    WR1_PROG(REG_0094H, 0x000034c5U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000e502U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x9ff2aa16U), bswap_32big(0x5194d7bbU), bswap_32big(0x6ab3be75U), bswap_32big(0x838340e4U));
    r_rsip_func144();

    r_rsip_func100(bswap_32big(0xc7e02bd6U), bswap_32big(0x2c9c8f7aU), bswap_32big(0x0b837903U), bswap_32big(0x749f86a7U));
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

        r_rsip_func101(bswap_32big(0x2620a56cU), bswap_32big(0x7a880b40U), bswap_32big(0xb7e96960U), bswap_32big(0x6bd9e474U));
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

    r_rsip_func100(bswap_32big(0x4cc03fc2U), bswap_32big(0x856f1756U), bswap_32big(0xc922884bU), bswap_32big(0x0f689d11U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x16adcf83U), bswap_32big(0xa64d2fefU), bswap_32big(0xa15b3c84U), bswap_32big(0x6541fc53U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_KEY_FAIL;
    }
    else
    {
        WR1_PROG(REG_0014H, 0x00000040U);
        WR1_PROG(REG_0104H, InData_State[18]);
        WR1_PROG(REG_0014H, 0x00000040U);
        WR1_PROG(REG_0100H, InData_State[19]);

        for (iLoop = 0U; iLoop < 18U; iLoop++)
        {
            WR1_PROG(REG_0014H, 0x00000040U);
            WR1_PROG(REG_0110H, InData_State[iLoop]);
        }

        r_rsip_func101(bswap_32big(0x0df75d6eU), bswap_32big(0xb46371b9U), bswap_32big(0xeca564dbU), bswap_32big(0x411f61daU));

        return RSIP_RET_PASS;
    }
}
