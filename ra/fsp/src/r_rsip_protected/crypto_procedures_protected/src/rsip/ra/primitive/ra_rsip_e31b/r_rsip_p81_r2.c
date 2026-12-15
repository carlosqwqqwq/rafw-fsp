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

rsip_ret_t r_rsip_p81_start_lbist (void)
{
    WR1_PROG(REG_008CH, 0x00000001U);
    return RSIP_RET_LBIST_CHECK_BUSY;
}

rsip_ret_t r_rsip_p81_after_lbist (void)
{
    if (RD1_MASK(REG_0090H, 0xFFFFFFFFU) != 0x0003c93cU)
    {
        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_000CH, 0x38c60eedU);
        WR1_PROG(REG_0048H, 0x00000000U);

        WR1_PROG(REG_0008H, 0x00000001U);
        WR1_PROG(REG_0010H, 0x00001401U);

        if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
        {
            return RSIP_RET_RESOURCE_CONFLICT;
        }
        else
        {
            ;
        }

        WR1_PROG(REG_00C0H, 0x00000001U);
        WR1_PROG(REG_00E0H, 0x00000001U);

        WR1_PROG(REG_0070H, 0x00818001U);
        WR1_PROG(REG_0078H, 0x00000d00U);

        WR1_PROG(REG_00C4H, 0x00008002U);

        WR1_PROG(REG_0014H, 0x000003a1U);
        r_rsip_func101(0xef9bb52aU, 0x54ad2894U, 0x6b08d1a9U, 0xeae8e320U);
        WR1_PROG(REG_00C4H, 0x00000000U);

        WR1_PROG(REG_0014H, 0x000003a1U);
        WR1_PROG(REG_00D0H, 0x0a0700f5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR4_PROG(REG_002CH, 0xbf9d9190U, 0xbf387b4eU, 0x23970d86U, 0x69db537aU);

        r_rsip_func101(0x0c6754d5U, 0xf643f4e3U, 0x60caaeadU, 0x89bff47dU);

        r_rsip_func100(0xa6367f4aU, 0xd9e3274bU, 0xb45041ccU, 0x8115d1a0U);

        WR1_PROG(REG_0008H, 0x00020000U);

        if (CHCK_STS(REG_0020H, 13, 0))
        {
            WR1_PROG(REG_006CH, 0x00000020U);

            return RSIP_RET_FAIL;
        }
        else
        {
            WR1_PROG(REG_0038H, 0x000000F1U);

            WR1_PROG(REG_0070H, 0x00008002U);
            WR1_PROG(REG_0078H, 0x00000d01U);

            WR1_PROG(REG_0070H, 0x00008001U);

            WR1_PROG(REG_0078H, 0x00000220U);

            r_rsip_func102(0x9409db90U, 0x12eef65cU, 0xc961e9bdU, 0x7ce5b6deU);
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_PASS;
        }
    }
}

rsip_ret_t r_rsip_p81 (void)
{
    r_rsip_p81_start_lbist();

    WAIT_STS(REG_008CH, 1, 0);

    return r_rsip_p81_after_lbist();
}
