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

rsip_ret_t r_rsip_pb6f (const uint32_t InData_TextBitLen[], const uint32_t InData_Text[], uint32_t OutData_Text[])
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

    r_rsip_func100(bswap_32big(0xd0ca0bfcU), bswap_32big(0xf282e404U), bswap_32big(0x1731c1eeU), bswap_32big(0xb20cc825U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x902c7296U), bswap_32big(0x1aa25f1cU), bswap_32big(0x59dd4a8eU), bswap_32big(0x344da8a2U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0xbc8d0b90U), bswap_32big(0xcf8446f5U), bswap_32big(0x66aea2eeU), bswap_32big(0x8076e217U));
        WR1_PROG(REG_009CH, 0x81010040U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        r_rsip_func100(bswap_32big(0x80f65fc8U), bswap_32big(0x00d8f0c3U), bswap_32big(0x47c464e5U), bswap_32big(0xa04975b7U));

        WR1_PROG(REG_0014H, 0x00020061U);
        WR1_PROG(REG_00D4H, 0x00000020U);
        WR1_PROG(REG_00D0H, 0x0d00890eU);
        WR1_PROG(REG_0008H, 0x000c1000U);

        iLoop = 0;
        if (S_RAM[0] >= 4)
        {
            r_rsip_func_sub_writereadby4words_blocking(InData_Text, OutData_Text, S_RAM[0]);
            iLoop = S_RAM[0];
        }

        r_rsip_func206();

        r_rsip_func421();

        r_rsip_func100(bswap_32big(0xca80a2fbU), bswap_32big(0x212ac511U), bswap_32big(0x20a3e144U), bswap_32big(0x9c34af3eU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func100(bswap_32big(0x8f0a494fU), bswap_32big(0xc3099ed3U), bswap_32big(0xe67c6e7cU), bswap_32big(0x70dfecd6U));

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x0c000104U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_00B0H, 0x00000401U);
            WR1_PROG(REG_0000H, 0x00c10009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_00B0H, 0x00000402U);
            WR1_PROG(REG_0000H, 0x00c10009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D4H, 0x00000020U);
            WR1_PROG(REG_00D0H, 0x0d00880cU);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x00000020U);
            WR1_PROG(REG_00D0H, 0x0d00890dU);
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
                r_rsip_func101(bswap_32big(0xf6db7804U), bswap_32big(0x9576c6caU), bswap_32big(0x38e78455U), bswap_32big(0x7fb999a2U));
            }

            r_rsip_func100(bswap_32big(0xdc1f4c2aU), bswap_32big(0x83126c9dU), bswap_32big(0x5cc5a795U), bswap_32big(0xd5462423U));

            WR1_PROG(REG_0094H, 0x38000c42U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00270000U);

            WR1_PROG(REG_0040H, 0x00402000U);

            WR1_PROG(REG_00D0H, 0x08000045U);
            WR1_PROG(REG_00B0H, 0x00000801U);
            WR1_PROG(REG_0000H, 0x00430009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_00B0H, 0x00000802U);
            WR1_PROG(REG_0000H, 0x00430009U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_00D4H, 0x00000020U);
            WR1_PROG(REG_00D0H, 0x0d00890dU);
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
            WR1_PROG(REG_002CH, bswap_32big(0x000000b6U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xa58c2a70U), bswap_32big(0x8391d18fU), bswap_32big(0x943535a6U), bswap_32big(0x19930cd4U));
            r_rsip_func423(OutData_Text, iLoop);

            r_rsip_func101(bswap_32big(0xfae27376U), bswap_32big(0x4f363144U), bswap_32big(0x85663d04U), bswap_32big(0xd9d7d0acU));
        }

        r_rsip_func102(bswap_32big(0xd826977fU), bswap_32big(0xfca24cb3U), bswap_32big(0xf0c36710U), bswap_32big(0xd17dab33U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
