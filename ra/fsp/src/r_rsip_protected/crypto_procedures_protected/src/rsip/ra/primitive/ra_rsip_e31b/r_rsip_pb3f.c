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

rsip_ret_t r_rsip_pb3f (const uint32_t InData_TextBitLen[], const uint32_t InData_Text[], uint32_t OutData_Text[])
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

    r_rsip_func100(bswap_32big(0xada1ca7bU), bswap_32big(0xe905dac9U), bswap_32big(0x83f37b37U), bswap_32big(0x7786d925U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x032222c8U), bswap_32big(0xe036fc7dU), bswap_32big(0x0e649672U), bswap_32big(0x4e53bf0eU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x520e6dd8U), bswap_32big(0x956a1e8eU), bswap_32big(0x0e961730U), bswap_32big(0x5a61811aU));
        WR1_PROG(REG_009CH, 0x81010040U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        r_rsip_func100(bswap_32big(0x040cc668U), bswap_32big(0xce51dca9U), bswap_32big(0xe5d7707aU), bswap_32big(0x4df5d0afU));

        WR1_PROG(REG_0014H, 0x00020061U);
        WR1_PROG(REG_00D4H, 0x00000020U);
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

        r_rsip_func100(bswap_32big(0x4d21f909U), bswap_32big(0x105ed651U), bswap_32big(0xa16d79e1U), bswap_32big(0x66d4a4acU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func100(bswap_32big(0xa71977f5U), bswap_32big(0x607d77c5U), bswap_32big(0x69ac529dU), bswap_32big(0x8b0de2bfU));

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x00000020U);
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
                r_rsip_func101(bswap_32big(0xce966b38U), bswap_32big(0x236e7638U), bswap_32big(0xdb751779U), bswap_32big(0x68eb8b33U));
            }

            r_rsip_func100(bswap_32big(0xb0dc29bfU), bswap_32big(0x90f789abU), bswap_32big(0xaa664047U), bswap_32big(0xa44a739bU));

            WR1_PROG(REG_0094H, 0x38000c42U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_00D4H, 0x00000020U);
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
            WR1_PROG(REG_002CH, bswap_32big(0x000000b3U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x2711d478U), bswap_32big(0x3d4e77b3U), bswap_32big(0x695aed86U), bswap_32big(0xd8b4726eU));
            r_rsip_func423(OutData_Text, iLoop);

            r_rsip_func101(bswap_32big(0x6313e893U), bswap_32big(0xb30e03f4U), bswap_32big(0xb683a43dU), bswap_32big(0xb35f1546U));
        }

        r_rsip_func102(bswap_32big(0x6847eab0U), bswap_32big(0x483cbba5U), bswap_32big(0xc7674761U), bswap_32big(0x206ea0aeU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
