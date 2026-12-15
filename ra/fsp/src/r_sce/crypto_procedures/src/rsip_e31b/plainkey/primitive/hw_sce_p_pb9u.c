/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes256XtsEncryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x087b78f4U, 0xf1754d1cU, 0xa4c399e0U, 0x1e108292U);
}

void HW_SCE_Aes256XtsEncryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_p_func100(0x768c1721U, 0x49c0bf27U, 0x7dbd3165U, 0x1db8ebb0U);

    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x40000020U);
    WR1_PROG(REG_D0H, 0x0d008906U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes256XtsEncryptUpdateSub_Complete);
}
