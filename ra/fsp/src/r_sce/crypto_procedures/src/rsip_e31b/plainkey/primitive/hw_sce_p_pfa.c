/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_ClearVerificationResultSub()
{
    if (RD1_MASK(REG_68H, 0x00000016U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00fa0001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    HW_SCE_p_func100(0xb1fed641U, 0x6dcf5e99U, 0x8ade56dfU, 0xaa98cfdeU);
    WR1_PROG(REG_3CH, 0x00000020U);

    HW_SCE_p_func102(0x0ff16949U, 0xeb4b92f0U, 0x91babc6bU, 0x1560084bU);
    WR1_PROG(REG_68H, 0x00000040U);
    WAIT_STS(REG_20H, 12, 0);

    return FSP_SUCCESS;
}
