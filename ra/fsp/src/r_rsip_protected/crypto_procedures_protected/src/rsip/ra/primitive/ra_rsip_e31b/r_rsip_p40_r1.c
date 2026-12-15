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

rsip_ret_t r_rsip_p40 (const uint32_t InData_LC[], const uint32_t InData_SharedKeyIndex[])
{
    uint32_t OFS_ADR = 0U;

    if (RD1_MASK(REG_006CH, 0x00000017U) != 0)
    {
        return RSIP_RET_RESOURCE_CONFLICT;
    }
    else
    {
        ;
    }

    WR1_PROG(REG_0070H, 0x00400001U);
    WR1_PROG(REG_004CH, 0x00000000U);

    r_rsip_func048(InData_LC);

    WR1_PROG(REG_0094H, 0x0000b440U);
    WR1_PROG(REG_0094H, 0x00000080U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000041U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x0000007FU);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000032U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000005U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000028U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000017U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0x00000023U);
    WR1_PROG(REG_0094H, 0x10003440U);

    WR1_PROG(REG_0094H, 0x00007c02U);
    WR1_PROG(REG_0040H, 0x00602000U);

    if (InData_LC[0] == 65)
    {
        WR1_PROG(REG_0040H, 0x00b10000U);
        WR1_PROG(REG_0040H, 0x00aa0000U);
        WR1_PROG(REG_0040H, 0x00290000U);
        WR1_PROG(REG_0040H, 0x00280000U);

        r_rsip_func101(bswap_32big(0x544a2384U), bswap_32big(0x5abefbfcU), bswap_32big(0xcec954b1U), bswap_32big(0x35afbdf1U));
    }
    else if (InData_LC[0] == 127)
    {
        WR1_PROG(REG_0040H, 0x00bf0000U);
        WR1_PROG(REG_0040H, 0x00aa0000U);
        WR1_PROG(REG_0040H, 0x00a90000U);
        WR1_PROG(REG_0040H, 0x00a80000U);

        r_rsip_func101(bswap_32big(0xb5f34a32U), bswap_32big(0x79120417U), bswap_32big(0x10c417efU), bswap_32big(0x93e0b31fU));
    }
    else if (InData_LC[0] == 50)
    {
        WR1_PROG(REG_0040H, 0x00b20000U);
        WR1_PROG(REG_0040H, 0x002a0000U);
        WR1_PROG(REG_0040H, 0x00a90000U);
        WR1_PROG(REG_0040H, 0x00a80000U);

        r_rsip_func101(bswap_32big(0x290db4e1U), bswap_32big(0x88b1f5ffU), bswap_32big(0xb461354eU), bswap_32big(0x95b2d1dfU));
    }
    else if (InData_LC[0] == 5)
    {
        WR1_PROG(REG_0040H, 0x00b50000U);
        WR1_PROG(REG_0040H, 0x002a0000U);
        WR1_PROG(REG_0040H, 0x00290000U);
        WR1_PROG(REG_0040H, 0x00280000U);

        r_rsip_func101(bswap_32big(0x4c272f8dU), bswap_32big(0xe66878f0U), bswap_32big(0x1703729eU), bswap_32big(0x1e011653U));
    }
    else if (InData_LC[0] == 40)
    {
        WR1_PROG(REG_0040H, 0x00b80000U);
        WR1_PROG(REG_0040H, 0x002a0000U);
        WR1_PROG(REG_0040H, 0x00a90000U);
        WR1_PROG(REG_0040H, 0x00280000U);

        r_rsip_func101(bswap_32big(0x07c688c1U), bswap_32big(0x205fd6a4U), bswap_32big(0x5513266cU), bswap_32big(0x42eb9f05U));
    }
    else if (InData_LC[0] == 23)
    {
        WR1_PROG(REG_0040H, 0x00b70000U);
        WR1_PROG(REG_0040H, 0x002a0000U);
        WR1_PROG(REG_0040H, 0x00290000U);
        WR1_PROG(REG_0040H, 0x00a80000U);

        r_rsip_func101(bswap_32big(0xe713a631U), bswap_32big(0x12aa6fc9U), bswap_32big(0x95ba2fe0U), bswap_32big(0x18d46c07U));
    }
    else if (InData_LC[0] == 35)
    {
        WR1_PROG(REG_0040H, 0x00b30000U);
        WR1_PROG(REG_0040H, 0x002a0000U);
        WR1_PROG(REG_0040H, 0x00a90000U);
        WR1_PROG(REG_0040H, 0x00280000U);

        r_rsip_func101(bswap_32big(0x9d60e79eU), bswap_32big(0x7b7183d0U), bswap_32big(0x90d57ddfU), bswap_32big(0x5e4cd9abU));
    }
    else
    {
        WR1_PROG(REG_0094H, 0x38000c42U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func101(bswap_32big(0x855b93d0U), bswap_32big(0x510a04b7U), bswap_32big(0x736ed357U), bswap_32big(0x02d1236bU));
    }

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010020U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(InData_SharedKeyIndex[0]));
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x3420a820U);
    WR1_PROG(REG_0094H, 0x00000010U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    r_rsip_func100(bswap_32big(0x3f0677daU), bswap_32big(0xf1eea31fU), bswap_32big(0x504a8e5eU), bswap_32big(0x040a9b71U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xb4cf1e44U), bswap_32big(0x94624bd9U), bswap_32big(0x972ef1d9U), bswap_32big(0x8c1ba575U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        OFS_ADR = InData_SharedKeyIndex[0] << 3;

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000040U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0x8e9f5747U), bswap_32big(0xbe2d20c8U), bswap_32big(0x98daf39fU), bswap_32big(0x5d9668e5U));
        r_rsip_func058(OFS_ADR);

        WR1_PROG(REG_0014H, 0x000000a7U);
        WR1_PROG(REG_009CH, 0x800100e0U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000040U));
        WR1_PROG(REG_0024H, 0x00000000U);

        r_rsip_func101(bswap_32big(0xe40b2a8bU), bswap_32big(0x8e4fa402U), bswap_32big(0x389cc975U), bswap_32big(0x467e1dabU));
        r_rsip_func040();

        WR1_PROG(REG_00D4H, 0x40000100U);
        WR1_PROG(REG_00D0H, 0xf7009d07U);
        WR1_PROG(REG_00D8H, 0x20011400U);
        WR1_PROG(REG_0000H, 0x00480021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B0H, 0x000014b8U);
        WR1_PROG(REG_0000H, 0x00c10021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B0H, 0x000004b2U);
        WR1_PROG(REG_0000H, 0x00c00005U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_009CH, 0x81010000U);
        WR1_PROG(REG_0000H, 0x00c90005U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00D4H, 0x40000000U);
        WR1_PROG(REG_00D0H, 0x07008d05U);
        WR1_PROG(REG_0000H, 0x00480011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_00D0H, 0x9c100005U);
        WR1_PROG(REG_0000H, 0x00410011U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        r_rsip_func100(bswap_32big(0x265d2effU), bswap_32big(0x08dc09aaU), bswap_32big(0x5525f349U), bswap_32big(0x9273f0acU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0xfc748193U), bswap_32big(0x5cc16a24U), bswap_32big(0x813cbff5U), bswap_32big(0xd72a8b3dU));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_KEY_FAIL;
        }
        else
        {
            r_rsip_func100(bswap_32big(0x65a71cc7U), bswap_32big(0x3db922f3U), bswap_32big(0x175041f4U), bswap_32big(0x3dd2abbdU));
            WR1_PROG(REG_00D0H, 0x4a470044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_00D0H, 0x0e4704c4U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0152db38U));

            WR1_PROG(REG_00D0H, 0x4a040044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_00D0H, 0x0e040504U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x01c44612U));

            WR1_PROG(REG_00B0H, 0x000004b3U);
            WR1_PROG(REG_0000H, 0x00c10009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00B0H, 0x000004b4U);
            WR1_PROG(REG_0000H, 0x00c10009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0078H, 0x00000222U);

            r_rsip_func102(bswap_32big(0x7502c10eU), bswap_32big(0xd682eab0U), bswap_32big(0xe1364f5cU), bswap_32big(0x6c2ab802U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_PASS;
        }
    }
}
