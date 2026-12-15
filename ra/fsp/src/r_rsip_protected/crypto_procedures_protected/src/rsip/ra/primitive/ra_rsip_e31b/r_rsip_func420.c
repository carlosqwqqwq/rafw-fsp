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

void r_rsip_func420 (void)
{
    WR1_PROG(REG_0094H, 0x00003440U);
    WR1_PROG(REG_0094H, 0x00076842U);
    WR1_PROG(REG_0094H, 0x00026c42U);

    WR1_PROG(REG_0094H, 0x00000821U);

    WR1_PROG(REG_0094H, 0x38008c00U);
    WR1_PROG(REG_0094H, 0x0000007fU);
    WR1_PROG(REG_0094H, 0x00020020U);
    WR1_PROG(REG_0094H, 0x3420a800U);
    WR1_PROG(REG_0094H, 0x00000080U);
    WR1_PROG(REG_0094H, 0x1000d020U);
    WR1_PROG(REG_0094H, 0x2000a840U);
    WR1_PROG(REG_0094H, 0x00000004U);
    WR1_PROG(REG_0094H, 0x00000080U);
    WR1_PROG(REG_0094H, 0x38000c21U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);
}
