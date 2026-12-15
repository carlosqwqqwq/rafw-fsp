/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes256CmacUpdateSub_Complete (void)
{
    HW_SCE_p_func205();
    HW_SCE_p_func101(0x7bdc6a0eU, 0xd6f07825U, 0xf2f08f7eU, 0x86f6f4beU);
}

void HW_SCE_Aes256CmacUpdateSub (const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x40000000U);
    WR1_PROG(REG_D0H, 0x0e008406U);

    hw_sce_func_sub_writeby4words_nonblocking(InData_Text, MAX_CNT, HW_SCE_Aes256CmacUpdateSub_Complete);
}
