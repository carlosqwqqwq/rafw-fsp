/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef HW_SCE_SUB_FUNC_HEADER_FILE
#define HW_SCE_SUB_FUNC_HEADER_FILE

/**********************************************************************************************************************
 * include
 **********************************************************************************************************************/
#include "r_sce_if.h"

/**********************************************************************************************************************
 * Macro
 **********************************************************************************************************************/
#if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
 #define SCE_CHAIN_CHECK_TRANSFER_END()                   \
    do {                                                  \
        if (!(sce_chain_check_transfer_end())) {          \
            return FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT; \
        }                                                 \
    } while (0)
#else
 #define SCE_CHAIN_CHECK_TRANSFER_END()             { /* do-nothing */ }
#endif

/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/

/* Non-blocking variants. */
void hw_sce_func_sub_writereadby4words_nonblocking            (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail_func);

void hw_sce_func_sub_writeby4words_nonblocking                (const uint32_t InData_Text[], const uint32_t MAX_CNT, sce_chain_callback_t tail_func);
void hw_sce_func_sub_writeby16words_nonblocking               (const uint32_t InData_Text[], const uint64_t MAX_CNT, sce_chain_callback_t tail_func);

/* Blocking variants – call the non-blocking function then sce_chain_wait_transfer_end(). */
void hw_sce_func_sub_writereadby4words_blocking               (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT);

void hw_sce_func_sub_writeby1words_blocking                   (const uint32_t InData_Text[], const uint32_t MAX_CNT);
void hw_sce_func_sub_writeby4words_blocking                   (const uint32_t InData_Text[], const uint32_t MAX_CNT);
void hw_sce_func_sub_writeby8words_withremainder_blocking     (const uint32_t InData_Text[], const uint64_t MAX_CNT);
void hw_sce_func_sub_writeby16words_withremainder_blocking    (const uint32_t InData_Text[], const uint64_t MAX_CNT);

#endif                                 /* HW_SCE_SUB_FUNC_HEADER_FILE */
