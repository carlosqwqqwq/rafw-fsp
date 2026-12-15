/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_GhashSub (const uint32_t InData_HV[],
                           const uint32_t InData_IV[],
                           const uint32_t InData_Text[],
                           uint32_t       OutData_DataT[],
                           const uint32_t MAX_CNT)
{
    if (RD1_MASK(REG_68H, 0x00000016U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00210001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    HW_SCE_p_func100(0x9d6731d9U, 0x4ab8d21bU, 0x30ec691bU, 0x242f2f69U);
    WR1_PROG(REG_14H, 0x000003c1U);
    WR1_PROG(REG_D0H, 0x080000a5U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_ADDR(REG_2CH, &InData_HV[0]);
    WR1_PROG(REG_14H, 0x000003c1U);
    WR1_PROG(REG_D0H, 0x08000055U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_ADDR(REG_2CH, &InData_IV[0]);

    WR1_PROG(REG_14H, 0x00020061U);
    WR1_PROG(REG_D4H, 0x00008000U);
    WR1_PROG(REG_D0H, 0x0e128456U);

    hw_sce_func_sub_writeby4words_blocking(InData_Text, MAX_CNT);

    HW_SCE_p_func205();

    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c100104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    HW_SCE_p_func100(0x6cd5bce8U, 0x71f4423dU, 0x0a8fd21fU, 0x9b5c09d8U);
    WR1_PROG(REG_08H, 0x00001012U);
    WAIT_STS(REG_08H, 30, 1);
    RD4_ADDR(REG_2CH, &OutData_DataT[0]);

    HW_SCE_p_func102(0x2e48b9b8U, 0xc91b605aU, 0x9c5c56eeU, 0x8719587dU);
    WR1_PROG(REG_68H, 0x00000040U);
    WAIT_STS(REG_20H, 12, 0);

    return FSP_SUCCESS;
}
