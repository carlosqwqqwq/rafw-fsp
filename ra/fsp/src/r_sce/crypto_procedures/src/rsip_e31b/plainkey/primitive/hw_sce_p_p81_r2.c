/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_SelfCheck1StartLbistSub (void)
{
    WR1_PROG(REG_8CH, 0x00000001U);
    return FSP_ERR_CRYPTO_SCE_LBIST_CHECK_BUSY;
}

fsp_err_t HW_SCE_SelfCheck1AfterLbistSub (void)
{
    if (RD1_MASK(REG_90H, 0xFFFFFFFFU) != 0x0003c93cU)
    {
        return FSP_ERR_CRYPTO_SCE_FAIL;
    }
    else
    {
        WR1_PROG(REG_0CH, 0x38c60eedU);
        WR1_PROG(REG_48H, 0x00000000U);

        WR1_PROG(REG_08H, 0x00000001U);
        WR1_PROG(REG_10H, 0x00001601U);

        if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
        {
            return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
        }

        WR1_PROG(REG_C0H, 0x00000001U);
        WR1_PROG(REG_E0H, 0x00000001U);

        WR1_PROG(REG_70H, 0x00818001U);
        WR1_PROG(REG_78H, 0x00000d00U);

        WR1_PROG(REG_C4H, 0x00008003U);

        WR1_PROG(REG_14H, 0x000003a1U);
        HW_SCE_p_func101(change_endian_long(0x36485361U), change_endian_long(0x1828c7cfU),
                         change_endian_long(0xf3b65b16U), change_endian_long(0x81e8916fU));
        WR1_PROG(REG_C4H, 0x00000000U);

        WR1_PROG(REG_14H, 0x000003a1U);
        WR1_PROG(REG_D0H, 0x0a0700f5U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_PROG(REG_2CH, 0xfd1d638eU, 0x816a95acU, 0xc794f469U, 0xda1f2627U);

        HW_SCE_p_func101(change_endian_long(0x336842d9U), change_endian_long(0x54f65034U),
                         change_endian_long(0x4e7b8ffcU), change_endian_long(0xf832c9d7U));

        HW_SCE_p_func100(change_endian_long(0x0d081386U), change_endian_long(0x5207192bU),
                         change_endian_long(0x29cf23efU), change_endian_long(0x36ebf652U));

        WR1_PROG(REG_08H, 0x00020000U);

        if (CHCK_STS(REG_20H, 13, 0))
        {
            WR1_PROG(REG_6CH, 0x00000020U);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            WR1_PROG(REG_38H, 0x000000F1U);

            WR1_PROG(REG_70H, 0x00008002U);
            WR1_PROG(REG_78H, 0x00000d01U);

            WR1_PROG(REG_70H, 0x00008001U);

            WR1_PROG(REG_78H, 0x00000220U);

            HW_SCE_p_func102(change_endian_long(0x5b24b139U), change_endian_long(0xe2db8160U),
                             change_endian_long(0xbcbe0205U), change_endian_long(0xbd1d96bbU));
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_SUCCESS;
        }
    }
}

fsp_err_t HW_SCE_SelfCheck1Sub (void)
{
    HW_SCE_SelfCheck1StartLbistSub();

    WAIT_STS(REG_8CH, 1, 0);

    return HW_SCE_SelfCheck1AfterLbistSub();
}
