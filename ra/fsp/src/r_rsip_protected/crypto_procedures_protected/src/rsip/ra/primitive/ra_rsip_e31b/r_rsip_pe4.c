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

rsip_ret_t r_rsip_pe4 (const uint32_t InData_HashType[], const uint32_t InData_EncSecret[], uint32_t OutData_KeyIndex[])
{
    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00e40001U);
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

    r_rsip_func100(bswap_32big(0x051a8f90U), bswap_32big(0xd7d0983dU), bswap_32big(0x513b3712U), bswap_32big(0x1985eea1U));
    WR1_PROG(REG_0094H, 0x00007c04U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x000000e4U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x96190cc8U), bswap_32big(0x3ad6c6f8U), bswap_32big(0x04b0412fU), bswap_32big(0x2e9c7ff8U));
        r_rsip_func407(InData_EncSecret);

        r_rsip_func101(bswap_32big(0xa83208f5U), bswap_32big(0x990058f1U), bswap_32big(0xe83cdf48U), bswap_32big(0x18536b29U));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x000000e4U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x5811320dU), bswap_32big(0x239d2f9aU), bswap_32big(0xabdc48b1U), bswap_32big(0xc8f1362cU));
        r_rsip_func410(InData_EncSecret);

        r_rsip_func101(bswap_32big(0xb951e80dU), bswap_32big(0xa63faaf2U), bswap_32big(0xdf2cdef6U), bswap_32big(0xbe75f548U));
    }

    r_rsip_func100(bswap_32big(0xd9726068U), bswap_32big(0xbca1c96dU), bswap_32big(0x64e3daeeU), bswap_32big(0x0aec79ddU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x9becc7d9U), bswap_32big(0x571cac8fU), bswap_32big(0xa2a0e631U), bswap_32big(0xf3b02f9dU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x000000e4U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0xb6c6094cU), bswap_32big(0x2fdd183aU), bswap_32big(0x9ad12f44U), bswap_32big(0x6c669d45U));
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
        WR1_PROG(REG_002CH, bswap_32big(0x000000e4U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0xbd858954U), bswap_32big(0x5bd70386U), bswap_32big(0x70b56a81U), bswap_32big(0xa88138ccU));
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
        WR1_PROG(REG_002CH, bswap_32big(0x000000e4U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0xc5ae0780U), bswap_32big(0xfb1ffb98U), bswap_32big(0x319a7673U), bswap_32big(0x7596169bU));
        r_rsip_func144();

        r_rsip_func100(bswap_32big(0x2e1948c6U), bswap_32big(0x9e054578U), bswap_32big(0xea7189afU), bswap_32big(0x4997c473U));
        WR1_PROG(REG_0094H, 0x00007c04U);
        WR1_PROG(REG_0040H, 0x00600000U);

        if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
        {
            r_rsip_func100(bswap_32big(0x41fb7155U), bswap_32big(0x54079772U), bswap_32big(0xf283b538U), bswap_32big(0xb2f94d4fU));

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

            r_rsip_func100(bswap_32big(0xfbfea957U), bswap_32big(0xb3e3be46U), bswap_32big(0xac636f6fU), bswap_32big(0xa31c5dc9U));
            WR1_PROG(REG_00D4H, 0x40000100U);
            WR1_PROG(REG_00D0H, 0xe7008d07U);
            WR1_PROG(REG_0000H, 0x00400021U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0008H, 0x00001022U);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[9]);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[13]);

            r_rsip_func100(bswap_32big(0x282b0bc9U), bswap_32big(0x62d6fba2U), bswap_32big(0xfa30c8f7U), bswap_32big(0x4d9e698cU));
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

            r_rsip_func101(bswap_32big(0x3ba8208dU), bswap_32big(0xe6d58c3cU), bswap_32big(0x783789f3U), bswap_32big(0xbd117507U));
        }
        else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
        {
            r_rsip_func100(bswap_32big(0x1455e3bcU), bswap_32big(0xb2c5b209U), bswap_32big(0x27e6090fU), bswap_32big(0x2c12410aU));

            WR1_PROG(REG_00B0H, 0x00009806U);
            WR1_PROG(REG_00D4H, 0x40000200U);
            WR1_PROG(REG_00D0H, 0xe7009d07U);
            WR1_PROG(REG_0000H, 0x00430031U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0008H, 0x00001032U);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[1]);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[5]);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[9]);

            r_rsip_func100(bswap_32big(0x4668ac0eU), bswap_32big(0xc2bfcd04U), bswap_32big(0xbc277cabU), bswap_32big(0xe1886b72U));
            WR1_PROG(REG_00D4H, 0x40000000U);
            WR1_PROG(REG_00D0H, 0xe7008d07U);
            WR1_PROG(REG_0000H, 0x00400011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0008H, 0x00001012U);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_KeyIndex[13]);

            r_rsip_func100(bswap_32big(0x346bfb11U), bswap_32big(0x5d40ff0dU), bswap_32big(0x66ace524U), bswap_32big(0x04d85ed9U));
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

            r_rsip_func101(bswap_32big(0x079e2a6bU), bswap_32big(0xb60f4af8U), bswap_32big(0xc1677b94U), bswap_32big(0xce51a06cU));
        }

        r_rsip_func100(bswap_32big(0x2c924a12U), bswap_32big(0x39d3db4aU), bswap_32big(0x8a6d2616U), bswap_32big(0x5e572b17U));
        WR1_PROG(REG_009CH, 0x81010000U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &OutData_KeyIndex[0]);

        r_rsip_func102(bswap_32big(0x61b0816cU), bswap_32big(0x1ab774c3U), bswap_32big(0x015380feU), bswap_32big(0xb352f757U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
