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

rsip_ret_t r_rsip_p73f (const uint32_t InData_Msg[], uint32_t MAX_CNT, uint32_t OutData_MsgDigest[])
{
    r_rsip_chain_wait_transfer_end();
    WAIT_STS(REG_0118H, 0, 1);

    WR1_PROG(REG_0014H, 0x00020064U);

    r_rsip_func_sub_writeby16words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

    WR1_PROG(REG_0014H, 0x00000000U);
    WAIT_STS(REG_0118H, 8, 0);
    WR1_PROG(REG_0040H, 0x00001600U);

    WAIT_STS(REG_0118H, 4, 1);

    r_rsip_func100(bswap_32big(0xeebec116U),
                   bswap_32big(0xaf61d4fcU),
                   bswap_32big(0x612dd95fU),
                   bswap_32big(0xc01cde86U));
    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000003U);
    WR1_PROG(REG_0094H, 0x1000b400U);
    WR1_PROG(REG_0094H, 0x00000001U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000004U);
    WR1_PROG(REG_0094H, 0x1000b400U);
    WR1_PROG(REG_0094H, 0x00000002U);

    WR1_PROG(REG_0094H, 0x00007c00U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        r_rsip_func100(bswap_32big(0xaf896842U), bswap_32big(0xb886b004U), bswap_32big(0x45994986U),
                       bswap_32big(0xa066e6b1U));
        WR1_PROG(REG_0008H, 0x0000401eU);
        WAIT_STS(REG_0008H, 30, 1);
        RD7_ADDR(REG_002CH, &OutData_MsgDigest[0]);

        r_rsip_func102(bswap_32big(0x51264469U), bswap_32big(0x2bb7311bU), bswap_32big(0x47bcbe0aU),
                       bswap_32big(0x2644c4e6U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000002U)
    {
        r_rsip_func100(bswap_32big(0x23491e5bU), bswap_32big(0x18302ddcU), bswap_32big(0xa409de76U),
                       bswap_32big(0x64c192e9U));
        WR1_PROG(REG_0008H, 0x00004022U);
        WAIT_STS(REG_0008H, 30, 1);
        RD8_ADDR(REG_002CH, &OutData_MsgDigest[0]);

        r_rsip_func102(bswap_32big(0x32911a41U), bswap_32big(0xb1ce2a1fU), bswap_32big(0x7b4f94f4U),
                       bswap_32big(0xc46933c2U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000005U)
    {
        r_rsip_func100(bswap_32big(0x347355ceU), bswap_32big(0x1525bb63U), bswap_32big(0x7edab8ddU),
                       bswap_32big(0x35f7f78fU));
        WR1_PROG(REG_0008H, 0x00004032U);
        WAIT_STS(REG_0008H, 30, 1);
        RD12_ADDR(REG_002CH, &OutData_MsgDigest[0]);

        r_rsip_func102(bswap_32big(0x41bd3139U), bswap_32big(0x9c261c2cU), bswap_32big(0x51281224U),
                       bswap_32big(0x41df008aU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000006U)
    {
        r_rsip_func100(bswap_32big(0xe66376aaU), bswap_32big(0xec7b4c6aU), bswap_32big(0x9cbeb1baU),
                       bswap_32big(0x31ea22f7U));
        WR1_PROG(REG_0008H, 0x00004042U);
        WAIT_STS(REG_0008H, 30, 1);
        RD16_ADDR(REG_002CH, &OutData_MsgDigest[0]);

        r_rsip_func102(bswap_32big(0x5bf7b078U), bswap_32big(0x2b2afd58U), bswap_32big(0x02ad0f40U),
                       bswap_32big(0x241abfbfU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);
    }

    return RSIP_RET_PASS;
}
