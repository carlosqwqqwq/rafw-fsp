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

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

static rsip_pkc_operationstate_t r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_INIT;

rsip_ret_t r_rsip_func088 (void)
{
    WR1_PROG(REG_0094H, 0x000034c7U);

    WR1_PROG(REG_00A0H, 0x20010000U);
    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000f881U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x032d7132U),
                   bswap_32big(0x191b4830U),
                   bswap_32big(0x49be1736U),
                   bswap_32big(0x421bc759U));
    r_rsip_func103();
    WR1_PROG(REG_00B0H, 0x0000140fU);
    WR1_PROG(REG_0014H, 0x000000a1U);
    WR1_PROG(REG_00D0H, 0x0c200104U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));
    WR1_PROG(REG_0000H, 0x00c10011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000f882U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x49f26298U),
                   bswap_32big(0x6ccee613U),
                   bswap_32big(0x2e4f90faU),
                   bswap_32big(0x08b33fefU));
    r_rsip_func103();
    WR1_PROG(REG_0014H, 0x000000a1U);
    WR1_PROG(REG_00D0H, 0x0c200104U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));
    WR1_PROG(REG_0000H, 0x00c10011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_00B0H, 0x00001428U);
    WR1_PROG(REG_0000H, 0x00c0001dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B0H, 0x0000142dU);
    WR1_PROG(REG_0000H, 0x00c0001dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

    WR1_PROG(REG_00B4H, 0x002d000aU);
    WR1_PROG(REG_00B8H, 0x00140000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B8H, 0x00000014U);

    WR1_PROG(REG_00A4H, 0x04040010U);

    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x0028000fU);
    WR1_PROG(REG_00B8H, 0x00230014U);

    WR1_PROG(REG_00A4H, 0x04040002U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00280023U);
    WR1_PROG(REG_00B8H, 0x00140000U);

    WR1_PROG(REG_00A4H, 0x04040009U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00140032U);
    WR1_PROG(REG_00B8H, 0x000f000aU);

    WR1_PROG(REG_00A4H, 0x04040005U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x0028000fU);
    WR1_PROG(REG_00B8H, 0x002d0000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x68b9fb6cU),
                   bswap_32big(0x4de45d0eU),
                   bswap_32big(0x4be15250U),
                   bswap_32big(0xc3dc275cU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0x8836d20bU),
                       bswap_32big(0xb48c85acU),
                       bswap_32big(0xa740d4dfU),
                       bswap_32big(0xac21ba7cU));
        r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_NOWAIT;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x48d7ba3bU),
                       bswap_32big(0xa1ffa182U),
                       bswap_32big(0x60c10b8aU),
                       bswap_32big(0x13786271U));
        WR1_PROG(REG_00B8H, 0x00000005U);

        WR1_PROG(REG_00A4H, 0x04040010U);

        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00280037U);
        WR1_PROG(REG_00B8H, 0x00230005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000143cU);
        WR1_PROG(REG_0000H, 0x00c00021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x003c005fU);
        WR1_PROG(REG_00B8H, 0x00280000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x003c0005U);
        WR1_PROG(REG_00B8H, 0x002d0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x000f0023U);
        WR1_PROG(REG_00B8H, 0x0046002dU);

        WR1_PROG(REG_00A4H, 0x04040015U);
        WR1_PROG(REG_0020H, 0x00000004U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WR1_PROG(REG_0024H, 0x00000000U);
        r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_WAIT0_BUSY;
    }

    return (RSIP_PKC_OPERATION_STATE_WAIT0_BUSY == r_rsip_func088_state) ? RSIP_RET_LONG_POLLING_BUSY : RSIP_RET_PASS;
}

rsip_ret_t r_rsip_func088_wait_0 (void)
{
    if (RSIP_PKC_OPERATION_STATE_WAIT0_BUSY != r_rsip_func088_state)
    {
        return RSIP_RET_PASS;
    }

    WAIT_STS(REG_0020H, 11, 0);
    WR1_PROG(REG_0040H, 0x00001b00U);
    WR1_PROG(REG_0020H, 0x00000000U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00000d00U);

    WR1_PROG(REG_00B0H, 0x0000140fU);
    WR1_PROG(REG_0000H, 0x00c0001dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x000f0046U);
    WR1_PROG(REG_00B8H, 0x004b0000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x75c5001cU),
                   bswap_32big(0x7bc40bf1U),
                   bswap_32big(0x230ab4b6U),
                   bswap_32big(0x3f42daa6U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0x3268496cU),
                       bswap_32big(0x7e1cfbf1U),
                       bswap_32big(0xb5a5c65eU),
                       bswap_32big(0x6838cb7dU));
        r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_WAIT0_DONE;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x5dac0816U),
                       bswap_32big(0x71a23ccaU),
                       bswap_32big(0x8e19c7bfU),
                       bswap_32big(0x9d7b6e20U));
        WR1_PROG(REG_00B4H, 0x00140023U);
        WR1_PROG(REG_00B8H, 0x0055002dU);

        WR1_PROG(REG_00A4H, 0x04040015U);
        WR1_PROG(REG_0020H, 0x00000004U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WR1_PROG(REG_0024H, 0x00000000U);
        r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_WAIT1_BUSY;
    }

    return (RSIP_PKC_OPERATION_STATE_WAIT1_BUSY == r_rsip_func088_state) ? RSIP_RET_LONG_POLLING_BUSY : RSIP_RET_PASS;
}

rsip_ret_t r_rsip_func088_wait_1 (void)
{
    if (RSIP_PKC_OPERATION_STATE_WAIT1_BUSY != r_rsip_func088_state)
    {
        return RSIP_RET_PASS;
    }

    WAIT_STS(REG_0020H, 11, 0);
    WR1_PROG(REG_0040H, 0x00001b00U);
    WR1_PROG(REG_0020H, 0x00000000U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00000d00U);

    WR1_PROG(REG_00B0H, 0x0000140fU);
    WR1_PROG(REG_0000H, 0x00c0001dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x000f0055U);
    WR1_PROG(REG_00B8H, 0x00190000U);

    WR1_PROG(REG_00A4H, 0x0404000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x2e6b6232U),
                   bswap_32big(0x420641c4U),
                   bswap_32big(0x403b7fc0U),
                   bswap_32big(0xb2c2e756U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0x5bcb931dU),
                       bswap_32big(0xa7e6f36bU),
                       bswap_32big(0xa358821bU),
                       bswap_32big(0x48024473U));
    }
    else
    {
        r_rsip_func100(bswap_32big(0x39545f9eU),
                       bswap_32big(0xad9c7449U),
                       bswap_32big(0xda108a0dU),
                       bswap_32big(0xbeae8bfdU));
        WR1_PROG(REG_00B4H, 0x000f0055U);
        WR1_PROG(REG_00B8H, 0x00230005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00001414U);
        WR1_PROG(REG_0000H, 0x00c0001dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

        WR1_PROG(REG_00B4H, 0x00140005U);
        WR1_PROG(REG_00B8H, 0x000f0000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x000f0023U);
        WR1_PROG(REG_00B8H, 0x00140005U);

        WR1_PROG(REG_00A4H, 0x04040000U);
        WR1_PROG(REG_0008H, 0x00020000U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x0014004bU);
        WR1_PROG(REG_00B8H, 0x00190005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00140050U);
        WR1_PROG(REG_00B8H, 0x001e0005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x001e0005U);
        WR1_PROG(REG_00B8H, 0x000f0000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0037000fU);
        WR1_PROG(REG_00B8H, 0x00500005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00370019U);
        WR1_PROG(REG_00B8H, 0x000f0005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00001414U);
        WR1_PROG(REG_0000H, 0x00c00021U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x0014000fU);
        WR1_PROG(REG_00B8H, 0x004b0000U);

        WR1_PROG(REG_00A4H, 0x04040009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000142dU);
        WR1_PROG(REG_0000H, 0x00c0001dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x002d0037U);
        WR1_PROG(REG_00B8H, 0x00550005U);

        WR1_PROG(REG_00A4H, 0x04040002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00550046U);
        WR1_PROG(REG_00B8H, 0x00230005U);

        WR1_PROG(REG_00A4H, 0x04040013U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x002d0023U);
        WR1_PROG(REG_00B8H, 0x00280000U);

        WR1_PROG(REG_00A4H, 0x0404000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0x310c1ee3U),
                       bswap_32big(0x8930d0d7U),
                       bswap_32big(0xb2e07da6U),
                       bswap_32big(0xbd82643aU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x00000800U);

            r_rsip_func101(bswap_32big(0xaf966ac6U),
                           bswap_32big(0x33b22ed5U),
                           bswap_32big(0x7b4eb57fU),
                           bswap_32big(0xaf64483bU));
        }
        else
        {
            r_rsip_func100(bswap_32big(0xb95719d2U),
                           bswap_32big(0x94e714deU),
                           bswap_32big(0x8c366cc8U),
                           bswap_32big(0x5dba5115U));
            WR1_PROG(REG_00B4H, 0x002d0023U);
            WR1_PROG(REG_00B8H, 0x00280005U);

            WR1_PROG(REG_00A4H, 0x04040002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B0H, 0x00001414U);
            WR1_PROG(REG_0000H, 0x00c0001dU);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0014H, 0x000000a5U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

            WR1_PROG(REG_00B4H, 0x00140005U);
            WR1_PROG(REG_00B8H, 0x000f0000U);

            WR1_PROG(REG_00A4H, 0x0404000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x000f0028U);
            WR1_PROG(REG_00B8H, 0x00140005U);

            WR1_PROG(REG_00A4H, 0x04040000U);
            WR1_PROG(REG_0008H, 0x00020000U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            WR1_PROG(REG_00B4H, 0x00140019U);
            WR1_PROG(REG_00B8H, 0x00280005U);

            WR1_PROG(REG_00A4H, 0x04040002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x0014001eU);
            WR1_PROG(REG_00B8H, 0x002d0005U);

            WR1_PROG(REG_00A4H, 0x04040002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0094H, 0x0000b400U);
            WR1_PROG(REG_0094H, 0xb4312fb8U);

            r_rsip_func101(bswap_32big(0x43999f7bU),
                           bswap_32big(0x212605e1U),
                           bswap_32big(0xc2327123U),
                           bswap_32big(0x4dd39d96U));
        }
    }

    r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_WAIT1_DONE;

    return RSIP_RET_PASS;
}

void r_rsip_func088_end (void)
{
    if ((RSIP_PKC_OPERATION_STATE_NOWAIT != r_rsip_func088_state) &&
        (RSIP_PKC_OPERATION_STATE_WAIT0_DONE != r_rsip_func088_state) &&
        (RSIP_PKC_OPERATION_STATE_WAIT1_DONE != r_rsip_func088_state))
    {
        return;
    }

    r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_INIT;

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0xb4312fb8U);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x000034e6U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}

void r_rsip_func088_reset (void)
{
    r_rsip_func088_state = RSIP_PKC_OPERATION_STATE_INIT;
}
