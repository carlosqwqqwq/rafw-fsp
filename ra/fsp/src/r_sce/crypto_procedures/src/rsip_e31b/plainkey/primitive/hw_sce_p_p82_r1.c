/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"

fsp_err_t HW_SCE_DRBGInstantiateSub (const uint32_t InData_Mode[], const uint32_t InData_TRN[], uint32_t OutData_Mode[])
{
    if (RD1_MASK(REG_6CH, 0x00000017U) != 0)
    {
        return FSP_ERR_CRYPTO_SCE_RESOURCE_CONFLICT;
    }

    WR1_PROG(REG_70H, 0x00820001U);
    WR1_PROG(REG_4CH, 0x00000000U);

    WR1_PROG(REG_14H, 0x000000c7U);
    WR1_PROG(REG_9CH, 0x80010000U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, InData_Mode[0]);
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func100(0x5eccb04cU, 0x79005869U, 0x4fb33751U, 0x89bce8c0U);
    WR1_PROG(REG_D0H, 0x4a470044U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_D0H, 0x0e4704c4U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x01520398U));

    WR1_PROG(REG_94H, 0x3420a800U);
    WR1_PROG(REG_94H, 0x00000002U);
    WR1_PROG(REG_9CH, 0x00000080U);
    WR1_PROG(REG_40H, 0x00A70000U);

    HW_SCE_p_func100(0xef74b6daU, 0x41957ae9U, 0x52179742U, 0x4808a503U);
    WR1_PROG(REG_40H, 0x00400000U);

    if (CHCK_STS(REG_40H, 22, 1))
    {
        WR1_PROG(REG_D8H, 0x2000004cU);

        WR1_PROG(REG_9CH, 0x80010000U);
        WR1_PROG(REG_00H, 0x03480005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_94H, 0x00008c00U);
        WR1_PROG(REG_94H, 0x00000001U);

        WR1_PROG(REG_14H, 0x000000a1U);
        WR1_PROG(REG_D0H, 0x08000044U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

        WR1_PROG(REG_D4H, 0x00000200U);
        WR1_PROG(REG_D0H, 0xe8049007U);
        WR1_PROG(REG_00H, 0x0040000dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_9CH, 0x81010000U);
        WR1_PROG(REG_00H, 0x00490005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00480021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_14H, 0x000000a1U);
        WR1_PROG(REG_D0H, 0x0c100104U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

        WR1_PROG(REG_D0H, 0x08000055U);
        WR1_PROG(REG_00H, 0x00410009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00010009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00400009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_D0H, 0x07040d05U);
        WR1_PROG(REG_00H, 0x00480011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_D0H, 0x9c100005U);
        WR1_PROG(REG_00H, 0x00410009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00010009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00400009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0xc61af385U, 0x41918688U, 0x91a5df72U, 0x94f7ff48U);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            HW_SCE_p_func102(0x5f81a48bU, 0xb7cd89a4U, 0x6e6f0e62U, 0xded24c10U);
            WR1_PROG(REG_6CH, 0x00000040U);
            WAIT_STS(REG_20H, 12, 0);

            return FSP_ERR_CRYPTO_SCE_RETRY;
        }
        else
        {
            HW_SCE_p_func100(0x7c4f1cd3U, 0x70ce09f1U, 0x561f48f0U, 0xc794953fU);
            WR1_PROG(REG_9CH, 0x81010000U);
            WR1_PROG(REG_08H, 0x00005006U);
            WAIT_STS(REG_08H, 30, 1);
            RD1_ADDR(REG_2CH, &OutData_Mode[0]);

            HW_SCE_p_func101(0xc6eb3257U, 0x5ede41b6U, 0x23587fe3U, 0xa3a3d16eU);
        }
    }
    else
    {
        WR1_PROG(REG_94H, 0x00000821U);

        WR1_PROG(REG_94H, 0x38000c00U);
        WR1_PROG(REG_9CH, 0x00000080U);
        WR1_PROG(REG_40H, 0x00270000U);

        HW_SCE_p_func100(0x36c32261U, 0x2d57cbabU, 0x03796328U, 0x1895ac3eU);
        WR1_PROG(REG_40H, 0x00400000U);

        if (CHCK_STS(REG_40H, 22, 1))
        {
            WR1_PROG(REG_14H, 0x000007c7U);
            WR1_PROG(REG_9CH, 0x80880001U);
            hw_sce_func_sub_writeby1words_blocking(InData_TRN, 8U);

            HW_SCE_p_func101(0x2dc6543aU, 0x4f2bab8dU, 0x46b4cb21U, 0xf14d9a23U);
        }
        else
        {
            HW_SCE_p_func302(InData_TRN);

            HW_SCE_p_func101(0xf2d986c4U, 0x741303b7U, 0x54ca3016U, 0xc36de8a4U);
        }

        HW_SCE_p_func100(0xf7b2de7aU, 0x1e1e3577U, 0xf5527872U, 0xda4e66e7U);
        WR1_PROG(REG_D8H, 0x4000004cU);

        WR1_PROG(REG_14H, 0x000000a1U);
        WR1_PROG(REG_D0H, 0x08000044U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

        WR1_PROG(REG_D0H, 0xe8041105U);
        WR1_PROG(REG_00H, 0x0040000dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_9CH, 0x81010000U);
        WR1_PROG(REG_00H, 0x00490005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x0001000dU);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x02010005U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0x2f53ac80U, 0xd78389b2U, 0x3bc6b240U, 0x90a2ec54U);
        WR1_PROG(REG_14H, 0x000000a1U);
        WR1_PROG(REG_D0H, 0x080000b4U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

        HW_SCE_p_func100(0xa517debbU, 0x394971cdU, 0xdc140c63U, 0x6e190c65U);
        WR1_PROG(REG_14H, 0x000003a1U);
        WR1_PROG(REG_D0H, 0x08000075U);
        WAIT_STS(REG_14H, 31, 1);
        WR4_PROG(REG_2CH, change_endian_long(0x00000000U), change_endian_long(0x00000000U),
                 change_endian_long(0x00000000U), change_endian_long(0x00000001U));

        WR1_PROG(REG_D4H, 0x00000100U);
        WR1_PROG(REG_D0H, 0x07338d07U);
        WR1_PROG(REG_94H, 0x00000821U);
        WR1_PROG(REG_9CH, 0x81880001U);
        WR1_PROG(REG_00H, 0x00490021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_D4H, 0x00000100U);
        WR1_PROG(REG_D0H, 0xe8048107U);
        WR1_PROG(REG_00H, 0x00410021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x02010021U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func100(0xe7b38449U, 0xcaaf4248U, 0xdba38a50U, 0xbd414228U);
        WR1_PROG(REG_14H, 0x000000a1U);
        WR1_PROG(REG_D0H, 0x0c000104U);
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

        WR1_PROG(REG_D0H, 0x09140105U);
        WR1_PROG(REG_00H, 0x00410011U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        WR1_PROG(REG_00H, 0x02010009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);
        WR1_PROG(REG_00H, 0x00010009U);
        WAIT_STS(REG_04H, 30, 0);
        WR1_PROG(REG_40H, 0x00001800U);

        HW_SCE_p_func101(0xf9366bd5U, 0x2de0f4d0U, 0x3b2bebf6U, 0xafa32274U);
    }

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00008201U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x2fb3c05fU, 0xecb21389U, 0xca5b119fU, 0x8897b233U);
    HW_SCE_p_func103();

    HW_SCE_p_func100(0x8dda4214U, 0x5a091deeU, 0x61de3e38U, 0x3b39bf63U);
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c2000d4U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_14H, 0x000000a7U);
    WR1_PROG(REG_9CH, 0x800100e0U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00008202U));
    WR1_PROG(REG_24H, 0x00000000U);

    HW_SCE_p_func101(0x7317b5c5U, 0x1c5186bcU, 0x88c1c61dU, 0x908146f6U);
    HW_SCE_p_func103();
    WR1_PROG(REG_14H, 0x000000a1U);
    WR1_PROG(REG_D0H, 0x0c200104U);
    WAIT_STS(REG_14H, 31, 1);
    WR1_PROG(REG_2CH, change_endian_long(0x00000000U));

    WR1_PROG(REG_A0H, 0x00030000U);
    WR1_PROG(REG_04H, 0x20000000U);
    WR1_PROG(REG_B0H, 0x00000401U);

    WR1_PROG(REG_00H, 0x00c10009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);
    WR1_PROG(REG_00H, 0x00010009U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_04H, 0x00000000U);
    WR1_PROG(REG_A0H, 0x00030000U);
    WR1_PROG(REG_B0H, 0x0000f400U);
    WR1_PROG(REG_00H, 0x00c00801U);
    WAIT_STS(REG_04H, 30, 0);
    WR1_PROG(REG_40H, 0x00001800U);

    WR1_PROG(REG_70H, 0x00008003U);
    WR1_PROG(REG_78H, 0x00000d01U);

    WR1_PROG(REG_70H, 0x00008001U);

    WR1_PROG(REG_78H, 0x00000221U);

    HW_SCE_p_func102(0x57f00e0cU, 0xa977062cU, 0xa3931aefU, 0x8795f07aU);
    WR1_PROG(REG_6CH, 0x00000040U);
    WAIT_STS(REG_20H, 12, 0);

    return FSP_SUCCESS;
}
