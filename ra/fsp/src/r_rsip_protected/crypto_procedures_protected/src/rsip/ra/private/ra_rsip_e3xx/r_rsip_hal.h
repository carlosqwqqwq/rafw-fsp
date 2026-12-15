/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_RSIP_HAL_H
#define R_RSIP_HAL_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_err.h"
#include "r_rsip.h"
#include "r_rsip_cfg.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
 #if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
typedef enum e_rsip_chain_mode
{
    RSIP_CHAIN_MODE_NONE      = 0,
    RSIP_CHAIN_MODE_WRITE     = 1,
    RSIP_CHAIN_MODE_WRITEREAD = 2,
} rsip_chain_mode_t;
 #endif                                /* (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE) */
/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
 #if BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED
/*******************************************************************************************************************//**
 * Reseed the DRBG state retain register.
 *
 * @param[in,out] p_instance_ctrl Pointer to RSIP private control block.
 * @param[in]     trn_mode        TRN Mode.
 * @param[in]     trn             True random number seed value. byte order array. The size is depend on trn_mode.
 * - if TRN Mode is RSIP_TRN_MODE_256BIT, trn size is  32 bytes.
 * - if TRN Mode is RSIP_TRN_MODE_FULLENTROPY, trn size is 352 bytes.
 * - if TRN Mode is RSIP_TRN_MODE_VERIFY, do not care trn size.
 *
 * @retval RSIP_RET_PASS                         Normal termination.
 *
 * @retval RSIP_RET_RESOURCE_CONFLICT            A resource conflict occurred because a hardware resource required
 *                                               by the processing is in use by other processing.
 * @retval RSIP_RET_RETRY                        If trn_mode == MAC Verify for DRBG state and the Mac Verification fails.
 **********************************************************************************************************************/
rsip_ret_t r_rsip_drbg_reseed (rsip_instance_ctrl_t * const p_instance_ctrl, rsip_trn_mode_t const trn_mode, const uint8_t * const trn);

/*******************************************************************************************************************//**
 * Get the most recent TRN mode.
 *
 * @retval RSIP_TRN_MODE_256BIT                 trn size is  32 bytes.
 *
 * @retval RSIP_TRN_MODE_FULLENTROPY            trn size is 352 bytes.
 *
 * @retval RSIP_TRN_MODE_INVALID                No TRN input has occurred yet.
 **********************************************************************************************************************/
rsip_trn_mode_t r_rsip_drbg_trn_mode_get (void);

/*******************************************************************************************************************//**
 * Clear Verification Result. Path control0 signal is negated (Low).
 *
 * @retval RSIP_RET_PASS                         Normal termination.
 * @retval RSIP_RET_RESOURCE_CONFLICT            A resource conflict occurred because a hardware resource required
 *                                               by the processing is in use by other processing.
 **********************************************************************************************************************/
rsip_ret_t r_rsip_clear_verification_result (void);

 #endif                                /* BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED */

 #if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
void r_rsip_chain_wait_transfer_end(void);
 #else
static inline void r_rsip_chain_wait_transfer_end(void) { /* do-nothing */ }
 #endif

typedef void (* rsip_chain_callback_t)(void);

 #if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
fsp_err_t r_rsip_read_configure (volatile uint32_t * src, uint32_t * dest, uint16_t const word_num);
fsp_err_t r_rsip_write_configure(const uint32_t * src, volatile uint32_t * dest, uint16_t const word_num);
fsp_err_t r_rsip_read_start (void);
fsp_err_t r_rsip_write_start(void);
void r_rsip_read_wait  (void);
void r_rsip_write_wait (void);

void r_rsip_chain_set_callback(rsip_chain_callback_t p_callback);
fsp_err_t r_rsip_chain_start(rsip_chain_mode_t mode, const uint32_t * src, volatile uint32_t * reg, uint32_t * dest, uint64_t total_words, uint16_t chunk_words);
bool r_rsip_chain_check_transfer_end(void);
 #else
static inline bool      r_rsip_chain_check_transfer_end(void) { return true; }
 #endif                                /* (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE) */

#endif                                 /* R_RSIP_HAL_H */
