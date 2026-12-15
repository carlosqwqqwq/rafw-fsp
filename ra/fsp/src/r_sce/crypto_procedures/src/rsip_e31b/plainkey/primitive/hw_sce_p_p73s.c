/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_ShaGenerateMessageDigestSuspendSub (uint32_t OutData_State[])
{
    uint32_t iLoop = 0U;

    sce_chain_wait_transfer_end();
    for (iLoop = 0U; iLoop < 18U; iLoop++)
    {
        RD1_ADDR(REG_114H, &OutData_State[iLoop]);
    }

    RD1_ADDR(REG_104H, &OutData_State[18]);
    RD1_ADDR(REG_100H, &OutData_State[19]);

    HW_SCE_p_func102(0x9a003be4U, 0xddf051d5U, 0x3143825bU, 0xa3329fe5U);
    WR1_PROG(REG_6CH, 0x00000040U);
    WAIT_STS(REG_20H, 12, 0);

    return FSP_SUCCESS;
}
