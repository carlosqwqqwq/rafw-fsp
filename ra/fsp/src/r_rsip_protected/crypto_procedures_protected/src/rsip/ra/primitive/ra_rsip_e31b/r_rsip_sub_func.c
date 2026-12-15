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
#include "r_rsip_sub_func.h"
#include "r_rsip_hal.h"

/***********************************************************************************************************************
 * Private variables / helpers
 **********************************************************************************************************************/
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)

/* CPU fallback: for small transfers, CPU polling is faster than DMA/DTC setup. */
static uint16_t s_cpu_fallback_threshold = 32U; /* 32 words = 128 bytes */
static bool r_rsip_chain_is_not_cpu_fallback (const uint64_t cnt) {
    return cnt > (uint64_t) s_cpu_fallback_threshold;
}

#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_func_sub_writereadby4words_nonblocking (const uint32_t        InData_Text[],
                                                    uint32_t              OutData_Text[],
                                                    const uint32_t        MAX_CNT,
                                                    rsip_chain_callback_t tail)
{
    if (0 == MAX_CNT)
    {
        if (tail)
        {
            tail();
        }

        return;
    }

#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback((const uint64_t) MAX_CNT))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITEREAD, InData_Text, &REG_002CH, OutData_Text, MAX_CNT, 4);

        return;
    }
#endif
    WAIT_STS(REG_0014H, 31, 1);
    WR4_ADDR(REG_002CH, &InData_Text[0]);
    for (uint32_t iLoop = 4U; iLoop < MAX_CNT; )
    {
        WAIT_STS(REG_0014H, 31, 1);
        WR4_ADDR(REG_002CH, &InData_Text[iLoop]);
        WAIT_STS(REG_0008H, 30, 1);
        RD4_ADDR(REG_002CH, &OutData_Text[iLoop - 4]);
        iLoop = iLoop + 4U;
    }

    WAIT_STS(REG_0008H, 30, 1);
    RD4_ADDR(REG_002CH, &OutData_Text[MAX_CNT - 4]);

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby1words_nonblocking (const uint32_t        InData_Text[],
                                                const uint32_t        MAX_CNT,
                                                rsip_chain_callback_t tail)
{
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback((const uint64_t) MAX_CNT))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITE, InData_Text, &REG_002CH, NULL, MAX_CNT, 1);

        return;
    }
#endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; iLoop++)
    {
        WAIT_STS(REG_0014H, 31, 1);
        WR1_PROG(REG_002CH, InData_Text[iLoop]);
    }

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby1words_nowait_nonblocking (const uint32_t        InData_Text[],
                                                       const uint32_t        MAX_CNT,
                                                       rsip_chain_callback_t tail)
{
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback((const uint64_t) MAX_CNT))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITE, InData_Text, &REG_002CH, NULL, MAX_CNT, 1);

        return;
    }
#endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; iLoop++)
    {
        WR1_PROG(REG_002CH, InData_Text[iLoop]);
    }

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby4words_nonblocking (const uint32_t        InData_Text[],
                                                const uint32_t        MAX_CNT,
                                                rsip_chain_callback_t tail)
{
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback((const uint64_t) MAX_CNT))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITE, InData_Text, &REG_002CH, NULL, MAX_CNT, 4);

        return;
    }
#endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; )
    {
        WAIT_STS(REG_0014H, 31, 1);
        WR4_ADDR(REG_002CH, &InData_Text[iLoop]);
        iLoop = iLoop + 4U;
    }

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby8words_nonblocking (const uint32_t        InData_Text[],
                                                const uint64_t        MAX_CNT,
                                                rsip_chain_callback_t tail)
{
    uint64_t total = MAX_CNT & 0xfffffffffffffff8U;
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback(total))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITE, InData_Text, &REG_002CH, NULL, total, 8);

        return;
    }
#endif
    for (uint64_t iLoop = 0U; iLoop < total; )
    {
        WAIT_STS(REG_0014H, 31, 1);
        WR8_ADDR(REG_002CH, &InData_Text[iLoop]);
        iLoop = iLoop + 8U;
    }

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby8words_withremainder_nonblocking (const uint32_t        InData_Text[],
                                                              const uint64_t        MAX_CNT,
                                                              rsip_chain_callback_t tail)
{
    uint32_t rem = (uint32_t) (MAX_CNT & 0x0000000000000007ULL);
    uint64_t idx = MAX_CNT & 0xfffffffffffffff8ULL;

    r_rsip_func_sub_writeby8words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
    WAIT_STS(REG_0014H, 31, 1);
    r_rsip_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, tail);
}

void r_rsip_func_sub_writeby16words_nonblocking (const uint32_t        InData_Text[],
                                                 const uint64_t        MAX_CNT,
                                                 rsip_chain_callback_t tail)
{
    uint64_t total = MAX_CNT & 0xfffffffffffffff0U;
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
    if (r_rsip_chain_is_not_cpu_fallback(total))
    {
        r_rsip_chain_set_callback(tail);
        r_rsip_chain_start(RSIP_CHAIN_MODE_WRITE, InData_Text, &REG_002CH, NULL, total, 16);

        return;
    }
#endif
    for (uint64_t iLoop = 0U; iLoop < total; )
    {
        WAIT_STS(REG_0014H, 31, 1);
        WR16_ADDR(REG_002CH, &InData_Text[iLoop]);
        iLoop = iLoop + 16U;
    }

    if (tail)
    {
        tail();
    }
}

void r_rsip_func_sub_writeby16words_withremainder_nonblocking (const uint32_t        InData_Text[],
                                                               const uint64_t        MAX_CNT,
                                                               rsip_chain_callback_t tail)
{
    uint32_t rem = (uint32_t) (MAX_CNT & 0x000000000000000fULL);
    uint64_t idx = MAX_CNT & 0xfffffffffffffff0ULL;

    r_rsip_func_sub_writeby16words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
    WAIT_STS(REG_0014H, 31, 1);
    r_rsip_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, tail);
}

/***********************************************************************************************************************
 * Blocking variants
 **********************************************************************************************************************/

void r_rsip_func_sub_writereadby4words_blocking (const uint32_t InData_Text[],
                                                 uint32_t       OutData_Text[],
                                                 const uint32_t MAX_CNT)
{
    r_rsip_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
}

void r_rsip_func_sub_writeby1words_blocking (const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    r_rsip_func_sub_writeby1words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
}

void r_rsip_func_sub_writeby4words_blocking (const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    r_rsip_func_sub_writeby4words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
}

void r_rsip_func_sub_writeby8words_withremainder_blocking (const uint32_t InData_Text[], const uint64_t MAX_CNT)
{
    uint32_t rem = (uint32_t) (MAX_CNT & 0x0000000000000007ULL);
    uint64_t idx = MAX_CNT & 0xfffffffffffffff8ULL;

    r_rsip_func_sub_writeby8words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
    WAIT_STS(REG_0014H, 31, 1);
    r_rsip_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, NULL);
    r_rsip_chain_wait_transfer_end();
}

void r_rsip_func_sub_writeby16words_withremainder_blocking (const uint32_t InData_Text[], const uint64_t MAX_CNT)
{
    uint32_t rem = (uint32_t) (MAX_CNT & 0x000000000000000fULL);
    uint64_t idx = MAX_CNT & 0xfffffffffffffff0ULL;

    r_rsip_func_sub_writeby16words_nonblocking(InData_Text, MAX_CNT, NULL);
    r_rsip_chain_wait_transfer_end();
    WAIT_STS(REG_0014H, 31, 1);
    r_rsip_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, NULL);
    r_rsip_chain_wait_transfer_end();
}
