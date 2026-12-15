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
#include "r_rsip_hal.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pe5s (uint32_t OutData_State[])
{
    r_rsip_chain_wait_transfer_end();
    uint32_t iLoop = 0U;

    for (iLoop = 0U; iLoop < 18U; iLoop++)
    {
        RD1_ADDR(REG_0114H, &OutData_State[iLoop]);
    }

    RD1_ADDR(REG_0104H, &OutData_State[18]);
    RD1_ADDR(REG_0100H, &OutData_State[19]);

    r_rsip_func102(bswap_32big(0x4d6f2fb8U), bswap_32big(0xc0dff89dU), bswap_32big(0x5672fa24U), bswap_32big(0x3d8b4842U));
    WR1_PROG(REG_006CH, 0x00000040U);
    WAIT_STS(REG_0020H, 12, 0);

    return RSIP_RET_PASS;
}
