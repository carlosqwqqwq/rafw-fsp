/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes128CcmEncryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x6e155ca0U, 0xa83dd470U, 0x4dfd74adU, 0xb232e38eU);
}

void HW_SCE_Aes128CcmEncryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_p_func100(0xff2baa1dU, 0xb81362f8U, 0x10d46dc8U, 0x7ee420d7U);
    WR1_PROG(REG_14H, 0x00020061U);

    WR1_PROG(REG_D0H, 0xe7000d06U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes128CcmEncryptUpdateSub_Complete);
}
