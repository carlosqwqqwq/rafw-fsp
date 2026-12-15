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

static rsip_pkc_operationstate_t r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_INIT;

rsip_ret_t r_rsip_func089 (void)
{
    WR1_PROG(REG_0094H, 0x000034c7U);

    WR1_PROG(REG_00A0H, 0x20010000U);
    WR1_PROG(REG_0014H, 0x000000a7U);
    WR1_PROG(REG_009CH, 0x800100e0U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x0000f891U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0xd197f89cU),
                   bswap_32big(0x157033f3U),
                   bswap_32big(0xe39312bdU),
                   bswap_32big(0x60adc9efU));
    r_rsip_func103();
    WR1_PROG(REG_00B0H, 0x00009415U);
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
    WR1_PROG(REG_002CH, bswap_32big(0x0000f892U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0xf7761319U),
                   bswap_32big(0xa0aa6814U),
                   bswap_32big(0xf31ab3b9U),
                   bswap_32big(0xd5314527U));
    r_rsip_func103();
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
    WR1_PROG(REG_002CH, bswap_32big(0x0000f893U));
    WR1_PROG(REG_0024H, 0x00000000U);

    r_rsip_func101(bswap_32big(0x39770e08U),
                   bswap_32big(0xe2ce5c70U),
                   bswap_32big(0x6c0118dbU),
                   bswap_32big(0xe3cd06bfU));
    r_rsip_func103();
    WR1_PROG(REG_0014H, 0x000000a1U);
    WR1_PROG(REG_00D0H, 0x0c200104U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000000U));
    WR1_PROG(REG_0000H, 0x00c10011U);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);

    WR1_PROG(REG_00B0H, 0x00009438U);
    WR1_PROG(REG_0000H, 0x00c0002dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B0H, 0x0000943fU);
    WR1_PROG(REG_0000H, 0x00c0002dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

    WR1_PROG(REG_00B4H, 0x003f000eU);
    WR1_PROG(REG_00B8H, 0x001c0000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B8H, 0x0000001cU);

    WR1_PROG(REG_00A4H, 0x06060010U);

    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00380015U);
    WR1_PROG(REG_00B8H, 0x0031001cU);

    WR1_PROG(REG_00A4H, 0x06060002U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00380031U);
    WR1_PROG(REG_00B8H, 0x001c0000U);

    WR1_PROG(REG_00A4H, 0x06060009U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x001c0046U);
    WR1_PROG(REG_00B8H, 0x0015000eU);

    WR1_PROG(REG_00A4H, 0x06060005U);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_00B4H, 0x00380015U);
    WR1_PROG(REG_00B8H, 0x003f0000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x41dc33ddU),
                   bswap_32big(0xdebef84eU),
                   bswap_32big(0x4307b1b0U),
                   bswap_32big(0xf833822dU));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0x697aa874U),
                       bswap_32big(0x7c262a5fU),
                       bswap_32big(0x33e30c5dU),
                       bswap_32big(0x1236704bU));
        r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_NOWAIT;
    }
    else
    {
        r_rsip_func100(bswap_32big(0xcd3a8e7aU),
                       bswap_32big(0x277de635U),
                       bswap_32big(0x9f6fdc93U),
                       bswap_32big(0xdd8aad23U));
        WR1_PROG(REG_00B8H, 0x00000007U);

        WR1_PROG(REG_00A4H, 0x06060010U);

        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x0038004dU);
        WR1_PROG(REG_00B8H, 0x00310007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x00009454U);
        WR1_PROG(REG_0000H, 0x00c00031U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x00540085U);
        WR1_PROG(REG_00B8H, 0x00380000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00540007U);
        WR1_PROG(REG_00B8H, 0x003f0000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00150031U);
        WR1_PROG(REG_00B8H, 0x0062003fU);

        WR1_PROG(REG_00A4H, 0x06060015U);
        WR1_PROG(REG_0020H, 0x00000004U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WR1_PROG(REG_0024H, 0x00000000U);
        r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_WAIT0_BUSY;
    }

    return (RSIP_PKC_OPERATION_STATE_WAIT0_BUSY == r_rsip_func089_state) ? RSIP_RET_LONG_POLLING_BUSY : RSIP_RET_PASS;
}

rsip_ret_t r_rsip_func089_wait_0 (void)
{
    if (RSIP_PKC_OPERATION_STATE_WAIT0_BUSY != r_rsip_func089_state)
    {
        return RSIP_RET_PASS;
    }

    WAIT_STS(REG_0020H, 11, 0);
    WR1_PROG(REG_0040H, 0x00001b00U);
    WR1_PROG(REG_0020H, 0x00000000U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00000d00U);

    WR1_PROG(REG_00B0H, 0x00009415U);
    WR1_PROG(REG_0000H, 0x00c0002dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x00150062U);
    WR1_PROG(REG_00B8H, 0x00690000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0xb5af4e75U),
                   bswap_32big(0x74cd65d4U),
                   bswap_32big(0x61a5e6f6U),
                   bswap_32big(0x5561e601U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0xe1a11b8dU),
                       bswap_32big(0x25a5f327U),
                       bswap_32big(0x2c9cbd50U),
                       bswap_32big(0x71756c8dU));
        r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_WAIT0_DONE;
    }
    else
    {
        r_rsip_func100(bswap_32big(0x73a13027U),
                       bswap_32big(0x6a3607c3U),
                       bswap_32big(0x9cd96de7U),
                       bswap_32big(0xb5322cc0U));
        WR1_PROG(REG_00B4H, 0x001c0031U);
        WR1_PROG(REG_00B8H, 0x0077003fU);

        WR1_PROG(REG_00A4H, 0x06060015U);
        WR1_PROG(REG_0020H, 0x00000004U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WR1_PROG(REG_0024H, 0x00000000U);
        r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_WAIT1_BUSY;
    }

    return (RSIP_PKC_OPERATION_STATE_WAIT1_BUSY == r_rsip_func089_state) ? RSIP_RET_LONG_POLLING_BUSY : RSIP_RET_PASS;
}

rsip_ret_t r_rsip_func089_wait_1 (void)
{
    if (RSIP_PKC_OPERATION_STATE_WAIT1_BUSY != r_rsip_func089_state)
    {
        return RSIP_RET_PASS;
    }

    WAIT_STS(REG_0020H, 11, 0);
    WR1_PROG(REG_0040H, 0x00001b00U);
    WR1_PROG(REG_0020H, 0x00000000U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);
    WR1_PROG(REG_0040H, 0x00000d00U);

    WR1_PROG(REG_00B0H, 0x00009415U);
    WR1_PROG(REG_0000H, 0x00c0002dU);
    WAIT_STS(REG_0004H, 30, 0);
    WR1_PROG(REG_0040H, 0x00001800U);
    WR1_PROG(REG_0014H, 0x000000a5U);
    WAIT_STS(REG_0014H, 31, 1);
    WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

    WR1_PROG(REG_00B4H, 0x00150077U);
    WR1_PROG(REG_00B8H, 0x00230000U);

    WR1_PROG(REG_00A4H, 0x0606000aU);
    WR1_PROG(REG_00A0H, 0x20010001U);
    WAIT_STS(REG_00A8H, 0, 1);
    WR1_PROG(REG_00ACH, 0x00000001U);

    WR1_PROG(REG_0040H, 0x00210000U);

    r_rsip_func100(bswap_32big(0x9df0a250U),
                   bswap_32big(0xdbc921f9U),
                   bswap_32big(0xbf3109faU),
                   bswap_32big(0x9cf74c30U));
    WR1_PROG(REG_0040H, 0x00400000U);

    if (CHCK_STS(REG_0040H, 22, 1))
    {
        WR1_PROG(REG_0094H, 0x00000800U);

        r_rsip_func101(bswap_32big(0x8cb8f6f7U),
                       bswap_32big(0xbfa6b9b5U),
                       bswap_32big(0xfbd6a11fU),
                       bswap_32big(0x550cd808U));
    }
    else
    {
        r_rsip_func100(bswap_32big(0x23b9a9beU),
                       bswap_32big(0x9302a446U),
                       bswap_32big(0x2958b0d5U),
                       bswap_32big(0xfbcdbc0cU));
        WR1_PROG(REG_00B4H, 0x00150077U);
        WR1_PROG(REG_00B8H, 0x00310007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000941cU);
        WR1_PROG(REG_0000H, 0x00c0002dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

        WR1_PROG(REG_00B4H, 0x001c0007U);
        WR1_PROG(REG_00B8H, 0x00150000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00150031U);
        WR1_PROG(REG_00B8H, 0x001c0007U);

        WR1_PROG(REG_00A4H, 0x06060000U);
        WR1_PROG(REG_0008H, 0x00020000U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x001c0069U);
        WR1_PROG(REG_00B8H, 0x00230007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x001c0070U);
        WR1_PROG(REG_00B8H, 0x002a0007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x002a0007U);
        WR1_PROG(REG_00B8H, 0x00150000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x004d0015U);
        WR1_PROG(REG_00B8H, 0x00700007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x004d0023U);
        WR1_PROG(REG_00B8H, 0x00150007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000941cU);
        WR1_PROG(REG_0000H, 0x00c00031U);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);

        WR1_PROG(REG_00B4H, 0x001c0015U);
        WR1_PROG(REG_00B8H, 0x00690000U);

        WR1_PROG(REG_00A4H, 0x06060009U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B0H, 0x0000943fU);
        WR1_PROG(REG_0000H, 0x00c0002dU);
        WAIT_STS(REG_0004H, 30, 0);
        WR1_PROG(REG_0040H, 0x00001800U);
        WR1_PROG(REG_0014H, 0x000000a5U);
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, bswap_32big(0x00000001U));

        WR1_PROG(REG_00B4H, 0x003f004dU);
        WR1_PROG(REG_00B8H, 0x00770007U);

        WR1_PROG(REG_00A4H, 0x06060002U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_00B4H, 0x00770062U);
        WR1_PROG(REG_00B8H, 0x00310007U);

        WR1_PROG(REG_00A4H, 0x06060013U);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);
        WR1_PROG(REG_0040H, 0x00000d00U);

        WR1_PROG(REG_00B4H, 0x003f0031U);
        WR1_PROG(REG_00B8H, 0x00380000U);

        WR1_PROG(REG_00A4H, 0x0606000aU);
        WR1_PROG(REG_00A0H, 0x20010001U);
        WAIT_STS(REG_00A8H, 0, 1);
        WR1_PROG(REG_00ACH, 0x00000001U);

        WR1_PROG(REG_0040H, 0x00210000U);

        r_rsip_func100(bswap_32big(0x624b4131U),
                       bswap_32big(0x72880072U),
                       bswap_32big(0xc642c622U),
                       bswap_32big(0xdc6b83fcU));
        WR1_PROG(REG_0040H, 0x00400000U);

        if (CHCK_STS(REG_0040H, 22, 1))
        {
            WR1_PROG(REG_0094H, 0x00000800U);

            r_rsip_func101(bswap_32big(0x911e92baU),
                           bswap_32big(0x20b55e5fU),
                           bswap_32big(0x91871055U),
                           bswap_32big(0x26ce9526U));
        }
        else
        {
            r_rsip_func100(bswap_32big(0x85f8d3e1U),
                           bswap_32big(0xb43f0b56U),
                           bswap_32big(0x94d7cde8U),
                           bswap_32big(0x597eb6bfU));
            WR1_PROG(REG_00B4H, 0x003f0031U);
            WR1_PROG(REG_00B8H, 0x00380007U);

            WR1_PROG(REG_00A4H, 0x06060002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B0H, 0x0000941cU);
            WR1_PROG(REG_0000H, 0x00c0002dU);
            WAIT_STS(REG_0004H, 30, 0);
            WR1_PROG(REG_0040H, 0x00001800U);
            WR1_PROG(REG_0014H, 0x000000a5U);
            WAIT_STS(REG_0014H, 31, 1);
            WR1_PROG(REG_002CH, bswap_32big(0x00000002U));

            WR1_PROG(REG_00B4H, 0x001c0007U);
            WR1_PROG(REG_00B8H, 0x00150000U);

            WR1_PROG(REG_00A4H, 0x0606000aU);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x00150038U);
            WR1_PROG(REG_00B8H, 0x001c0007U);

            WR1_PROG(REG_00A4H, 0x06060000U);
            WR1_PROG(REG_0008H, 0x00020000U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);
            WR1_PROG(REG_0040H, 0x00000d00U);

            WR1_PROG(REG_00B4H, 0x001c0023U);
            WR1_PROG(REG_00B8H, 0x00380007U);

            WR1_PROG(REG_00A4H, 0x06060002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_00B4H, 0x001c002aU);
            WR1_PROG(REG_00B8H, 0x003f0007U);

            WR1_PROG(REG_00A4H, 0x06060002U);
            WR1_PROG(REG_00A0H, 0x20010001U);
            WAIT_STS(REG_00A8H, 0, 1);
            WR1_PROG(REG_00ACH, 0x00000001U);

            WR1_PROG(REG_0094H, 0x0000b400U);
            WR1_PROG(REG_0094H, 0xfcb146bdU);

            r_rsip_func101(bswap_32big(0x26d5d05dU),
                           bswap_32big(0x296fbaafU),
                           bswap_32big(0x0c175b24U),
                           bswap_32big(0x10f26f0dU));
        }
    }

    r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_WAIT1_DONE;

    return RSIP_RET_PASS;
}

void r_rsip_func089_end (void)
{
    if ((RSIP_PKC_OPERATION_STATE_NOWAIT != r_rsip_func089_state) &&
        (RSIP_PKC_OPERATION_STATE_WAIT0_DONE != r_rsip_func089_state) &&
        (RSIP_PKC_OPERATION_STATE_WAIT1_DONE != r_rsip_func089_state))
    {
        return;
    }

    r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_INIT;

    WR1_PROG(REG_0094H, 0x38008800U);
    WR1_PROG(REG_0094H, 0xfcb146bdU);
    WR1_PROG(REG_009CH, 0x00000080U);
    WR1_PROG(REG_0040H, 0x00A70000U);

    WR1_PROG(REG_0094H, 0x000034e6U);

    WR1_PROG(REG_0094H, 0x00007c07U);
    WR1_PROG(REG_0040H, 0x00602000U);
}

void r_rsip_func089_reset (void)
{
    r_rsip_func089_state = RSIP_PKC_OPERATION_STATE_INIT;
}
