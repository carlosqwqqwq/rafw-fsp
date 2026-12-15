/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_Sha2HmacFinalSub (const uint32_t InData_Cmd[],
                                   const uint32_t InData_Msg[],
                                   const uint32_t InData_MAC[],
                                   const uint32_t InData_length[],
                                   uint32_t       OutData_MAC[],
                                   const uint32_t MAX_CNT)
{
    uint32_t iLoop = 0U;
    uint32_t jLoop = 0U;

    SCE_CHAIN_CHECK_TRANSFER_END();
    WAIT_STS(REG_118H, 0, 1);

    WR1_PROG(REG_14H, 0x00020064U);

    hw_sce_func_sub_writeby16words_withremainder_blocking(InData_Msg, (uint64_t)MAX_CNT);

    WR1_PROG(REG_14H, 0x00000000U);
    WAIT_STS(REG_118H, 8, 0);
    WR1_PROG(REG_40H, 0x00001600U);

    WAIT_STS(REG_118H, 4, 1);

    WR1_PROG(REG_94H, 0x38008880U);
    WR1_PROG(REG_94H, 0x00000003U);
    WR1_PROG(REG_94H, 0x1000b480U);
    WR1_PROG(REG_94H, 0x00000001U);

    WR1_PROG(REG_94H, 0x38008880U);
    WR1_PROG(REG_94H, 0x00000004U);
    WR1_PROG(REG_94H, 0x1000b480U);
    WR1_PROG(REG_94H, 0x00000002U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_Cmd[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    WR1_PROG(REG_94H, 0x38000c00U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00270000U);

    HW_SCE_p_func100(0xeb9b3126U, 0xcf1a243dU, 0x0cfc1b57U, 0xe36031f4U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        HW_SCE_p_func100(0x7e223ff2U, 0xc89169b0U, 0xe1ca9d71U, 0xe22fe97dU);

        WR1_PROG(REG_94H, 0x00007c04U);
        WR1_PROG(REG_40H, 0x00600000U);

        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
        {
            HW_SCE_p_func100(0x298acd76U, 0x58d01c75U, 0xa0e047d8U, 0x2ff4a6e9U);
            WR1_PROG(REG_08H, 0x0000401eU);
            WAIT_STS(REG_08H, 30, 1);
            RD7_ADDR(REG_2CH, &OutData_MAC[0]);

            HW_SCE_p_func102(0x5ef2d94bU, 0xde619f26U, 0xb391ddefU, 0xa2438c07U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            HW_SCE_p_func100(0x298d9f39U, 0x70155e3dU, 0x1964f9e2U, 0x24ff89a5U);
            WR1_PROG(REG_08H, 0x00004022U);
            WAIT_STS(REG_08H, 30, 1);
            RD8_ADDR(REG_2CH, &OutData_MAC[0]);

            HW_SCE_p_func102(0x6d35b5feU, 0x2ae27162U, 0x8e3316d6U, 0x9e3d2567U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            HW_SCE_p_func100(0x6a85c86aU, 0xf536e919U, 0xe78e85b4U, 0x5bfb9cc7U);
            WR1_PROG(REG_08H, 0x00004032U);
            WAIT_STS(REG_08H, 30, 1);
            RD12_ADDR(REG_2CH, &OutData_MAC[0]);

            HW_SCE_p_func102(0x9c5fdeb0U, 0x07d5877cU, 0x92e90c36U, 0x6c151e84U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            HW_SCE_p_func100(0x92693d34U, 0x745fc35fU, 0x63707ce9U, 0x7aa93987U);
            WR1_PROG(REG_08H, 0x00004042U);
            WAIT_STS(REG_08H, 30, 1);
            RD16_ADDR(REG_2CH, &OutData_MAC[0]);

            HW_SCE_p_func102(0xedeed26dU, 0x760385eeU, 0x8031eb4eU, 0xc37ceb27U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);
        }

        return FSP_SUCCESS;
    }
    else
    {
        HW_SCE_p_func100(0x63347811U, 0x47fae101U, 0x0de33af2U, 0xe09f0d6bU);

        WR1_PROG(REG_14H, 0x000000c7U);
        WR1_PROG(REG_9CH, 0x80010020U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_length[0]);
        WR1_PROG(REG_24H, 0x00000000U);

        WR1_PROG(REG_94H, 0x00007c04U);
        WR1_PROG(REG_40H, 0x00600000U);

        if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000001U)
        {
            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x0000001cU);

            HW_SCE_p_func101(0x749074b2U, 0xc273bef4U, 0x2eb25957U, 0x0034a038U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000002U)
        {
            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x00000020U);

            HW_SCE_p_func101(0x98f4b383U, 0xa302f568U, 0x6d14271cU, 0x6f91ce80U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000005U)
        {
            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x00000030U);

            HW_SCE_p_func101(0xc0561c5dU, 0xc7c8b834U, 0xc2002153U, 0x03d497e6U);
        }
        else if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000006U)
        {
            WR1_PROG(REG_94H, 0x0000b440U);
            WR1_PROG(REG_94H, 0x00000040U);

            HW_SCE_p_func101(0x2168b408U, 0xb0d6678eU, 0x25d61971U, 0x8742c1c3U);
        }

        WR1_PROG(REG_94H, 0x3420a820U);
        WR1_PROG(REG_94H, 0x00000004U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        WR1_PROG(REG_94H, 0x34202841U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x316a9353U, 0xe31e05caU, 0x83044c2dU, 0xa37b0615U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x457705d3U, 0x36016ec2U, 0x31b01e08U, 0xcf300dbaU);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
        else
        {
            HW_SCE_p_func100(0xcb285b57U, 0x34b4a2b5U, 0x1fa2daccU, 0xac8311cfU);

            WR1_PROG(REG_94H, 0x000008c6U);

            WR1_PROG(REG_94H, 0x000008a5U);

            WR1_PROG(REG_94H, 0x0000a440U);
            WR1_PROG(REG_94H, 0x0000000fU);
            WR1_PROG(REG_94H, 0x00046842U);
            WR1_PROG(REG_94H, 0x00026c42U);

            WR1_PROG(REG_9CH, 0x81010040U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &S_RAM[0]);
            S_RAM[0] = change_endian_long(S_RAM[0]);

            for (iLoop = 0U; iLoop < S_RAM[0]; )
            {
                HW_SCE_p_func100(0x41f623afU, 0xfeee21a9U, 0xd04e9cdfU, 0x0da04214U);

                WR1_PROG(REG_94H, 0x000008e7U);

                WR1_PROG(REG_94H, 0x00000863U);

                WR1_PROG(REG_94H, 0x380088c0U);
                WR1_PROG(REG_94H, 0x00000004U);
                WR1_PROG(REG_94H, 0x2000d060U);

                WR1_PROG(REG_94H, 0x38008880U);
                WR1_PROG(REG_94H, 0x00000001U);
                WR1_PROG(REG_94H, 0x2000d060U);

                WR1_PROG(REG_94H, 0x00007c03U);
                WR1_PROG(REG_40H, 0x00600000U);

                if (RD1_MASK(REG_44H, 0xffffffffU) == 0x00000000U)
                {
                    WR1_PROG(REG_9CH, 0x80830007U);
                    WR1_PROG(REG_00H, 0x0345000dU);

                    WAIT_STS(REG_04H, 30, 0);
                    WR1_PROG(REG_40H, 0x00001800U);

                    WR1_PROG(REG_14H, 0x000002c1U);
                    WR1_PROG(REG_D0H, 0x08000045U);
                    WAIT_STS(REG_14H, 31, 1);
                    WR3_ADDR(REG_2CH, &InData_MAC[iLoop]);
                    WR1_PROG(REG_14H, 0x000000a1U);
                    WAIT_STS(REG_14H, 31, 1);
                    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

                    HW_SCE_p_func101(0xfe373f35U, 0x8d9c9d75U, 0x2c642c0fU, 0xb8c1f885U);
                }
                else
                {
                    WR1_PROG(REG_9CH, 0x80840007U);
                    WR1_PROG(REG_00H, 0x03450011U);

                    WAIT_STS(REG_04H, 30, 0);
                    WR1_PROG(REG_40H, 0x00001800U);

                    WR1_PROG(REG_14H, 0x000003c1U);
                    WR1_PROG(REG_D0H, 0x08000045U);
                    WAIT_STS(REG_14H, 31, 1);
                    WR4_ADDR(REG_2CH, &InData_MAC[iLoop]);

                    HW_SCE_p_func101(0x6558568bU, 0x239d2226U, 0xf759e71eU, 0x0e2f00b1U);
                }

                WR1_PROG(REG_94H, 0x00000800U);
                for (jLoop = 0U; jLoop < 16U; jLoop++)
                {
                    WR1_PROG(REG_94H, 0x3c0028a1U);
                    WR1_PROG(REG_94H, 0x12003c07U);
                    WR1_PROG(REG_94H, 0x00002ce0U);
                    WR1_PROG(REG_94H, 0x00002ca0U);
                }

                WR1_PROG(REG_D0H, 0x9c000005U);
                WR1_PROG(REG_94H, 0x000008e7U);
                WR1_PROG(REG_9CH, 0x81840007U);
                WR1_PROG(REG_00H, 0x00490011U);
                WAIT_STS(REG_04H, 30, 0);
                WR1_PROG(REG_40H, 0x00001800U);

                WR1_PROG(REG_94H, 0x0000a4c0U);
                WR1_PROG(REG_94H, 0x00000004U);

                HW_SCE_p_func101(0x1e222d1cU, 0xdf46e395U, 0xef4b01beU, 0x3be96840U);
                iLoop = iLoop + 4U;
            }

            WR1_PROG(REG_94H, 0x000008c2U);

            WR1_PROG(REG_94H, 0x00007c06U);
            WR1_PROG(REG_40H, 0x00602000U);

            HW_SCE_p_func100(0x33462273U, 0xe94615c1U, 0x15cf1238U, 0x4203f05aU);
            WR1_PROG(REG_40H, 0x00400000U);

            if (CHCK_STS(REG_40H, 22, 1))
            {
                HW_SCE_p_func102(0x37178ef2U, 0x8a6a3f0dU, 0x5695195bU, 0x029556ceU);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_ERR_CRYPTO_SCE_FAIL;
            }
            else
            {
                HW_SCE_p_func100(0xbee7df61U, 0x887a0d03U, 0x758f7e8fU, 0xd17c8e41U);
                WR1_PROG(REG_3CH, 0x00000030U);

                HW_SCE_p_func102(0x8b14ecdeU, 0xbfe3ca70U, 0x9ea11157U, 0x475e6311U);
                WR1_PROG(REG_6CH, 0x00000040U);
                WAIT_STS(REG_20H, 12, 0);

                return FSP_SUCCESS;
            }
        }
    }
}
