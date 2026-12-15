/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

static void HW_SCE_Aes256GcmEncryptUpdateSub_Complete (void)
{
    HW_SCE_p_func206();
    HW_SCE_p_func101(0x552f42eeU, 0xeb4ece2aU, 0x0f1d8a0bU, 0x6937d21fU);
}

void HW_SCE_Aes256GcmEncryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_p_func100(0xd2221381U, 0x5c5c1822U, 0xfdf40b4aU, 0x9af8aca7U);

    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x40000020U);
    WR1_PROG(REG_D0H, 0x20008d06U);
    WR1_PROG(REG_08H, 0x000c1000U);

    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, HW_SCE_Aes256GcmEncryptUpdateSub_Complete);
}
