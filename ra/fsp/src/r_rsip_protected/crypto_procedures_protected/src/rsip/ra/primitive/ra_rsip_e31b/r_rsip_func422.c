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

void r_rsip_func422 (const uint32_t ARG1[], const uint32_t ARG2)
{
    WR1_PROG(REG_0094H, 0x0000b4e0U);
    WR1_PROG(REG_0094H, 0x00000010U);
    WR1_PROG(REG_0014H, 0x000003c7U);
    WR1_PROG(REG_009CH, 0x80840007U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, ARG1[ARG2 + 4]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, ARG1[ARG2 + 5]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, ARG1[ARG2 + 6]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, ARG1[ARG2 + 7]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x000034a0U);
    WR1_PROG(REG_0094H, 0x000368a5U);
    WR1_PROG(REG_0094H, 0x00008ca0U);
    WR1_PROG(REG_0094H, 0x0000000cU);

    WR1_PROG(REG_0094H, 0x000024c5U);

    WR1_PROG(REG_0094H, 0x000024e5U);

    WR1_PROG(REG_0094H, 0x00003826U);

    WR1_PROG(REG_0094H, 0x00003847U);

    WR1_PROG(REG_0094H, 0x00003460U);
    WR1_PROG(REG_0094H, 0x00008c60U);
    WR1_PROG(REG_0094H, 0x0000001fU);

    WR1_PROG(REG_0094H, 0x0000b480U);
    WR1_PROG(REG_0094H, 0xffffffffU);
    WR1_PROG(REG_0094H, 0x00004403U);
    WR1_PROG(REG_0094H, 0x00007484U);

    WR1_PROG(REG_0094H, 0x00000c24U);

    WR1_PROG(REG_0094H, 0x00001484U);

    WR1_PROG(REG_0094H, 0x00000c44U);

    WR1_PROG(REG_0094H, 0x00001041U);

    WR1_PROG(REG_0094H, 0x00003c47U);

    WR1_PROG(REG_0094H, 0x00003420U);
    WR1_PROG(REG_0094H, 0x00008c20U);
    WR1_PROG(REG_0094H, 0x0000007fU);

    WR1_PROG(REG_0094H, 0x38008c20U);
    WR1_PROG(REG_0094H, 0x0000001fU);
    WR1_PROG(REG_0094H, 0x1000a420U);
    WR1_PROG(REG_0094H, 0x00000020U);

    WR1_PROG(REG_0094H, 0x0000b440U);
    WR1_PROG(REG_0094H, 0x00000080U);
    WR1_PROG(REG_0094H, 0x00002841U);
    WR1_PROG(REG_0094H, 0x00056842U);
    WR1_PROG(REG_0094H, 0x00003402U);
}
