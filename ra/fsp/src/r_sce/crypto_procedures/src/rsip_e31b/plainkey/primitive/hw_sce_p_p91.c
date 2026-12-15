/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"

fsp_err_t HW_SCE_SelfCheck1WithoutLbistSub (void)
{
    WR1_PROG(REG_0CH, 0x38c60eedU);

    WR1_PROG(REG_08H, 0x00000001U);
    WR1_PROG(REG_10H, 0x00001601U);

    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_C0H, 0x00000001U);
    WR1_PROG(REG_E0H, 0x00000001U);

    WR1_PROG(REG_70H, 0x00918001U);
    WR1_PROG(REG_78H, 0x00000d00U);

    WR1_PROG(REG_C4H, 0x00008003U);

    WR1_PROG(REG_14H, 0x000003a1U);
    HW_SCE_p_func101(change_endian_long(0x86cc0368U),
                     change_endian_long(0x3acca1ccU),
                     change_endian_long(0x85ee992eU),
                     change_endian_long(0x157fd3e7U));
    WR1_PROG(REG_C4H, 0x00000000U);

    WR1_PROG(REG_14H, 0x000003a1U);
    WR1_PROG(REG_D0H, 0x0a0700f5U);
    WAIT_STS(REG_14H, 31, 1);
    WR4_PROG(REG_2CH, 0x7d183e5bU, 0xea392782U, 0x9ea9f75fU, 0xcd64c62eU);

    HW_SCE_p_func101(change_endian_long(0xfb48bbaaU),
                     change_endian_long(0x14820ffeU),
                     change_endian_long(0x1b37f5ccU),
                     change_endian_long(0x3d47f697U));

    HW_SCE_p_func100(change_endian_long(0x0d081386U),
                     change_endian_long(0x5207192bU),
                     change_endian_long(0x29cf23efU),
                     change_endian_long(0x36ebf652U));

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
