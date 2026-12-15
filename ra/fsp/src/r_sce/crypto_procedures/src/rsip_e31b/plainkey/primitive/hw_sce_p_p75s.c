/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_Sha2HmacSuspendSub (uint32_t OutData_State[])
{
    uint32_t iLoop = 0U;

    sce_chain_wait_transfer_end();
    for (iLoop = 0U; iLoop < 18U; iLoop++)
    {
        RD1_ADDR(REG_114H, &OutData_State[iLoop]);
    }

    RD1_ADDR(REG_104H, &OutData_State[18]);
    RD1_ADDR(REG_100H, &OutData_State[19]);

    HW_SCE_p_func102(0xcd308461U, 0x91098ff3U, 0x402bc496U, 0xa7126f8cU);
    WR1_PROG(REG_6CH, 0x00000040U);
    WAIT_STS(REG_20H, 12, 0);

    return FSP_SUCCESS;
}
