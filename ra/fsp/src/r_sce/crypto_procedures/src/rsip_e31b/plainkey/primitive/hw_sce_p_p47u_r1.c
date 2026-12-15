/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes128EncryptDecryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x8591793eU, 0x3862ba45U, 0x1d76fbc1U, 0xbaa0269aU);
}

void HW_SCE_Aes128EncryptDecryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    WR1_PROG(REG_14H, 0x000003c1U);
    HW_SCE_p_func100(0x31c06af1U, 0xea8200d9U, 0xb7d1066eU, 0x7136d4d9U);

    WR1_PROG(REG_9CH, 0x00000008U);
    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D0H, 0x00000006U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes128EncryptDecryptUpdateSub_Complete);
}
