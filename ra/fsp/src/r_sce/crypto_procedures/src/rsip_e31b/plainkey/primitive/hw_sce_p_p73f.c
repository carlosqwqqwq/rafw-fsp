/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_ShaGenerateMessageDigestFinalSub (const uint32_t InData_Msg[],
                                                   uint32_t       OutData_MsgDigest[],
                                                   const uint32_t MAX_CNT)
{
    SCE_CHAIN_CHECK_TRANSFER_END();
    WAIT_STS(REG_118H, 0, 1);

    WR1_PROG(REG_14H, 0x00020064U);

    hw_sce_func_sub_writeby16words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

    WR1_PROG(REG_14H, 0x00000000U);
    WAIT_STS(REG_118H, 8, 0);
    WR1_PROG(REG_40H, 0x00001600U);

    WAIT_STS(REG_118H, 4, 1);

    HW_SCE_p_func100(0xf1ec6905U, 0xa75abebeU, 0x74802ecbU, 0x9759dea2U);
    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_94H, 0x1000b400U);
    WR1_PROG(REG_94H, 0x00000001U);

    WR1_PROG(REG_94H, 0x38008800U);
    WR1_PROG(REG_94H, 0x00000004U);
    WR1_PROG(REG_94H, 0x1000b400U);
    WR1_PROG(REG_94H, 0x00000002U);

    WR1_PROG(REG_94H, 0x00007c00U);
    WR1_PROG(REG_40H, 0x00600000U);

    if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
    {
        HW_SCE_p_func100(0x19c55545U, 0xa7c1bb11U, 0xb7f95a2eU, 0xfc224e5dU);
        WR1_PROG(REG_08H, 0x0000401eU);
        WAIT_STS(REG_08H, 30, 1);
        RD7_ADDR(REG_2CH, &OutData_MsgDigest[0]);

        HW_SCE_p_func102(0xdc888020U, 0xd9004199U, 0xa3f716dfU, 0x2a4b08e3U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);
    }
    else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
    {
        HW_SCE_p_func100(0x0b1b72ccU, 0xfe0dd6c1U, 0x65e34937U, 0xf75eb0d0U);
        WR1_PROG(REG_08H, 0x00004022U);
        WAIT_STS(REG_08H, 30, 1);
        RD8_ADDR(REG_2CH, &OutData_MsgDigest[0]);

        HW_SCE_p_func102(0x7af84b90U, 0x4070738eU, 0x2aa08d4dU, 0x37a240f2U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);
    }
    else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
    {
        HW_SCE_p_func100(0xa3da8045U, 0x0136e437U, 0xa84e0c14U, 0xfde674efU);
        WR1_PROG(REG_08H, 0x00004032U);
        WAIT_STS(REG_08H, 30, 1);
        RD12_ADDR(REG_2CH, &OutData_MsgDigest[0]);

        HW_SCE_p_func102(0xae89abe2U, 0x14566399U, 0xfd55e8c2U, 0xe61ddd99U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);
    }
    else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
    {
        HW_SCE_p_func100(0x404ccbdeU, 0xaf57fd01U, 0x3ec13be5U, 0x1f699f7aU);
        WR1_PROG(REG_08H, 0x00004042U);
        WAIT_STS(REG_08H, 30, 1);
        RD16_ADDR(REG_2CH, &OutData_MsgDigest[0]);

        HW_SCE_p_func102(0x43a5522aU, 0xfad18ec8U, 0x636ada96U, 0xe47f3329U);
        WR1_PROG(REG_6CH, 0x00000040U);
        WAIT_STS(REG_20H, 12, 0);
    }

    return FSP_SUCCESS;
}
