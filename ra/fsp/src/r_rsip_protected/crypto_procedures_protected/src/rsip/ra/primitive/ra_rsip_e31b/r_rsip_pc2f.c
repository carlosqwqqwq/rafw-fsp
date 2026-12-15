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

rsip_ret_t r_rsip_pc2f (const uint32_t InData_TextBitLen[], const uint32_t InData_Text[], uint32_t OutData_Text[])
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

    r_rsip_func100(bswap_32big(0x1cfa0969U), bswap_32big(0x15a05eefU), bswap_32big(0xebd4c854U), bswap_32big(0x40b6e0a2U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0x997003ffU), bswap_32big(0x97ff0cb8U), bswap_32big(0xa5946416U), bswap_32big(0x0e2a6aeaU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        r_rsip_func100(bswap_32big(0xc67dd579U), bswap_32big(0xdda5a7faU), bswap_32big(0x9a3eacf6U), bswap_32big(0xa241296bU));
        WR1_PROG(REG_009CH, 0x81010040U);
        WR1_PROG(REG_0008H, 0x00005006U);
        WAIT_STS(REG_0008H, 30, 1);
        RD1_ADDR(REG_002CH, &S_RAM[0]);
        S_RAM[0] = bswap_32big(S_RAM[0]);

        r_rsip_func100(bswap_32big(0xe2faa555U), bswap_32big(0x74494229U), bswap_32big(0xbdbe350fU), bswap_32big(0xcb2cd85dU));

        WR1_PROG(REG_0014H, 0x00020061U);
        WR1_PROG(REG_00D4H, 0x40000020U);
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

        r_rsip_func100(bswap_32big(0xe64c4fc1U), bswap_32big(0xe1ed0cdcU), bswap_32big(0xa4273528U), bswap_32big(0xd838b270U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func100(bswap_32big(0xb9a20111U), bswap_32big(0x73248405U), bswap_32big(0xe079de8cU), bswap_32big(0xf2f110cfU));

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
            WR1_PROG(REG_00D4H, 0x40000020U);
            WR1_PROG(REG_00D0H, 0x0d00880cU);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000003c1U);
            WR1_PROG(REG_00D4H, 0x40000020U);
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
                r_rsip_func101(bswap_32big(0x35e09b07U), bswap_32big(0x789a237aU), bswap_32big(0x6af12269U), bswap_32big(0x2c2cea5eU));
            }

            r_rsip_func100(bswap_32big(0xcc6535faU), bswap_32big(0x5db3777fU), bswap_32big(0x6c103a4fU), bswap_32big(0x64b790adU));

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
            WR1_PROG(REG_00D4H, 0x40000020U);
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
            WR1_PROG(REG_002CH, bswap_32big(0x000000c2U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x1494e784U), bswap_32big(0x51f2262aU), bswap_32big(0x381eaa96U), bswap_32big(0xd045f4f4U));
            r_rsip_func423(OutData_Text, iLoop);

            r_rsip_func101(bswap_32big(0xab469343U), bswap_32big(0x292f1d1bU), bswap_32big(0x3f79d404U), bswap_32big(0x96212f9fU));
        }

        r_rsip_func102(bswap_32big(0xe9c88c84U), bswap_32big(0x0525d425U), bswap_32big(0x2871bfdcU), bswap_32big(0x5d648bcdU));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_PASS;
    }
}
