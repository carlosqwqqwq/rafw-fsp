/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Sha2HmacUpdateSub_Complete (void)
{
    WR1_PROG(REG_14H, 0x00000000U);
    WAIT_STS(REG_118H, 8, 0);
    WR1_PROG(REG_40H, 0x00001600U);
    HW_SCE_p_func101(0x624dae34U, 0xc92c16d5U, 0x99612f38U, 0xba14926dU);
}

fsp_err_t HW_SCE_Sha2HmacUpdateSub (const uint32_t InData_Msg[], const uint32_t MAX_CNT)
{
    WAIT_STS(REG_118H, 0, 1);

    WR1_PROG(REG_14H, 0x00020064U);

    hw_sce_func_sub_writeby16words_nonblocking(InData_Msg, (uint64_t)MAX_CNT, HW_SCE_Sha2HmacUpdateSub_Complete);

    return FSP_SUCCESS;
}
