/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

void HW_SCE_p_func430 (const uint32_t ARG1[], const uint32_t ARG2)
{
    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x00008000U);
    WR1_PROG(REG_D0H, 0x0e128456U);

    hw_sce_func_sub_writeby4words_blocking(ARG1, ARG2);

    HW_SCE_p_func205();
}
