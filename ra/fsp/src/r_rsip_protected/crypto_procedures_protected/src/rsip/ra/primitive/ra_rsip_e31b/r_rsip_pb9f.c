/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_primitive.h"
#include "r_rsip_reg.h"
#include "r_rsip_util.h"
#include "r_rsip_sub_func.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

rsip_ret_t r_rsip_pb9f (const uint32_t InData_TextBitLen[], const uint32_t InData_Text[], uint32_t OutData_Text[])
{
    r_rsip_chain_wait_transfer_end();
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    WR1_PROG(REG_0014H, 0x000000c7U);
    WR1_PROG(REG_009CH, 0x80010000U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_TextBitLen[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func420();

    r_rsip_func100(bswap_32big(0xe9e9b91fU), bswap_32big(0xe807bb28U), bswap_32big(0x387188e4U), bswap_32big(0xb8237c36U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x2d048ee1U), bswap_32big(0x76948e45U), bswap_32big(0x2d063839U), bswap_32big(0x39d3c6d1U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0xfde664f1U), bswap_32big(0xe7817744U), bswap_32big(0x6ad38564U), bswap_32big(0xf6a6f165U));
        WR1_PROG(REG_009CH, 0x81010040U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        r_rsip_func100(bswap_32big(0xac3620b1U), bswap_32big(0x20b211cdU), bswap_32big(0x4b9899ffU), bswap_32big(0x2be218aeU));

        WR1_PROG(REG_0014H, 0x00020061U);
        WR1_PROG(REG_00D4H, 0x40000020U);
        WR1_PROG(REG_00D0H, 0x0d008906U);
        WR1_PROG(REG_0008H, 0x000c1000U);

        iLoop = 0;
        if (S_RAM[0] >= 4)
        {
            r_rsip_func_sub_writereadby4words_blocking(InData_Text, OutData_Text, S_RAM[0]);
            iLoop = S_RAM[0];
        }

        r_rsip_func206();

        r_rsip_func421();

        r_rsip_func100(bswap_32big(0xccb70c27U), bswap_32big(0x871922c5U), bswap_32big(0x8de6f994U), bswap_32big(0x5324c810U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func100(bswap_32big(0x2b2a2483U), bswap_32big(0x4926884bU), bswap_32big(0x656f70d0U), bswap_32big(0x9d1e4dfcU));

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x40000020U);
            WR1_PROG(REG_00D0H, 0x0d008905U);
            WAIT_STS(REG_0014H, 31, 1);
            WR4_ADDR(REG_002CH, &InData_Text[iLoop]);

            WR1_PROG(REG_0094H, 0x000008c6U);
            WR1_PROG(REG_009CH, 0x80840006U);
            WR1_PROG(REG_0000H, 0x03410011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func422(InData_Text, iLoop);

            WR1_PROG(REG_009CH, 0x81010040U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            WR1_PROG(REG_0094H, 0x0000b460U);
            WR1_PROG(REG_0094H, 0x00000004U);

            for (jLoop = 0U; jLoop < S_RAM[0]; jLoop++)
            {
                WR1_PROG(REG_0094H, 0x000024c3U);
                WR1_PROG(REG_0094H, 0x000024e3U);

                WR1_PROG(REG_0094H, 0x00003826U);
                WR1_PROG(REG_0094H, 0x00003c27U);

                WR1_PROG(REG_0094H, 0x00003040U);
                r_rsip_func101(bswap_32big(0x15ed659fU), bswap_32big(0xa16c187fU), bswap_32big(0xb3dc74ecU), bswap_32big(0xf3c0b575U));
            }

            r_rsip_func100(bswap_32big(0x962ff5c2U), bswap_32big(0x1475be4dU), bswap_32big(0x6d98a596U), bswap_32big(0x31dfb651U));

            WR1_PROG(REG_0094H, 0x38000c42U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_00D4H, 0x40000020U);
            WR1_PROG(REG_00D0H, 0x0d008905U);
            WR1_PROG(REG_009CH, 0x81840007U);
            WR1_PROG(REG_0000H, 0x00490011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0008H, 0x00001012U);
            WAIT_STS(REG_0008H, 30, 1);
            RD4_ADDR(REG_002CH, &OutData_Text[iLoop]);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x000000b9U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x259bb0f6U), bswap_32big(0xd9d978deU), bswap_32big(0xfad5a469U), bswap_32big(0xf7bc1e50U));
            r_rsip_func423(OutData_Text, iLoop);

            r_rsip_func101(bswap_32big(0xcbec204eU), bswap_32big(0xb48ee58cU), bswap_32big(0x6bdfa3abU), bswap_32big(0x5b1614d9U));
        }

        r_rsip_func102(bswap_32big(0x06b8dd8eU), bswap_32big(0x59cd2baaU), bswap_32big(0xcafae677U), bswap_32big(0x715a8dd4U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
