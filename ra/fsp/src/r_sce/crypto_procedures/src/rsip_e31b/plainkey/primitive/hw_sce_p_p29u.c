/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes128GcmEncryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x5b126de5U, 0x3f123a1fU, 0xd908929dU, 0x3d45f645U);
}

void HW_SCE_Aes128GcmEncryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_p_func100(0x1cd8e34fU, 0x1b68783eU, 0xc0cdf01fU, 0xb2c53324U);

    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x00000020U);
    WR1_PROG(REG_D0H, 0x20008d06U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes128GcmEncryptUpdateSub_Complete);
}
