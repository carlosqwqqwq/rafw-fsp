/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_RSIP_SUB_FUNC_HEADER_FILE
#define R_RSIP_SUB_FUNC_HEADER_FILE

/**********************************************************************************************************************
 * include
 **********************************************************************************************************************/
#include "r_rsip_hal.h"

/**********************************************************************************************************************
 * Macro
 **********************************************************************************************************************/
/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/

/* Non-blocking variants – start DMA/DTC and return immediately. */
void r_rsip_func_sub_writereadby4words_nonblocking            (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT, rsip_chain_callback_t tail);

void r_rsip_func_sub_writeby1words_nonblocking                (const uint32_t InData_Text[], const uint32_t MAX_CNT, rsip_chain_callback_t tail);
void r_rsip_func_sub_writeby1words_nowait_nonblocking         (const uint32_t InData_Text[], const uint32_t MAX_CNT, rsip_chain_callback_t tail);
void r_rsip_func_sub_writeby4words_nonblocking                (const uint32_t InData_Text[], const uint32_t MAX_CNT, rsip_chain_callback_t tail);

void r_rsip_func_sub_writeby8words_nonblocking                (const uint32_t InData_Text[], const uint64_t MAX_CNT, rsip_chain_callback_t tail);
void r_rsip_func_sub_writeby8words_withremainder_nonblocking  (const uint32_t InData_Text[], const uint64_t MAX_CNT, rsip_chain_callback_t tail);
void r_rsip_func_sub_writeby16words_nonblocking               (const uint32_t InData_Text[], const uint64_t MAX_CNT, rsip_chain_callback_t tail);
void r_rsip_func_sub_writeby16words_withremainder_nonblocking (const uint32_t InData_Text[], const uint64_t MAX_CNT, rsip_chain_callback_t tail);

/* Blocking variants – call the non-blocking function then r_rsip_chain_wait_transfer_end(). */
void r_rsip_func_sub_writereadby4words_blocking            (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT);
void r_rsip_func_sub_writeby1words_blocking                (const uint32_t InData_Text[], const uint32_t MAX_CNT);
void r_rsip_func_sub_writeby4words_blocking                (const uint32_t InData_Text[], const uint32_t MAX_CNT);
void r_rsip_func_sub_writeby8words_withremainder_blocking  (const uint32_t InData_Text[], const uint64_t MAX_CNT);
void r_rsip_func_sub_writeby16words_withremainder_blocking (const uint32_t InData_Text[], const uint64_t MAX_CNT);

#endif                                 /* R_RSIP_SUB_FUNC_HEADER_FILE */
