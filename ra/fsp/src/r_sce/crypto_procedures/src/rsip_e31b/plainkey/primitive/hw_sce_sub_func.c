/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hw_sce_ra_private.h"
#include "hw_sce_sub_func.h"
#include "SCE_ProcCommon.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
/* CPU fallback: for small transfers, CPU polling is faster than DMA/DTC setup. */
static uint16_t s_cpu_fallback_threshold = 32U;  /* 32 words = 128 bytes */
static bool sce_chain_is_not_cpu_fallback(const uint64_t cnt) { return (cnt > (uint64_t)s_cpu_fallback_threshold); }
 #endif

/***********************************************************************************************************************
 * Non-blocking variants
 **********************************************************************************************************************/
void hw_sce_func_sub_writereadby4words_nonblocking (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail)
{
    if(0 == MAX_CNT)
    {
        if (tail) { tail(); }
        return;
    }
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback((const uint64_t)MAX_CNT))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITEREAD, InData_Text, &(SCE->REG_2CH), OutData_Text, MAX_CNT, 4);
        return;
    }
 #endif //(SCE_CFG_DMA_ENABLE)
    WAIT_STS(REG_14H, 31, 1);
    WR4_ADDR(REG_2CH, &InData_Text[0]);
    for (uint32_t iLoop = 4U; iLoop < MAX_CNT; )
    {
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_Text[iLoop]);
        WAIT_STS(REG_08H, 30, 1);
        RD4_ADDR(REG_2CH, &OutData_Text[iLoop - 4]);
        iLoop = iLoop + 4U;
    }
    WAIT_STS(REG_08H, 30, 1);
    RD4_ADDR(REG_2CH, &OutData_Text[MAX_CNT - 4]);

    if (tail) { tail(); }
}

static void hw_sce_func_sub_writeby1words_nonblocking (const uint32_t InData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail)
{
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback((const uint64_t)MAX_CNT))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITE, InData_Text, &(SCE->REG_2CH), NULL, MAX_CNT, 1);
        return;
    }
 #endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; iLoop++)
    {
        WAIT_STS(REG_14H, 31, 1);
        WR1_PROG(REG_2CH, InData_Text[iLoop]);
    }

    if (tail) { tail(); }
}

static void hw_sce_func_sub_writeby1words_nowait_nonblocking (const uint32_t InData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail)
{
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback((const uint64_t)MAX_CNT))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITE, InData_Text, &(SCE->REG_2CH), NULL, MAX_CNT, 1);
        return;
    }
 #endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; iLoop++)
    {
        WR1_PROG(REG_2CH, InData_Text[iLoop]);
    }

    if (tail) { tail(); }
}

void hw_sce_func_sub_writeby4words_nonblocking (const uint32_t InData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail)
{
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback((const uint64_t)MAX_CNT))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITE, InData_Text, &(SCE->REG_2CH), NULL, MAX_CNT, 4);
        return;
    }
 #endif
    for (uint32_t iLoop = 0U; iLoop < MAX_CNT; )
    {
        WAIT_STS(REG_14H, 31, 1);
        WR4_ADDR(REG_2CH, &InData_Text[iLoop]);
        iLoop = iLoop + 4U;
    }

    if (tail) { tail(); }
}

static void hw_sce_func_sub_writeby8words_nonblocking (const uint32_t InData_Text[], const uint64_t MAX_CNT, sce_chain_callback_t tail)
{
    uint64_t cnt = MAX_CNT & 0xfffffffffffffff8ULL;
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback(cnt))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITE, InData_Text, &(SCE->REG_2CH), NULL, cnt, 8);
        return;
    }
 #endif
    for (uint64_t iLoop = 0U; iLoop < cnt; )
    {
        WAIT_STS(REG_14H, 31, 1);
        WR8_ADDR(REG_2CH, &InData_Text[iLoop]);
        iLoop = iLoop + 8U;
    }

    if (tail) { tail(); }
}

void hw_sce_func_sub_writeby16words_nonblocking (const uint32_t InData_Text[], const uint64_t MAX_CNT, sce_chain_callback_t tail)
{
    uint64_t cnt = MAX_CNT & 0xfffffffffffffff0ULL;
 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    if (sce_chain_is_not_cpu_fallback(cnt))
    {
        sce_chain_set_callback(tail);
        sce_chain_start(SCE_CHAIN_MODE_WRITE, InData_Text, &(SCE->REG_2CH), NULL, cnt, 16);
        return;
    }
 #endif
    for (uint64_t iLoop = 0U; iLoop < cnt; )
    {
        WAIT_STS(REG_14H, 31, 1);
        WR16_ADDR(REG_2CH, &InData_Text[iLoop]);
        iLoop = iLoop + 16U;
    }

    if (tail) { tail(); }
}

/***********************************************************************************************************************
 * Blocking variants
 **********************************************************************************************************************/

void hw_sce_func_sub_writereadby4words_blocking (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
    hw_sce_func_sub_writereadby4words_nonblocking(InData_Text, OutData_Text, MAX_CNT, NULL);
    sce_chain_wait_transfer_end();
}

void hw_sce_func_sub_writeby1words_blocking (const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    hw_sce_func_sub_writeby1words_nonblocking(InData_Text, MAX_CNT, NULL);
    sce_chain_wait_transfer_end();
}

void hw_sce_func_sub_writeby4words_blocking (const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    hw_sce_func_sub_writeby4words_nonblocking(InData_Text, MAX_CNT, NULL);
    sce_chain_wait_transfer_end();
}

void hw_sce_func_sub_writeby8words_withremainder_blocking (const uint32_t InData_Text[], const uint64_t MAX_CNT)
{
    uint32_t rem = (uint32_t)(MAX_CNT & 0x0000000000000007ULL);
    uint64_t idx =            MAX_CNT & 0xfffffffffffffff8ULL;

    hw_sce_func_sub_writeby8words_nonblocking(InData_Text, MAX_CNT, NULL);
    sce_chain_wait_transfer_end();
    WAIT_STS(REG_14H, 31, 1);
    hw_sce_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, NULL);
    sce_chain_wait_transfer_end();
}

void hw_sce_func_sub_writeby16words_withremainder_blocking (const uint32_t InData_Text[], const uint64_t MAX_CNT)
{
    uint32_t rem = (uint32_t)(MAX_CNT & 0x000000000000000fULL);
    uint64_t idx =            MAX_CNT & 0xfffffffffffffff0ULL;

    hw_sce_func_sub_writeby16words_nonblocking(InData_Text, MAX_CNT, NULL);
    sce_chain_wait_transfer_end();
    WAIT_STS(REG_14H, 31, 1);
    hw_sce_func_sub_writeby1words_nowait_nonblocking(&InData_Text[idx], rem, NULL);
    sce_chain_wait_transfer_end();
}
