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

rsip_ret_t r_rsip_peff (const uint32_t InData_Msg1[],
                        const uint32_t InData_Msg1Length[],
                        const uint32_t InData_EncMsg[],
                        const uint32_t InData_EncMsgLength[],
                        const uint32_t InData_Msg2[],
                        const uint32_t InData_Msg2Length[],
                        uint32_t       OutData_KDFInfo[])
{
    WR1_PROG(REG_0014H, 0x000002c7U);
    WR1_PROG(REG_009CH, 0x80030060U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Msg1Length[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_EncMsgLength[0]);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, InData_Msg2Length[0]);
    WR1_PROG(REG_0024H, 0x00000000U);

    WR1_PROG(REG_0094H, 0x38008c60U);
    WR1_PROG(REG_0094H, 0xfffffffeU);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    r_rsip_func100(bswap_32big(0x08e57be8U), bswap_32big(0x9b9388a8U), bswap_32big(0xd0081585U), bswap_32big(0x638e7cd8U));
    WR1_PROG(REG_0094H, 0x00007c00U);
    WR1_PROG(REG_0040H, 0x00600000U);

    if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
    {
        WR1_PROG(REG_0094H, 0x38008c80U);
        WR1_PROG(REG_0094H, 0xfffffff7U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func101(bswap_32big(0x0524fac2U), bswap_32big(0x98676f56U), bswap_32big(0xa312abe4U), bswap_32big(0x12d54322U));
    }
    else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
    {
        WR1_PROG(REG_0094H, 0x38008c80U);
        WR1_PROG(REG_0094H, 0xfffffff3U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func101(bswap_32big(0x6995aa4fU), bswap_32big(0x258003c2U), bswap_32big(0xcc5d175fU), bswap_32big(0x9e76174aU));
    }

    r_rsip_func100(bswap_32big(0xeced6772U), bswap_32big(0x2e69d101U), bswap_32big(0xfdd29095U), bswap_32big(0x2535ae39U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        r_rsip_func102(bswap_32big(0xf65bc77eU), bswap_32big(0x7e83a5faU), bswap_32big(0x8e627f82U), bswap_32big(0xbad76790U));
        WR1_PROG(REG_006CH, 0x00000040U);
        WAIT_STS(REG_0020H, 12, 0);

        return RSIP_RET_FAIL;
    }
    else
    {
        WR1_PROG(REG_0094H, 0x00000821U);

        WR1_PROG(REG_0094H, 0x00003405U);

        WR1_PROG(REG_0094H, 0x38000c84U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0x2af9a56dU), bswap_32big(0xec10899dU), bswap_32big(0x76ab9310U), bswap_32big(0x45b1dab2U));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0014H, 0x000000c7U);
            WR1_PROG(REG_009CH, 0x800100c0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_EncMsg[0]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef02U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x9522ec81U), bswap_32big(0x03991a17U), bswap_32big(0x25df2337U), bswap_32big(0x19375234U));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x0156b7a7U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef02U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0xaf3bd107U), bswap_32big(0xc604dff4U), bswap_32big(0x6bedfdebU), bswap_32big(0xe217fa02U));
            r_rsip_func144();

            WR1_PROG(REG_0094H, 0x0000b4e0U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_0094H, 0x000038a7U);

            r_rsip_func100(bswap_32big(0x44e79f42U), bswap_32big(0xcb496a90U), bswap_32big(0x94c75123U), bswap_32big(0x4014644dU));

            WR1_PROG(REG_0094H, 0x00007c05U);
            WR1_PROG(REG_0040H, 0x00600000U);

            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
            {
                WR1_PROG(REG_0014H, 0x000007c1U);
                WR1_PROG(REG_00D4H, 0x40000100U);
                WR1_PROG(REG_00D0H, 0xf7009d07U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[1]);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[5]);

                WR1_PROG(REG_00B0H, 0x00001404U);
                WR1_PROG(REG_0000H, 0x00c10021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x07008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[9]);

                r_rsip_func101(bswap_32big(0x48e5c773U), bswap_32big(0x11178596U), bswap_32big(0x94f32232U), bswap_32big(0xf0777bceU));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
            {
                WR1_PROG(REG_0014H, 0x00000bc1U);
                WR1_PROG(REG_00D4H, 0x40000200U);
                WR1_PROG(REG_00D0H, 0xf7009d07U);

                r_rsip_func_sub_writeby4words_blocking(&InData_EncMsg[1], 12);

                WR1_PROG(REG_00B0H, 0x00009406U);
                WR1_PROG(REG_0000H, 0x00c10031U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0014H, 0x000003c1U);
                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x07008d05U);
                WAIT_STS(REG_0014H, 31, 1);
                WR4_ADDR(REG_002CH, &InData_EncMsg[13]);

                r_rsip_func101(bswap_32big(0xf2e4c3bcU), bswap_32big(0xc465d040U), bswap_32big(0x8134d5d8U), bswap_32big(0x048091abU));
            }

            WR1_PROG(REG_00D0H, 0x9c100005U);
            WR1_PROG(REG_0000H, 0x00410011U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            r_rsip_func100(bswap_32big(0x45b85eebU), bswap_32big(0xfaf39315U), bswap_32big(0x213f8147U), bswap_32big(0x337d67faU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0094H, 0x00002c20U);
                r_rsip_func101(bswap_32big(0x809bde75U), bswap_32big(0x124ef9ccU), bswap_32big(0x89618eceU), bswap_32big(0xda984075U));
            }

            r_rsip_func101(bswap_32big(0x7a3e0b65U), bswap_32big(0xe5f0cfd9U), bswap_32big(0x6de3f299U), bswap_32big(0x6059bf52U));
        }

        WR1_PROG(REG_0094H, 0x38000c21U);
        WR1_PROG(REG_009CH, 0x00000080U);
        WR1_PROG(REG_0040H, 0x00A70000U);

        r_rsip_func100(bswap_32big(0x601ca878U), bswap_32big(0xee5e51ecU), bswap_32big(0xc7c3c268U), bswap_32big(0xf2e8d621U));
        WR1_PROG(REG_0040H, 0x00400000U);
        if (CHCK_STS(REG_0040H, 22, 1))
        {
            r_rsip_func102(bswap_32big(0x6fc57335U), bswap_32big(0x0ba5a1a2U), bswap_32big(0x3c04274fU), bswap_32big(0x3aa270b4U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_FAIL;
        }
        else
        {
            WAIT_STS(REG_0118H, 0, 1);

            WR1_PROG(REG_0094H, 0x38000c63U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x1ecc1b3bU), bswap_32big(0xf8c63104U), bswap_32big(0x452e92d5U), bswap_32big(0x0ee01f9bU));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                WR1_PROG(REG_0014H, 0x000000c4U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, InData_Msg1[0]);

                r_rsip_func101(bswap_32big(0xc0fdc175U), bswap_32big(0x042ff03aU), bswap_32big(0x04c9a4b6U), bswap_32big(0x2dbfaf33U));
            }

            WR1_PROG(REG_0094H, 0x38000c84U);
            WR1_PROG(REG_009CH, 0x00000080U);
            WR1_PROG(REG_0040H, 0x00A70000U);

            r_rsip_func100(bswap_32big(0x2cad8f0fU), bswap_32big(0xe948e791U), bswap_32big(0x57c5789bU), bswap_32big(0x7c667077U));
            WR1_PROG(REG_0040H, 0x00400000U);

            if (CHCK_STS(REG_0040H, 22, 1))
            {
                r_rsip_func100(bswap_32big(0x856940f9U), bswap_32big(0x91b2030dU), bswap_32big(0x4e418e4eU), bswap_32big(0x9676c7deU));

                WR1_PROG(REG_0094H, 0x00007c05U);
                WR1_PROG(REG_0040H, 0x00600000U);

                if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_00B0H, 0x00001804U);
                    WR1_PROG(REG_0000H, 0x01430021U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func101(bswap_32big(0x40507cc9U), bswap_32big(0x84fc1e76U), bswap_32big(0xc5e777fdU), bswap_32big(0x903cb539U));
                }
                else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
                {
                    WR1_PROG(REG_00B0H, 0x00009806U);
                    WR1_PROG(REG_0000H, 0x01430031U);
                    WAIT_STS(REG_0004H, 30, 0);
                    WR1_PROG(REG_0040H, 0x00001800U);

                    r_rsip_func101(bswap_32big(0xb17ed387U), bswap_32big(0x528d7f9fU), bswap_32big(0x6e500b15U), bswap_32big(0x10c4ba73U));
                }

                r_rsip_func101(bswap_32big(0x347646ffU), bswap_32big(0x66e58283U), bswap_32big(0xa0188e0eU), bswap_32big(0xaf29eb7cU));
            }

            r_rsip_func100(bswap_32big(0x701b9c3eU), bswap_32big(0xfb602dc8U), bswap_32big(0x2cd06022U), bswap_32big(0xabef43d0U));

            WR1_PROG(REG_0014H, 0x000000c7U);
            WR1_PROG(REG_009CH, 0x800100a0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, InData_Msg2Length[0]);
            WR1_PROG(REG_0024H, 0x00000000U);

            WR1_PROG(REG_009CH, 0x810100a0U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &S_RAM[0]);
            S_RAM[0] = bswap_32big(S_RAM[0]);

            WR1_PROG(REG_0014H, 0x00020064U);

			r_rsip_func_sub_writeby1words_blocking(InData_Msg2, S_RAM[0]);

            WR1_PROG(REG_0014H, 0x00000000U);
            WAIT_STS(REG_0118H, 8, 0);
            WR1_PROG(REG_0040H, 0x00001600U);

            WAIT_STS(REG_0118H, 4, 1);

            WR1_PROG(REG_0094H, 0x0000b420U);
            WR1_PROG(REG_0094H, 0x00000010U);
            WR1_PROG(REG_0094H, 0x00003801U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x000000efU));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x45749eafU), bswap_32big(0x0752c889U), bswap_32big(0x0d3046a9U), bswap_32big(0x415a47a3U));
            r_rsip_func103();

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x0c200104U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_009CH, 0x80010020U);
            WR1_PROG(REG_0000H, 0x03410005U);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0000H, 0x0001000dU);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);

            WR1_PROG(REG_0094H, 0x000034c1U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef03U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x8b5a01baU), bswap_32big(0x9638c00cU), bswap_32big(0x3dc207feU), bswap_32big(0x2ab511e6U));
            r_rsip_func243();

            WR1_PROG(REG_0094H, 0x0000b4c0U);
            WR1_PROG(REG_0094H, 0x0156b7a7U);

            WR1_PROG(REG_0014H, 0x000000a7U);
            WR1_PROG(REG_009CH, 0x800100e0U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x0000ef03U));
            WR1_PROG(REG_0024H, 0x00000000U);

            r_rsip_func101(bswap_32big(0x2934b19bU), bswap_32big(0x3a1c004fU), bswap_32big(0x9008117dU), bswap_32big(0xb0f4962bU));
            r_rsip_func144();

            r_rsip_func100(bswap_32big(0xfa2d85c9U), bswap_32big(0x8dc0b7ceU), bswap_32big(0xf4336803U), bswap_32big(0x557cf531U));
            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000044U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0014H, 0x000000a1U);
            WR1_PROG(REG_00D0H, 0x08000054U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

            WR1_PROG(REG_0094H, 0x00007c00U);
            WR1_PROG(REG_0040H, 0x00600000U);

            if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000000U)
            {
                r_rsip_func100(bswap_32big(0x47388d51U), bswap_32big(0xdea1cea4U), bswap_32big(0xac3a8ab8U), bswap_32big(0xe8cbfc5fU));
                WR1_PROG(REG_00D4H, 0x40000100U);
                WR1_PROG(REG_00D0H, 0xe7009d07U);
                WR1_PROG(REG_0000H, 0x00450021U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0008H, 0x00001022U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[1]);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[5]);

                r_rsip_func100(bswap_32big(0x0ee29ddeU), bswap_32big(0xc7de9518U), bswap_32big(0xb2205ddcU), bswap_32big(0x97089102U));
                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x0c000104U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x09108105U);
                WR1_PROG(REG_0000H, 0x00410011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0008H, 0x00001012U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[9]);

                r_rsip_func101(bswap_32big(0x7855c10cU), bswap_32big(0xa43042e5U), bswap_32big(0x1c80aa70U), bswap_32big(0xd40f5a61U));
            }
            else if (RD1_MASK(REG_0044H, 0xffffffffU) == 0x00000001U)
            {
                r_rsip_func100(bswap_32big(0xcef37b34U), bswap_32big(0xc94d950fU), bswap_32big(0x7cf1ecf7U), bswap_32big(0x57007852U));
                WR1_PROG(REG_00D4H, 0x40000200U);
                WR1_PROG(REG_00D0H, 0xe7009d07U);
                WR1_PROG(REG_0000H, 0x00450031U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0008H, 0x00001032U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[1]);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[5]);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[9]);

                r_rsip_func100(bswap_32big(0x37b18854U), bswap_32big(0x7725d528U), bswap_32big(0x0fe6688fU), bswap_32big(0xef318b64U));
                WR1_PROG(REG_0014H, 0x000000a1U);
                WR1_PROG(REG_00D0H, 0x0c000104U);
                WAIT_STS(REG_0014H, 31, 1);
                WR1_PROG(REG_002CH, bswap_32big(0x00000000U));

                WR1_PROG(REG_00D4H, 0x40000000U);
                WR1_PROG(REG_00D0H, 0x09108105U);
                WR1_PROG(REG_0000H, 0x00410011U);
                WAIT_STS(REG_0004H, 30, 0);
                WR1_PROG(REG_0040H, 0x00001800U);

                WR1_PROG(REG_0008H, 0x00001012U);
                WAIT_STS(REG_0008H, 30, 1);
                RD4_ADDR(REG_002CH, &OutData_KDFInfo[13]);

                r_rsip_func101(bswap_32big(0xedf37c05U), bswap_32big(0xf761aaa4U), bswap_32big(0xef855d81U), bswap_32big(0xe2dc0b19U));
            }

            r_rsip_func100(bswap_32big(0x0481c404U), bswap_32big(0x677c949bU), bswap_32big(0xb594f0ffU), bswap_32big(0x0436490cU));
            WR1_PROG(REG_009CH, 0x81010020U);
            WR1_PROG(REG_0008H, 0x00005006U);
            WAIT_STS(REG_0008H, 30, 1);
            RD1_ADDR(REG_002CH, &OutData_KDFInfo[0]);

            r_rsip_func102(bswap_32big(0x9c49974fU), bswap_32big(0x496a0ed9U), bswap_32big(0x6be6b191U), bswap_32big(0x9c0ee206U));
            WR1_PROG(REG_006CH, 0x00000040U);
            WAIT_STS(REG_0020H, 12, 0);

            return RSIP_RET_PASS;
        }
    }
}
