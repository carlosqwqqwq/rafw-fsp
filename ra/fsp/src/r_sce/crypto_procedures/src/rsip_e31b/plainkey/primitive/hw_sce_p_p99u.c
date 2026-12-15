/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes128CcmDecryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x0fe23e11U, 0x67411e07U, 0x8ba69e2aU, 0x9b8b6c55U);
}

void HW_SCE_Aes128CcmDecryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_p_func100(0x159b2e01U, 0x7fdaa86dU, 0x5fe3eda7U, 0x1d188a9fU);
    WR1_PROG(REG_14H, 0x00020061U);

    WR1_PROG(REG_D0H, 0xf7000d06U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes128CcmDecryptUpdateSub_Complete);
}
