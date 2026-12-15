/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#ifndef R_NVMC_W_H
#define R_NVMC_W_H

#include "r_flash_api.h"
#include "r_nvmc_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/*******************************************************************************************************************//**
 * @ingroup HAL_Library
 * @addtogroup NVMC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Possible Flash operation states */
typedef enum e_nvmc_w_bgo_operation
{
    NVMC_W_OPERATION_NON_BGO,
    NVMC_W_OPERATION_BGO_WRITE_WORD,
    NVMC_W_OPERATION_BGO_ERASE_WORD,
    NVMC_W_OPERATION_BGO_ERASE_SECTOR,
    NVMC_W_OPERATION_BGO_ERASE_CHIP,
} nvmc_w_bgo_operation_t;

/** NVMC_W mode of operation*/
typedef enum e_nvmc_w_mode
{
    NVMC_W_MODE_POWER_DOWN   = NVMC_NVMC_CTRL_REG_NVM_MODE_PWRD, // PWRD : NVMC_W powerdown
    NVMC_W_MODE_STANDBY_READ = NVMC_NVMC_CTRL_REG_NVM_MODE_STBY, // STBY : NVMC_W standby
    NVMC_W_MODE_PROGRAM      = NVMC_NVMC_CTRL_REG_NVM_MODE_PROG, // PROG : NVMC_W program mode
    NVMC_W_MODE_ERASE_WORD   = NVMC_NVMC_CTRL_REG_NVM_MODE_WERS, // WERS : NVMC_W word erase mode
    NVMC_W_MODE_ERASE_SECTOR = NVMC_NVMC_CTRL_REG_NVM_MODE_SERS, // SERS : NVMC_W sector erase mode
    NVMC_W_MODE_ERASE_CHIP   = NVMC_NVMC_CTRL_REG_NVM_MODE_CERS, // CERS : NVMC_W chip erase mode
} nvmc_w_mode_t;

/** Callback event data. */
typedef struct st_nvmc_w_cb_event_data
{
    uint32_t bus_error : 1;            ///< NVMC_STAT_REG: NVM AHB bus error status
    uint32_t ecc_ue    : 1;            ///< NVMC_STAT_REG: ECC UE unrecoverable error
    uint32_t ecc_ec    : 1;            ///< NVMC_STAT_REG: ECC EC error correction
    uint32_t ecc_e1    : 1;            ///< NVMC_STAT_REG: ECC E1 error correction
    uint32_t addr_reg  : 18;           ///< Address Register
} nvmc_w_cb_event_data_t;

/** Extended configuration. */
typedef struct st_nvmc_w_extended_cfg
{
    bool ecc_irq_enable;               // True if ECC events are enabled
    bool ecc_bypass_enable;            // True if ECC bypass is enabled
    bool rwpem_enable;                 // True if RWPEM is enabled
    bool dma_enable;                   // True if DMA is enabled
    bool bus_error_enable;             // True if Bus Error is enabled
} nvmc_w_extended_cfg_t;

/** Flash instance control block. DO NOT INITIALIZE. Initialization occurs when R_NVMC_W_Open() is called. */
typedef struct st_nvmc_w_instance_ctrl
{
    uint32_t               opened;                     // To check whether api has been opened or not.
    flash_cfg_t const    * p_cfg;                      // Pointer to the flash configuration block.
    uint32_t               timeout_init_ready_iter;    // Timeout (iterations) for initial configuration, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_power_down_iter;    // Timeout (iterations) for power down, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_enter_pe_mode_iter; // Timeout (iterations) for entering P/E mode (tPGS), used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_exit_pe_mode_iter;  // Timeout (iterations) for exiting P/E mode (tPGH), used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_write_word_iter;    // Timeout (iterations) for writing a flash word, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_erase_word_iter;    // Timeout (iterations) for erasing a flash word, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_erase_sector_iter;  // Timeout (iterations) for erasing a flash sector, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               timeout_erase_chip_iter;    // Timeout (iterations) for erasing a flash chip, used in NVMC_REGISTER_WAIT_TIMEOUT
    uint32_t               source_start_address;       // Source/Start address of in progress operation
    uint32_t               dest_end_address;           // Destination/End address of in progress operation
    uint32_t               operations_remaining;       // Number of operations remaining
    nvmc_w_bgo_operation_t current_operation;          // Type of BGO operation in progress.
    void                 (* p_callback)(flash_callback_args_t * p_args);
    flash_callback_args_t * p_callback_memory;
    void                 * p_context;
} nvmc_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const flash_api_t g_flash_on_nvmc_w;

/** @endcond */

fsp_err_t R_NVMC_W_Open(flash_ctrl_t * const p_api_ctrl, flash_cfg_t const * const p_cfg);
fsp_err_t R_NVMC_W_Write(flash_ctrl_t * const p_api_ctrl,
                         uint32_t const       src_address,
                         uint32_t             flash_address,
                         uint32_t const       num_bytes);
fsp_err_t R_NVMC_W_Erase(flash_ctrl_t * const p_api_ctrl, uint32_t const address, uint32_t const num_blocks);
fsp_err_t R_NVMC_W_BlankCheck(flash_ctrl_t * const p_api_ctrl,
                              uint32_t const       address,
                              uint32_t             num_bytes,
                              flash_result_t     * blank_check_result);
fsp_err_t R_NVMC_W_Close(flash_ctrl_t * const p_api_ctrl);
fsp_err_t R_NVMC_W_StatusGet(flash_ctrl_t * const p_api_ctrl, flash_status_t * const p_status);
fsp_err_t R_NVMC_W_AccessWindowSet(flash_ctrl_t * const p_api_ctrl, uint32_t const start_addr, uint32_t const end_addr);
fsp_err_t R_NVMC_W_AccessWindowClear(flash_ctrl_t * const p_api_ctrl);
fsp_err_t R_NVMC_W_IdCodeSet(flash_ctrl_t * const p_api_ctrl, uint8_t const * const p_id_code,
                             flash_id_code_mode_t mode);
fsp_err_t R_NVMC_W_Reset(flash_ctrl_t * const p_api_ctrl);
fsp_err_t R_NVMC_W_StartUpAreaSelect(flash_ctrl_t * const      p_api_ctrl,
                                     flash_startup_area_swap_t swap_type,
                                     bool                      is_temporary);
fsp_err_t R_NVMC_W_CallbackSet(flash_ctrl_t * const          p_api_ctrl,
                               void (                      * p_callback)(flash_callback_args_t *),
                               void * const                  p_context,
                               flash_callback_args_t * const p_callback_memory);
fsp_err_t R_NVMC_W_AntiRollbackCounterIncrement(flash_ctrl_t * const p_api_ctrl, flash_arc_t counter);
fsp_err_t R_NVMC_W_AntiRollbackCounterRefresh(flash_ctrl_t * const p_api_ctrl, flash_arc_t counter);
fsp_err_t R_NVMC_W_AntiRollbackCounterRead(flash_ctrl_t * const p_api_ctrl,
                                           flash_arc_t          counter,
                                           uint32_t * const     p_count);
fsp_err_t R_NVMC_W_UserLockableAreaWrite(flash_ctrl_t * const p_api_ctrl,
                                         uint32_t const       src_address,
                                         uint32_t             flash_address,
                                         uint32_t const       num_bytes);
fsp_err_t R_NVMC_W_BankSwap(flash_ctrl_t * const p_api_ctrl);
fsp_err_t R_NVMC_W_UpdateFlashClockFreq(flash_ctrl_t * const p_api_ctrl);
fsp_err_t R_NVMC_W_InfoGet(flash_ctrl_t * const p_api_ctrl, flash_info_t * const p_info);
fsp_err_t R_NVMC_W_ExitPEMode(flash_ctrl_t * const p_api_ctrl);

/*******************************************************************************************************************//**
 * @} (end addtogroup NVMC_W)
 **********************************************************************************************************************/

/* This will generate a build error if this file is included and the target MCU used is NOT one of the following. */
#if !BSP_FEATURE_FLASH_NVMC_W_VERSION
 #error "R_NVMC_W is not a supported module for this board type."
#endif

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
