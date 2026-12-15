/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes256EncryptDecryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0xb9f96ce4U, 0x7bfb5694U, 0xa8a1b39dU, 0x66663413U);
}

void HW_SCE_Aes256EncryptDecryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    WR1_PROG(REG_14H, 0x000003c1U);
    HW_SCE_p_func100(0x37041065U, 0x0bd4bbe8U, 0xe09aa02eU, 0x6412d1bfU);

    WR1_PROG(REG_D4H, 0x40000000U);
    WR1_PROG(REG_9CH, 0x00000008U);
    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D0H, 0x00008006U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes256EncryptDecryptUpdateSub_Complete);
}
