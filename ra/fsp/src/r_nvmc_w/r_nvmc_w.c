/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_nvmc_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "OPEN" in ASCII, used to avoid multiple open. */
#define NVMC_W_OPEN                                 (0x4f50454eULL)

#define NVMC_W_HZ_IN_MHZ                            (1000000U)

#define NVMC_W_S_CODE_START_ADDRESS                 (BSP_FEATURE_FLASH_NVMC_W_S_CODE_START)
#define NVMC_W_NS_CODE_START_ADDRESS                (BSP_FEATURE_FLASH_NVMC_W_NS_CODE_START)
#define NVMC_W_S_DATA_START_ADDRESS                 (BSP_FEATURE_FLASH_NVMC_W_S_DATA_START)
#define NVMC_W_NS_DATA_START_ADDRESS                (BSP_FEATURE_FLASH_NVMC_W_NS_DATA_START)

#define NVMC_W_DUMMY_HALF_WORD                      (0xFFFFFFFFULL)

#define NVMC_W_WORD_NUM                             (BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES / \
                                                     BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE)

#define NVMC_W_MAX_INIT_READY_TIME_US               (84 + 2) // 699 bits x 120ns + tRH
#define NVMC_W_MAX_WRITE_WORD_TIME_US               (13)
#define NVMC_W_MAX_ENTER_PE_MODE_TIME_US            (12)     // tPGS
#define NVMC_W_MAX_EXIT_PE_MODE_TIME_US             (4)      // mintRW + 1
#define NVMC_W_MAX_ENTER_POWER_DOWN_MODE_TIME_US    (115)    // mintDPDS + mintRW + mintPGS

#define NVMC_W_STAT_REG_ECC_MSK                     (NVMC_NVMC_STAT_REG_NVM_UE_Msk | \
                                                     NVMC_NVMC_STAT_REG_NVM_EC_Msk | \
                                                     NVMC_NVMC_STAT_REG_NVM_E1_Msk)
#define NVMC_W_STAT_REG_PE_MSK                      (NVMC_NVMC_STAT_REG_NVM_PROGRAM_ERASE_READY_Msk)
#define NVMC_W_STAT_REG_PE_ECC_MSK                  (NVMC_W_STAT_REG_ECC_MSK | \
                                                     NVMC_W_STAT_REG_PE_MSK)
#if defined(NVMC_NVMC_STAT_REG_NVM_BUS_ERROR_Msk)
 #define NVMC_W_STAT_REG_BUS_ERROR_MSK              (NVMC_NVMC_STAT_REG_NVM_BUS_ERROR_Msk)
#else
 #define NVMC_W_STAT_REG_BUS_ERROR_MSK              (NVMC_NVMC_STAT_REG_NVM_S1_BUS_ERROR_Msk | \
                                                     NVMC_NVMC_STAT_REG_NVM_S2_BUS_ERROR_Msk | \
                                                     NVMC_NVMC_STAT_REG_NVM_S3_BUS_ERROR_Msk)
#endif
#define NVMC_W_CLR_REG_PE_ECC_MSK                   (NVMC_W_STAT_REG_PE_ECC_MSK)

/*
 * The required timeout in usec.
 */

// FIXME - Removed timeout as a hotfix for ER1 / Timeout counts must be revisited
#define NVMC_W_REGISTER_WAIT_TIMEOUT(val, reg, timeout_iter, err) \
    (void) timeout_iter;                                          \
    while (val != reg)                                            \
    {                                                             \
        /* \
         * R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS); \
         * if (0 == timeout_iter) \
         * { \
         *  return err; \
         * } \
         * timeout_iter--; \
         */ \
    }

/******************************************************************************
 * Typedef definitions
 ******************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * nvmc_w_prv_ns_callback)(flash_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile nvmc_w_prv_ns_callback)(flash_callback_args_t * p_args);
#endif

/******************************************************************************
 * Exported global variables
 ******************************************************************************/

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_setup(nvmc_w_instance_ctrl_t * p_ctrl);

static void r_nvmc_w_irq_enable(nvmc_w_instance_ctrl_t * const p_ctrl);

static fsp_err_t r_nvmc_w_enter_mode(uint32_t timeout, nvmc_w_mode_t mode);

static fsp_err_t r_nvmc_w_wait_pe_for_ready(uint32_t timeout);

static fsp_err_t r_nvmc_w_write(nvmc_w_instance_ctrl_t * const p_ctrl,
                                uint32_t const                 src_start_address,
                                uint32_t                       dest_start_address,
                                uint32_t                       num_bytes);

static fsp_err_t r_nvmc_w_erase_words(nvmc_w_instance_ctrl_t * const p_ctrl,
                                      uint32_t                       dest_start_address,
                                      uint32_t                       num_words);

static fsp_err_t r_nvmc_w_erase_chip(nvmc_w_instance_ctrl_t * const p_ctrl);

static fsp_err_t r_nvmc_w_erase_sector(nvmc_w_instance_ctrl_t * const p_ctrl, uint32_t address);

static fsp_err_t r_nvmc_w_reset(nvmc_w_instance_ctrl_t * const p_ctrl);

static fsp_err_t r_nvmc_w_blankcheck(nvmc_w_instance_ctrl_t * const p_ctrl,
                                     uint32_t                       start_address,
                                     uint32_t                       num_bytes,
                                     flash_result_t               * result);

static void r_nvmc_w_init_timeouts(nvmc_w_instance_ctrl_t * p_ctrl);

static void r_nvmc_w_call_callback(nvmc_w_instance_ctrl_t * const p_ctrl,
                                   flash_event_t const            event,
                                   uint32_t const                 stat_reg_val);

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

static fsp_err_t r_nvmc_w_common_parameter_checking(nvmc_w_instance_ctrl_t * const p_ctrl);

#endif

static fsp_err_t r_nvmc_w_address_parameter_checking(uint32_t flash_address, uint32_t const num_bytes);

static fsp_err_t r_nvmc_w_src_address_parameter_checking(uint32_t address, uint32_t const num_bytes);

static bool r_nvmc_w_range_overlaps_nvm(uint32_t address, uint32_t num_bytes);

static fsp_err_t r_nvmc_w_rwpem_checking(nvmc_w_instance_ctrl_t * p_ctrl, uint32_t operation_address);

/** NVMC_W_IRQ ISR is used for BGO (erase sector/chip) and ECC errors at read operations.
 */
void nvmc_w_isr(void);

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/
const flash_api_t g_flash_on_nvmc_w =
{
    .open                         = R_NVMC_W_Open,
    .close                        = R_NVMC_W_Close,
    .write                        = R_NVMC_W_Write,
    .erase                        = R_NVMC_W_Erase,
    .blankCheck                   = R_NVMC_W_BlankCheck,
    .statusGet                    = R_NVMC_W_StatusGet,
    .infoGet                      = R_NVMC_W_InfoGet,
    .accessWindowSet              = R_NVMC_W_AccessWindowSet,
    .accessWindowClear            = R_NVMC_W_AccessWindowClear,
    .idCodeSet                    = R_NVMC_W_IdCodeSet,
    .reset                        = R_NVMC_W_Reset,
    .startupAreaSelect            = R_NVMC_W_StartUpAreaSelect,
    .bankSwap                     = R_NVMC_W_BankSwap,
    .updateFlashClockFreq         = R_NVMC_W_UpdateFlashClockFreq,
    .callbackSet                  = R_NVMC_W_CallbackSet,
    .antiRollbackCounterIncrement = R_NVMC_W_AntiRollbackCounterIncrement,
    .antiRollbackCounterRefresh   = R_NVMC_W_AntiRollbackCounterRefresh,
    .antiRollbackCounterRead      = R_NVMC_W_AntiRollbackCounterRead,
    .userLockableAreaWrite        = R_NVMC_W_UserLockableAreaWrite,
};

/** Create a copy of the BGO user configuration in RAM. Therefore there is no need to access NVM during sector erase. */
static bool g_prv_data_flash_bgo_copy;

const flash_block_info_t g_nvm_macro_info =
{
    .block_section_st_addr  = 0,       // Relative address
    .block_section_end_addr = BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES - 1,
    .block_size             = BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE,
    .block_size_write       = BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE
};

static flash_regions_t g_nvm_region =
{
    .num_regions   = 1,
    .p_block_array = &g_nvm_macro_info
};

const flash_block_info_t g_flash_data_macro_info =
{
#if BSP_TZ_NONSECURE_BUILD
    .block_section_st_addr  = BSP_FEATURE_FLASH_NVMC_W_NS_DATA_START, // Absolute address
    .block_section_end_addr = BSP_FEATURE_FLASH_NVMC_W_NS_DATA_START + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES - 1,
#else
    .block_section_st_addr  = BSP_FEATURE_FLASH_NVMC_W_S_DATA_START,  // Absolute address
    .block_section_end_addr = BSP_FEATURE_FLASH_NVMC_W_S_DATA_START + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES - 1,
#endif
    .block_size       = BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE,
    .block_size_write = BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE
};

static flash_regions_t g_flash_data_region =
{
    .num_regions   = 1,
    .p_block_array = &g_flash_data_macro_info
};

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @addtogroup NVMC_W
 * @{
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize the NVMC peripheral. Implements @ref flash_api_t::open.
 *
 * The Open function initializes the NVM.
 *
 * Example:
 * @snippet r_nvmc_w_example.c R_NVMC_W_Open
 *
 * @retval     FSP_SUCCESS               Initialization was successful.
 * @retval     FSP_ERR_ASSERTION         NULL provided for p_ctrl, p_cfg, p_extend or p_callback if BGO is enabled.
 * @retval     FSP_ERR_IRQ_BSP_DISABLED  Caller is requesting BGO but the Flash interrupts are not enabled.
 * @retval     FSP_ERR_ALREADY_OPEN      NVMC_W Open() has already been called.
 * @retval     FSP_ERR_TIMEOUT           Failed to exit P/E mode or power-up and initialize NVMC.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_Open (flash_ctrl_t * const p_api_ctrl, flash_cfg_t const * const p_cfg)
{
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

    fsp_err_t err = FSP_SUCCESS;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE)

    /* If null pointers return error. */
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg->p_extend);

    /* If open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN != p_ctrl->opened), FSP_ERR_ALREADY_OPEN);
#endif
    p_ctrl->p_cfg             = p_cfg;
    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_context         = p_cfg->p_context;
    p_ctrl->p_callback_memory = NULL;
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_cfg->p_extend;

    if (p_cfg->data_flash_bgo || p_ext->ecc_irq_enable)
    {
#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE)

        /* Background operations in NVM context means non-blocking use of the driver for P/E mode. */
        FSP_ERROR_RETURN((p_cfg->irq >= IRQ_0_IRQn) && (p_cfg->irq <= IRQ_59_IRQn), FSP_ERR_IRQ_BSP_DISABLED);
        FSP_ASSERT(NULL != p_cfg->p_callback);
        FSP_ASSERT(NULL != p_cfg->p_context);

        /* If ECC IRQ is enabled then the ECC should not be bypassed (meaningless). */
        if (p_ext->ecc_irq_enable)
        {
            FSP_ASSERT(!p_ext->ecc_bypass_enable);
        }
#endif
        r_nvmc_w_irq_enable(p_ctrl);
    }
    else
    {
        NVMC->NVMC_IRQ_REG = 0;
    }

    p_ctrl->current_operation = NVMC_W_OPERATION_NON_BGO;
    g_prv_data_flash_bgo_copy = p_cfg->data_flash_bgo;

    /* Check FCLK, calculate timeout values, NVMC_W setup and enable. */
    err = r_nvmc_w_setup(p_ctrl);
    FSP_ERROR_RETURN((err == FSP_SUCCESS), err);

    return err;
}

/*******************************************************************************************************************//**
 * Write to the specified NVM memory area. Implements @ref flash_api_t::write.
 *
 * @note The number of bytes should be a multiple of word size (8 Bytes).
 *
 * @note The source address should not be in the range of the destination NVM addresses, when RwPEM is disabled.
 *
 * Example:
 * @snippet r_nvmc_w_example.c R_NVMC_W_Write
 *
 * @retval     FSP_SUCCESS               Operation successful. If BGO is enabled this means the operation was started
 *                                       successfully.
 * @retval     FSP_ERR_IN_USE            The Flash peripheral is busy with a prior on-going transaction.
 * @retval     FSP_ERR_NOT_OPEN          The Flash API is not Open.
 * @retval     FSP_ERR_TIMEOUT           Timed out waiting for operation to complete.
 * @retval     FSP_ERR_INVALID_SIZE      Number of bytes provided was not a multiple of the programming size or exceeded
 *                                       the maximum range.
 * @retval     FSP_ERR_INVALID_ADDRESS   Invalid address was input or address not on programming boundary.
 * @retval     FSP_ERR_INVALID_MODE      RwPEM is disabled but the P/E path needs to read NVM.
 * @retval     FSP_ERR_ASSERTION         NULL provided for p_ctrl.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_Write (flash_ctrl_t * const p_api_ctrl,
                          uint32_t const       src_address,
                          uint32_t             flash_address,
                          uint32_t const       num_bytes)
{
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t                err    = FSP_SUCCESS;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

    /* Verify the control block is not null, is opened and is not in P/E mode. */
    err = r_nvmc_w_common_parameter_checking(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Validate the flash destination independently of the parameter-checking configuration. */
    err = r_nvmc_w_address_parameter_checking(flash_address, num_bytes);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    err = r_nvmc_w_rwpem_checking(p_ctrl, (uint32_t) r_nvmc_w_write);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Verify the source range does not overlap NVM when RwPEM is disabled. */
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    if (false == p_ext->rwpem_enable)
    {
        err = r_nvmc_w_src_address_parameter_checking(src_address, num_bytes);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    /* Write the data */
    err = r_nvmc_w_write(p_ctrl, src_address, flash_address, num_bytes);

    /* Return status. */
    return err;
}

/*******************************************************************************************************************//**
 * Erase the specified NVM sector/words/chip. Implements @ref flash_api_t::erase.
 *
 * @note Three erase modes: Sector, Word and Chip erase. Word = 8 Bytes.
 *       Select erase mode by num_blocks value:
 *          - num_blocks = 0 => Erase sector mode - Erase the sector containing address.
 *          - 0 < num_blocks < UINT32_MAX => Erase word mode - Erase num_blocks consecutive words starting at address.
 *          - num_blocks = UINT32_MAX => Erase chip mode. Address is ignored, NVMC_W_S_DATA_START_ADDRESS is used to erase the chip.
 *
 * @note If DMA is enabled, word erase mode only enters NVM word erase mode and returns. The application's DMA
 *       transfer performs the erase writes and determines how many words are erased. Pass the number of words the
 *       DMA transfer will erase in num_blocks so that the address range is validated, and call
 *       R_NVMC_W_ExitPEMode when the transfer has completed.
 *
 * @note Sector erase, chip erase, and word erase without RwPEM block all NVM reads until the erase completes. During
 *       that time all code that can run must be located in RAM: the vector table, every interrupt handler, other
 *       threads and other bus masters. With BGO enabled, the call returns once the erase has started and completion is
 *       reported by the FLASH_EVENT_ERASE_COMPLETE callback, so the application can do other work in the meantime.
 *       Word erase with RwPEM can be used with or without BGO: without BGO the call blocks until the erase completes.
 *
 * Example:
 * @snippet r_nvmc_w_example.c R_NVMC_W_Erase
 *
 * @retval     FSP_SUCCESS               Successful erase. If BGO is enabled this means the operation was started
 *                                       successfully.
 * @retval     FSP_ERR_INVALID_BLOCKS    Invalid number of words specified
 * @retval     FSP_ERR_INVALID_ADDRESS   Invalid address specified
 * @retval     FSP_ERR_INVALID_SIZE      The words to erase exceed the NVM range
 * @retval     FSP_ERR_IN_USE            Other flash operation in progress, or API not initialized
 * @retval     FSP_ERR_ASSERTION         NULL provided for p_ctrl
 * @retval     FSP_ERR_NOT_OPEN          The Flash API is not Open.
 * @retval     FSP_ERR_TIMEOUT           Timed out waiting for operation to complete.
 * @retval     FSP_ERR_INVALID_MODE      The word erase or asynchronous erase path needs unsupported NVM reads.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_Erase (flash_ctrl_t * const p_api_ctrl, uint32_t const address, uint32_t const num_blocks)
{
    fsp_err_t                err    = FSP_SUCCESS;
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

    /* Verify the control block is not null and is opened. */
    err = r_nvmc_w_common_parameter_checking(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    bool const word_erase = (0U != num_blocks) && (UINT32_MAX != num_blocks);

    if (0U == num_blocks)
    {
        uint32_t sector_address = address & ~(BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE - 1);

        /* Sector erase mode. */
        err = r_nvmc_w_address_parameter_checking(sector_address, BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
    else if (word_erase)
    {
        /* Validate the number of words before converting it to bytes, so the byte count cannot wrap. */
        FSP_ERROR_RETURN(num_blocks <= NVMC_W_WORD_NUM, FSP_ERR_INVALID_BLOCKS);

        /* Word erase mode. */
        err = r_nvmc_w_address_parameter_checking(address, num_blocks * BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        err = r_nvmc_w_rwpem_checking(p_ctrl, (uint32_t) r_nvmc_w_erase_words);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
    else
    {
        /* Chip erase mode. */
    }

    if (!word_erase && p_ctrl->p_cfg->data_flash_bgo)
    {
        /* Sector/chip erase cannot serve reads, even with RwPEM enabled. */
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) R_NVMC_W_Erase, 1U), FSP_ERR_INVALID_MODE);
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) nvmc_w_isr, 1U), FSP_ERR_INVALID_MODE);
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) p_ctrl->p_cfg, sizeof(flash_cfg_t)),
                         FSP_ERR_INVALID_MODE);
    }

    if (word_erase)
    {
        err = r_nvmc_w_erase_words(p_ctrl, address, num_blocks);
    }
    else if (UINT32_MAX == num_blocks)
    {
        err = r_nvmc_w_erase_chip(p_ctrl);
    }
    else
    {
        err = r_nvmc_w_erase_sector(p_ctrl, address);
    }

    return err;
}

/*******************************************************************************************************************//**
 * Perform a blank check on the specified address area. Implements @ref flash_api_t::blankCheck.
 *
 * @note Blank check is not supported by HW, so it is implemented in SW.
 *
 * Example:
 * @snippet r_nvmc_w_example.c R_NVMC_W_BlankCheck
 *
 * @retval     FSP_SUCCESS                 Blankcheck operation completed with result in p_blank_check_result.
 * @retval     FSP_ERR_INVALID_ADDRESS     Invalid Flash address was input.
 * @retval     FSP_ERR_INVALID_SIZE        'num_bytes' was either too large or not aligned with the Flash boundary size or
 *                                         not a multiple of a word size in bytes.
 * @retval     FSP_ERR_ASSERTION           NULL provided for p_ctrl.
 * @retval     FSP_ERR_NOT_OPEN            Flash API has not yet been opened.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_BlankCheck (flash_ctrl_t * const p_api_ctrl,
                               uint32_t const       address,
                               uint32_t             num_bytes,
                               flash_result_t     * p_blank_check_result)
{
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t                err    = FSP_SUCCESS;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

    /* Verify the control block is not null, is opened and is not in P/E mode. */
    err = r_nvmc_w_common_parameter_checking(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    err = r_nvmc_w_address_parameter_checking(address, num_bytes);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Execute Blank Check operation */
    err = r_nvmc_w_blankcheck(p_ctrl, address, num_bytes, p_blank_check_result);

    return err;
}

/*******************************************************************************************************************//**
 * Query the NVMC for its status. Implements @ref flash_api_t::statusGet.
 *
 * Example:
 * @snippet r_nvmc_w_example.c R_NVMC_W_StatusGet
 *
 * @retval     FSP_SUCCESS        Flash successfully returned its status.
 * @retval     FSP_ERR_ASSERTION  NULL provided for p_ctrl and/or status
 * @retval     FSP_ERR_NOT_OPEN   Flash API has not yet been opened.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_StatusGet (flash_ctrl_t * const p_api_ctrl, flash_status_t * const p_status)
{
    fsp_err_t err = FSP_SUCCESS;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

    /* If null control block return error. */
    FSP_ASSERT(NULL != p_ctrl);

    /* If null status pointer return error. */
    FSP_ASSERT(NULL != p_status);

    /* If control block is not open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
#endif

    /* Return flash status */
    if ((NVMC_W_MODE_STANDBY_READ == NVMC->NVMC_CTRL_REG_b.NVM_MODE) &&
        (1 == NVMC->NVMC_STAT_REG_b.NVM_STANDBY_MODE))
    {
        *p_status = FLASH_STATUS_IDLE;
    }
    else
    {
        *p_status = FLASH_STATUS_BUSY;
    }

    return err;
}

/*******************************************************************************************************************//**
 * Set Access Window for FLASH device. Implements @ref flash_api_t::accessWindowSet.
 *
 * @retval      FSP_ERR_UNSUPPORTED        Module does not support AccessWindowSet.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_AccessWindowSet (flash_ctrl_t * const p_api_ctrl, uint32_t const start_addr, uint32_t const end_addr)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(start_addr);
    FSP_PARAMETER_NOT_USED(end_addr);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Clear any existing Code Flash access window for FLASH device. Implements @ref flash_api_t::accessWindowClear.
 *
 * @retval      FSP_ERR_UNSUPPORTED        Module does not support AccessWindowClear.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_AccessWindowClear (flash_ctrl_t * const p_api_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Set ID Code for FLASH device. Implements @ref flash_api_t::idCodeSet.
 *
 * Setting the ID code can restrict access to the device. The ID code will be required to connect to the device.
 * @retval      FSP_ERR_UNSUPPORTED        Module does not support IdCodeSet.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_IdCodeSet (flash_ctrl_t * const  p_api_ctrl,
                              uint8_t const * const p_id_code,
                              flash_id_code_mode_t  mode)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(p_id_code);
    FSP_PARAMETER_NOT_USED(mode);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Reset the NVMC. Implements @ref flash_api_t::reset.
 *
 * No attempt is made to check if the flash is busy before executing the reset since the assumption is that a reset
 * will terminate any existing operation.
 * @retval     FSP_SUCCESS        Flash circuit successfully reset.
 * @retval     FSP_ERR_ASSERTION  NULL provided for p_ctrl
 * @retval     FSP_ERR_NOT_OPEN   Flash API has not yet been opened.
 * @retval     FSP_ERR_TIMEOUT    Timed out waiting for operation to complete.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_Reset (flash_ctrl_t * const p_api_ctrl)
{
    fsp_err_t                err    = FSP_SUCCESS;
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE)

    /* If null control block return error. */
    FSP_ASSERT(NULL != p_ctrl);

    /* If control block is not open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);
#endif

    /* Reset the NVMC_W. */
    err = r_nvmc_w_reset(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return err;
}

/*******************************************************************************************************************//**
 * Select which block is used as the startup area block. Implements @ref flash_api_t::startupAreaSelect.
 *
 * Selects which block - Default (Block 0) or Alternate (Block 1) is used as the startup area block. The provided
 * parameters determine which block will become the active startup block and whether that action will be immediate (but
 * temporary), or permanent subsequent to the next reset. Doing a temporary switch might appear to have limited
 * usefulness. If there is an access window in place such that Block 0 is write protected, then one could do a temporary
 * switch, update the block and switch them back without having to touch the access window.
 *
 * @retval      FSP_ERR_UNSUPPORTED        Module does not support StartUpAreaSelect.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_StartUpAreaSelect (flash_ctrl_t * const      p_api_ctrl,
                                      flash_startup_area_swap_t swap_type,
                                      bool                      is_temporary)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(swap_type);
    FSP_PARAMETER_NOT_USED(is_temporary);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Swap the bank used as the startup area. Implement @ref flash_api_t::bankSwap.
 *
 * @retval      FSP_ERR_UNSUPPORTED     Module does not support Bank Swap.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_BankSwap (flash_ctrl_t * const p_api_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Update Flash clock frequency (FCLK) and recalculate timeout values. Implements flash_api_t::updateFlashClockFreq.
 *
 * This could be the case if the application has changed the system clock, and therefore the FCLK.
 *
 * @retval      FSP_ERR_UNSUPPORTED     Module does not support UpdateFlashClockFreq.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_UpdateFlashClockFreq (flash_ctrl_t * const p_api_ctrl)
{
    // TODO - TBD: NVMC_W clock change is done outside the driver, but could be called to re-calculate the timeouts

    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Returns the information about the Flash regions. Implements @ref flash_api_t::infoGet.
 *
 * @note NVM consists of one region only. The information about NVM is returned in flash_info_t::code_flash.
 *
 * @retval     FSP_SUCCESS        Successful retrieved the request information.
 * @retval     FSP_ERR_ASSERTION  NULL provided for p_ctrl or p_info.
 * @retval     FSP_ERR_NOT_OPEN   The flash is not open.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_InfoGet (flash_ctrl_t * const p_api_ctrl, flash_info_t * const p_info)
{
#if NVMC_W_CFG_PARAM_CHECKING_ENABLE
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

    /* If null control block return error. */
    FSP_ASSERT(NULL != p_ctrl);

    /* If control block is not open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);

    FSP_ASSERT(NULL != p_info);
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
#endif

    /* Copy the region data to the info structure. */
    p_info->code_flash = g_nvm_region;
    p_info->data_flash = g_flash_data_region;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Release any resources that were allocated by the Flash API. Implements @ref flash_api_t::close.
 *
 * @retval     FSP_SUCCESS        Successful close.
 * @retval     FSP_ERR_ASSERTION  NULL provided for p_ctrl or p_cfg.
 * @retval     FSP_ERR_NOT_OPEN   Flash API has not yet been opened.
 * @retval     FSP_ERR_IN_USE     The NVMC is currently in P/E mode.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_Close (flash_ctrl_t * const p_api_ctrl)
{
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

#if NVMC_W_CFG_PARAM_CHECKING_ENABLE

    /* Verify the control block is not null and is opened. */
    fsp_err_t err = r_nvmc_w_common_parameter_checking(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Mark the control block as closed. */
    p_ctrl->opened = 0;

    /* Disable RWPEM. */
    NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = 0;

    /* Disable the flash interrupt. */
    if ((p_ctrl->p_cfg->irq >= IRQ_0_IRQn) && (p_ctrl->p_cfg->irq <= IRQ_59_IRQn))
    {
        /* Disable interrupt in ICU. */
        R_BSP_IrqDisable(p_ctrl->p_cfg->irq);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Specify callback function and optional context pointer and working memory pointer.
 * Implements @ref flash_api_t::callbackSet.
 *
 * @retval      FSP_SUCCESS             Callback updated successfully.
 * @retval      FSP_ERR_ASSERTION       NULL provided for p_ctrl or p_callback.
 * @retval      FSP_ERR_INVALID_POINTER p_context is not in non-secure memory when p_callback is non-secure.
 * @retval      FSP_ERR_NOT_OPEN        The NVMC_W API is not open.
 * @retval      FSP_ERR_NO_CALLBACK_MEMORY  p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_CallbackSet (flash_ctrl_t * const          p_api_ctrl,
                                void (                      * p_callback)(flash_callback_args_t *),
                                void * const                  p_context,
                                flash_callback_args_t * const p_callback_memory)
{
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);
#endif
#if BSP_TZ_SECURE_BUILD
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    flash_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                        CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);
#endif

#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(flash_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Implements @ref flash_api_t::antiRollbackCounterIncrement.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_AntiRollbackCounterIncrement (flash_ctrl_t * const p_api_ctrl, flash_arc_t counter)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(counter);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Implements @ref flash_api_t::antiRollbackCounterRefresh.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_AntiRollbackCounterRefresh (flash_ctrl_t * const p_api_ctrl, flash_arc_t counter)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(counter);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Implements @ref flash_api_t::antiRollbackCounterRead.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_AntiRollbackCounterRead (flash_ctrl_t * const p_api_ctrl,
                                            flash_arc_t          counter,
                                            uint32_t * const     p_count)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(counter);
    FSP_PARAMETER_NOT_USED(p_count);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Implements @ref flash_api_t::userLockableAreaWrite.
 **********************************************************************************************************************/
fsp_err_t R_NVMC_W_UserLockableAreaWrite (flash_ctrl_t * const p_api_ctrl,
                                          uint32_t const       src_address,
                                          uint32_t             flash_address,
                                          uint32_t const       num_bytes)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(src_address);
    FSP_PARAMETER_NOT_USED(flash_address);
    FSP_PARAMETER_NOT_USED(num_bytes);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Set NVMC_W mode to STANDBY/READ (exit PE mode).
 *
 * @note It is used in DMA mode when an operation (Write/Erase words) is finished, to exit PE mode
 *
 * @retval     FSP_SUCCESS              Successfully exited P/E mode.
 * @retval     FSP_ERR_ASSERTION        NULL provided for p_ctrl
 * @retval     FSP_ERR_NOT_OPEN         Flash API has not yet been opened.
 * @retval     FSP_ERR_INVALID_MODE     DMA is not enabled (incorrect mode)
 **********************************************************************************************************************/

// TODO: Add TCs for the new API (after HW verification)
fsp_err_t R_NVMC_W_ExitPEMode (flash_ctrl_t * const p_api_ctrl)
{
    fsp_err_t                err;
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) p_api_ctrl;

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

    /* If null control block return error. */
    FSP_ASSERT(NULL != p_ctrl);

    /* If control block is not open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
#endif
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    FSP_ERROR_RETURN(p_ext->dma_enable, FSP_ERR_INVALID_MODE);

    if (NVMC_W_MODE_STANDBY_READ != NVMC->NVMC_CTRL_REG_b.NVM_MODE)
    {
        err = r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup NVMC_W)
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * This function calculates the timeout values based on the current NVMC_W frequency.
 * It also initializes the extended configuration and sets the NVMC in standby mode, if not already enabled.
 *
 * @param      p_ctrl        The p control
 * @retval     FSP_SUCCESS   Success
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_setup (nvmc_w_instance_ctrl_t * p_ctrl)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initialize the flash timeout calculations. */
    r_nvmc_w_init_timeouts(p_ctrl);

    /* Extended configuration. */
    nvmc_w_extended_cfg_t * p_ext   = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    uint32_t                reg_val = NVMC->NVMC_CTRL_REG;
    FSP_REG_VAR_FIELD_SET(NVMC, NVMC_CTRL_REG, NVM_ECC_BYPASS, reg_val, p_ext->ecc_bypass_enable);
    FSP_REG_VAR_FIELD_SET(NVMC, NVMC_CTRL_REG, NVM_BUS_ERROR_EN, reg_val, p_ext->bus_error_enable);

    FSP_REG_VAR_FIELD_SET(NVMC, NVMC_CTRL_REG, NVM_DMA_EN, reg_val, p_ext->dma_enable);
    NVMC->NVMC_CTRL_REG = reg_val;

    reg_val = NVMC->NVMC_STAT_REG;

    /* Set the NVMC in Standby/Read mode, if not already enabled */
    if (!(reg_val & NVMC_NVMC_STAT_REG_NVM_STANDBY_MODE_Msk))
    {
        /* Select Standby/Read mode. */
        err = r_nvmc_w_enter_mode(p_ctrl->timeout_init_ready_iter, NVMC_W_MODE_STANDBY_READ);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    NVMC->NVMC_CLR_REG = NVMC_W_CLR_REG_PE_ECC_MSK;
    p_ctrl->opened     = NVMC_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable IRQs at ICU and events at NVMC register
 * @param      p_ctrl           Pointer to the interface control block
 **********************************************************************************************************************/
static void r_nvmc_w_irq_enable (nvmc_w_instance_ctrl_t * const p_ctrl)
{
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Enable NVMC_W_IRQ at ICU. */
    R_BSP_IrqCfgEnable(p_ctrl->p_cfg->irq, p_ctrl->p_cfg->ipl, p_ctrl);

    /* Enable NVMC Interrupt register fields. */
    uint32_t reg_val = 0;

    if (p_ctrl->p_cfg->data_flash_bgo)
    {
        FSP_REG_VAR_FIELD_SET(NVMC, NVMC_IRQ_REG, NVM_IRQ_PROGRAM_ERASE_READY_EN, reg_val, 1);
    }

    if (p_ext->ecc_irq_enable)
    {
        FSP_REG_VAR_FIELD_SET(NVMC, NVMC_IRQ_REG, NVM_IRQ_UE_EN, reg_val, 1);
        FSP_REG_VAR_FIELD_SET(NVMC, NVMC_IRQ_REG, NVM_IRQ_EC_EN, reg_val, 1);
        FSP_REG_VAR_FIELD_SET(NVMC, NVMC_IRQ_REG, NVM_IRQ_E1_EN, reg_val, 1);
    }

    NVMC->NVMC_IRQ_REG = reg_val;
}

#if (NVMC_W_CFG_PARAM_CHECKING_ENABLE == 1)

/*******************************************************************************************************************//**
 * This function performs the parameter checking required by the R_NVMC_W_Write() function.
 * @param      p_ctrl             Pointer to the control block
 *
 * @retval     FSP_SUCCESS        Parameter checking completed without error.
 * @retval     FSP_ERR_ASSERTION  Null pointer
 * @retval     FSP_ERR_NOT_OPEN   The flash module is not open.
 * @retval     FSP_ERR_IN_USE     The flash is currently in P/E mode.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_common_parameter_checking (nvmc_w_instance_ctrl_t * const p_ctrl)
{
    /* If null control block return error. */
    FSP_ASSERT(NULL != p_ctrl);

    /* If control block is not open return error. */
    FSP_ERROR_RETURN((NVMC_W_OPEN == p_ctrl->opened), FSP_ERR_NOT_OPEN);

    /* If the API is not ready return error, i.e. not in Program or Erase mode. */
    /* NOTE: Not a check that the NVMC is P/E active or busy. */
    FSP_ERROR_RETURN(NVMC_W_MODE_STANDBY_READ == NVMC->NVMC_CTRL_REG_b.NVM_MODE, FSP_ERR_IN_USE);

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * This function performs the address parameter checking.
 *
 * @param[in]  flash_address            The flash address
 * @param[in]  num_bytes                The number of bytes
 *
 * @retval     FSP_SUCCESS              Parameter checking completed without error.
 * @retval     FSP_ERR_INVALID_SIZE     Number of bytes provided was not a multiple of the programming size or exceeded
 *                                      the maximum range.
 * @retval     FSP_ERR_INVALID_ADDRESS  Invalid address was input or address not on programming boundary.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_address_parameter_checking (uint32_t flash_address, uint32_t const num_bytes)
{
    /* Check address alignment. */
    FSP_ERROR_RETURN(!(flash_address & (BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE - 1)), FSP_ERR_INVALID_ADDRESS);

    /* Number of bytes to write in NVM should be a multiple of word size. */
    FSP_ERROR_RETURN(num_bytes && !(num_bytes & (BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE - 1)), FSP_ERR_INVALID_SIZE);

    /* Check write address and range without allowing the end-address calculation to wrap. */
    flash_address |= (NVMC_W_NS_CODE_START_ADDRESS - NVMC_W_S_CODE_START_ADDRESS);
    if ((flash_address >= (NVMC_W_NS_CODE_START_ADDRESS)) &&
        (flash_address < (NVMC_W_NS_CODE_START_ADDRESS + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES)))
    {
        FSP_ERROR_RETURN((num_bytes <= (NVMC_W_NS_CODE_START_ADDRESS + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES) -
                          flash_address),
                         FSP_ERR_INVALID_SIZE);
    }
    else if ((flash_address >= (NVMC_W_NS_DATA_START_ADDRESS)) &&
             (flash_address < (NVMC_W_NS_DATA_START_ADDRESS + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES)))
    {
        FSP_ERROR_RETURN((num_bytes <= (NVMC_W_NS_DATA_START_ADDRESS + BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES) -
                          flash_address),
                         FSP_ERR_INVALID_SIZE);
    }
    else
    {
        FSP_ERROR_RETURN(false, FSP_ERR_INVALID_ADDRESS);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function performs the source address parameter checking.
 * The Source address cannot be in the range of the destination NVM addresses, when RwPEM is disabled.
 *
 * @param[in]  address                  The source address
 * @param[in]  num_bytes                How many bytes are going to be written
 *
 * @retval     FSP_SUCCESS              Parameter checking completed without error.
 * @retval     FSP_ERR_INVALID_ADDRESS  Invalid address was input or address not on programming boundary.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_src_address_parameter_checking (uint32_t address, uint32_t const num_bytes)
{
    FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm(address, num_bytes), FSP_ERR_INVALID_ADDRESS);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Determine whether a range overlaps NVM through either security alias.
 *
 * @param[in] address    Start address.
 * @param[in] num_bytes  Range length.
 * @return True if the range overlaps NVM.
 **********************************************************************************************************************/
static bool r_nvmc_w_range_overlaps_nvm (uint32_t address, uint32_t num_bytes)
{
    address |= (NVMC_W_NS_CODE_START_ADDRESS - NVMC_W_S_CODE_START_ADDRESS);
    uint64_t const source_end    = (uint64_t) address + num_bytes;
    bool const     overlaps_code =
        ((uint64_t) address < ((uint64_t) NVMC_W_NS_CODE_START_ADDRESS +
                               BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES)) &&
        (source_end > NVMC_W_NS_CODE_START_ADDRESS);
    bool const overlaps_data =
        ((uint64_t) address < ((uint64_t) NVMC_W_NS_DATA_START_ADDRESS +
                               BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES)) &&
        (source_end > NVMC_W_NS_DATA_START_ADDRESS);

    return overlaps_code || overlaps_data;
}

/*******************************************************************************************************************//**
 * Reject known NVM reads in a word P/E path when RwPEM is disabled.
 *
 * @param[in] p_ctrl             Open instance.
 * @param[in] operation_address  Address of the word P/E routine.
 * @retval FSP_SUCCESS           No known NVM read dependency, or RwPEM is enabled.
 * @retval FSP_ERR_INVALID_MODE  The P/E path requires reads from NVM.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_rwpem_checking (nvmc_w_instance_ctrl_t * p_ctrl, uint32_t operation_address)
{
    nvmc_w_extended_cfg_t const * p_ext = (nvmc_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;
    if (!p_ext->rwpem_enable)
    {
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm(operation_address, 1U), FSP_ERR_INVALID_MODE);
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) p_ctrl->p_cfg, sizeof(flash_cfg_t)),
                         FSP_ERR_INVALID_MODE);
        FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) p_ext, sizeof(*p_ext)), FSP_ERR_INVALID_MODE);

        if (p_ctrl->p_cfg->data_flash_bgo || p_ext->dma_enable)
        {
            /* An asynchronous operation returns before Standby/Read has been restored. */
            FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) R_NVMC_W_Write, 1U), FSP_ERR_INVALID_MODE);
            FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) R_NVMC_W_Erase, 1U), FSP_ERR_INVALID_MODE);
            FSP_ERROR_RETURN(!r_nvmc_w_range_overlaps_nvm((uint32_t) nvmc_w_isr, 1U), FSP_ERR_INVALID_MODE);
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function writes a specified number of bytes to NVM.
 *
 * @note The number of bytes should be a multiple of word size (8 Bytes).
 *
 * @param[in]  p_ctrl                Pointer to the Flash control block
 * @param[in]  src_start_address     The starting address of the first byte (from source) to write.
 * @param[in]  dest_start_address    The starting address of the Flash (to destination) to write.
 * @param[in]  num_bytes             The number of bytes to write.
 *
 * @retval     FSP_SUCCESS           Data successfully written (non-BGO) mode or operation successfully started (BGO).
 * @retval     FSP_ERR_IN_USE        Command still executing.
 * @retval     FSP_ERR_TIMEOUT    Timed out waiting for operation to complete.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_write (nvmc_w_instance_ctrl_t * const p_ctrl,
                                 uint32_t const                 src_start_address,
                                 uint32_t                       dest_start_address,
                                 uint32_t                       num_bytes)
{
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Enable RWPEM if user has configured to do so. */
    NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = p_ext->rwpem_enable;

    /* Enter NVM P/E mode. */
    fsp_err_t err = r_nvmc_w_enter_mode(p_ctrl->timeout_enter_pe_mode_iter, NVMC_W_MODE_PROGRAM);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    if (p_ext->dma_enable)
    {

        /* DMA configuration is complete. */
        return FSP_SUCCESS;
    }

    if (p_ctrl->p_cfg->data_flash_bgo)
    {
        p_ctrl->current_operation = NVMC_W_OPERATION_BGO_WRITE_WORD;
    }

    /* Start write operation from the last word. Write 64-bits at a time. */
    p_ctrl->operations_remaining = (num_bytes / BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE) - 1;
    p_ctrl->dest_end_address     = dest_start_address;
    p_ctrl->source_start_address = src_start_address;

    uint32_t * p_dst =
        (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining * BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
    uint32_t * p_src =
        (uint32_t *) (p_ctrl->source_start_address + p_ctrl->operations_remaining *
                      BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
    *p_dst       = *p_src;
    *(p_dst + 1) = *(p_src + 1);       // Address = half_word/sizeof(uint32_t)

    if (!p_ctrl->p_cfg->data_flash_bgo)
    {
        while (p_ctrl->operations_remaining)
        {
            err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_write_word_iter);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

            /* Write next word. */
            p_ctrl->operations_remaining--;
            p_dst =
                (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining *
                              BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
            p_src =
                (uint32_t *) (p_ctrl->source_start_address + p_ctrl->operations_remaining *
                              BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
            *p_dst       = *p_src;
            *(p_dst + 1) = *(p_src + 1); // Address = half_word/sizeof(uint32_t)
        }

        err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_write_word_iter);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        /* If successful write's then exit P/E mode. */
        err = r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);

        /* Disable RWPEM. */
        NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = 0;

        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return err;
}

/*******************************************************************************************************************//**
 * Transition to an NVMC mode.
 * @param[in]  timeout              Max timeout value until transition to new mode
 * @param[in]  mode                 The NVMC mode to transition to.
 *
 * @retval     FSP_SUCCESS          Success.
 * @retval     FSP_ERR_TIMEOUT      Timed out waiting for operation to complete.
 **********************************************************************************************************************/
BSP_PLACE_CODE_IN_RAM static fsp_err_t r_nvmc_w_enter_mode (uint32_t timeout, nvmc_w_mode_t mode)
{
    /* Timeout counter. */
    volatile uint32_t wait_cnt = timeout;

    if (NVMC->NVMC_CTRL_REG_b.NVM_MODE == mode)
    {
        return FSP_SUCCESS;
    }

    NVMC->NVMC_CTRL_REG_b.NVM_MODE = mode;

    switch (mode)
    {
        case NVMC_W_MODE_POWER_DOWN:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_POWERDOWN_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        case NVMC_W_MODE_STANDBY_READ:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_STANDBY_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        case NVMC_W_MODE_PROGRAM:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_PROGRAM_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        case NVMC_W_MODE_ERASE_WORD:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_WORD_ERASE_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        case NVMC_W_MODE_ERASE_SECTOR:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_SECTOR_ERASE_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        case NVMC_W_MODE_ERASE_CHIP:
        {
            NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_CHIP_ERASE_MODE, wait_cnt, FSP_ERR_TIMEOUT);
            break;
        }

        default:
        {
            BSP_CHECK_FATAL(0);        // BUG!
            return FSP_ERR_ASSERTION;
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function wait P/E mode to finish.
 *
 * @param[in]  timeout                  Max timeout value until P/E mode finish.
 * @retval     FSP_SUCCESS              Success.
 * @retval     FSP_ERR_TIMEOUT      Timed out waiting for operation to complete.
 **********************************************************************************************************************/
BSP_PLACE_CODE_IN_RAM static fsp_err_t r_nvmc_w_wait_pe_for_ready (uint32_t timeout)
{
    /* Timeout counter. */
    volatile uint32_t wait_cnt = timeout;

    NVMC_W_REGISTER_WAIT_TIMEOUT(1, NVMC->NVMC_STAT_REG_b.NVM_PROGRAM_ERASE_READY, wait_cnt, FSP_ERR_TIMEOUT);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function erases consecutive words from NVM.
 *
 * @param[in]  p_ctrl                   Pointer to the Flash control block
 * @param[in]  dest_start_address       Address of the first word to erase.
 * @param[in]  num_words                Number of consecutive words to erase.
 * @retval     FSP_SUCCESS              Words successfully erased (non-BGO) or operation successfully started (BGO).
 * @retval     FSP_ERR_TIMEOUT          Timed out waiting for operation to complete.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_erase_words (nvmc_w_instance_ctrl_t * const p_ctrl,
                                       uint32_t                       dest_start_address,
                                       uint32_t                       num_words)
{
    nvmc_w_extended_cfg_t * p_ext = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Enable RWPEM if user has configured to do so. */
    NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = p_ext->rwpem_enable;

    /* Enter NVM P/E mode. */
    fsp_err_t err = r_nvmc_w_enter_mode(p_ctrl->timeout_enter_pe_mode_iter, NVMC_W_MODE_ERASE_WORD);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    if (p_ext->dma_enable)
    {

        /* DMA configuration is complete. */
        return FSP_SUCCESS;
    }

    if (p_ctrl->p_cfg->data_flash_bgo)
    {
        p_ctrl->current_operation = NVMC_W_OPERATION_BGO_ERASE_WORD;
    }

    /* Start erase operation from the last word. */
    p_ctrl->operations_remaining = num_words - 1U;
    p_ctrl->dest_end_address     = dest_start_address;

    uint32_t * p_dst =
        (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining * BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
    *p_dst = NVMC_W_DUMMY_HALF_WORD;

    if (!p_ctrl->p_cfg->data_flash_bgo)
    {
        while (p_ctrl->operations_remaining)
        {
            err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_erase_word_iter);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

            /* Erase next word. */
            p_ctrl->operations_remaining--;
            p_dst =
                (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining *
                              BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
            *p_dst = NVMC_W_DUMMY_HALF_WORD;
        }

        err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_erase_word_iter);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        err = r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);

        /* Disable RWPEM. */
        NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = 0;

        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function erases the NVM chip.
 *
 * @param[in]  p_ctrl                   Pointer to the Flash control block
 * @retval     FSP_SUCCESS              Success.
 * @retval     FSP_ERR_TIMEOUT          Timed out waiting for operation to complete.
 **********************************************************************************************************************/
BSP_PLACE_CODE_IN_RAM static fsp_err_t r_nvmc_w_erase_chip (nvmc_w_instance_ctrl_t * const p_ctrl)
{
    /* Enter NVM P/E mode. */
    fsp_err_t err = r_nvmc_w_enter_mode(p_ctrl->timeout_enter_pe_mode_iter, NVMC_W_MODE_ERASE_CHIP);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    if (g_prv_data_flash_bgo_copy)
    {
        p_ctrl->current_operation = NVMC_W_OPERATION_BGO_ERASE_CHIP;
    }

    /* Start chip erase. */
    uint32_t * p_dst = (uint32_t *) (NVMC_W_S_DATA_START_ADDRESS);
    *p_dst = NVMC_W_DUMMY_HALF_WORD;

    if (!g_prv_data_flash_bgo_copy)
    {
        err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_erase_chip_iter);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        err = r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function erases the NVM sector containing the specified address.
 *
 * @param[in]  p_ctrl                   Pointer to the Flash control block
 * @param[in]  address                  Any address within the sector to erase.
 * @retval     FSP_SUCCESS              Sector successfully erased (non-BGO) or operation successfully started (BGO).
 * @retval     FSP_ERR_TIMEOUT          Timed out waiting for operation to complete.
 **********************************************************************************************************************/
BSP_PLACE_CODE_IN_RAM static fsp_err_t r_nvmc_w_erase_sector (nvmc_w_instance_ctrl_t * const p_ctrl, uint32_t address)
{
    /* Enter NVM P/E mode. */
    fsp_err_t err = r_nvmc_w_enter_mode(p_ctrl->timeout_enter_pe_mode_iter, NVMC_W_MODE_ERASE_SECTOR);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    if (g_prv_data_flash_bgo_copy)
    {
        p_ctrl->current_operation = NVMC_W_OPERATION_BGO_ERASE_SECTOR;
    }

    /* Start sector erase. */
    uint32_t * p_dst = (uint32_t *) (address & ~(BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE - 1));
    *p_dst = NVMC_W_DUMMY_HALF_WORD;

    if (!g_prv_data_flash_bgo_copy)
    {
        err = r_nvmc_w_wait_pe_for_ready(p_ctrl->timeout_erase_sector_iter);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        err = r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * NVMC_W interrupt routine.
 *
 * This function implements the NVMC_W_IRQ isr, in case the user requests BGO (sector/chip erase), or enables ECC notifications,
 * or enables the InitReady IRQ notification.
 **********************************************************************************************************************/
void nvmc_w_isr (void)
{
    FSP_CONTEXT_SAVE;

    flash_callback_args_t cb_data;
    bool operation_completed = false;
    bool pe_completed        = false;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Recover ISR context saved in open. */
    nvmc_w_instance_ctrl_t * p_ctrl = (nvmc_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    nvmc_w_extended_cfg_t  * p_ext  = (nvmc_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Clear the pending IRQ before reading and clearing the NVMC events. An NVMC event raised after this point
     * sets the IRQ again, so it is served by the next ISR entry instead of being lost. */
    R_BSP_IrqStatusClear(irq);

    uint32_t stat_reg_val = NVMC->NVMC_STAT_REG;
    uint32_t clr_reg_msk  = 0;         // Init val = 0 => clear no event

    /* Initialize callback data. */
    cb_data.data = 0;

    /**
     * Design decision:
     * ECC events happen when reading, including RwPEM.
     * BGO events happen when in mode Program or Erase.
     * These cannot happen at the same time, so serve one and return.
     */
    if (p_ext->ecc_irq_enable && (stat_reg_val & NVMC_W_STAT_REG_ECC_MSK))
    {
        /* Interrupt triggered by ECC when reading (including RwPEM). */
        cb_data.event = FLASH_EVENT_ERR_ONE_BIT;
        clr_reg_msk   = stat_reg_val & NVMC_W_STAT_REG_ECC_MSK;

        /* Clear NVMC event. */
        NVMC->NVMC_CLR_REG = clr_reg_msk;

        operation_completed = true;
    }
    else if (p_ctrl->p_cfg->data_flash_bgo && (stat_reg_val & NVMC_W_STAT_REG_PE_MSK))
    {
        /* Interrupt triggered by Program or Erase event. */
        cb_data.event = FLASH_EVENT_ERASE_COMPLETE;
        clr_reg_msk   = stat_reg_val & NVMC_W_STAT_REG_PE_MSK;
        pe_completed  = true;

        /* Clear NVMC event. */
        NVMC->NVMC_CLR_REG = clr_reg_msk;

        if (NVMC_W_OPERATION_BGO_ERASE_WORD == p_ctrl->current_operation)
        {
            if (p_ctrl->operations_remaining)
            {
                p_ctrl->operations_remaining--;

                /* Start next word erase. */
                uint32_t * p_dst =
                    (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining *
                                  BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
                *p_dst       = NVMC_W_DUMMY_HALF_WORD;
                pe_completed = false;
            }
        }
        else if (NVMC_W_OPERATION_BGO_WRITE_WORD == p_ctrl->current_operation)
        {
            cb_data.event = FLASH_EVENT_WRITE_COMPLETE;
            if (p_ctrl->operations_remaining)
            {
                p_ctrl->operations_remaining--;

                /* Start next write word. */
                uint32_t * p_dst =
                    (uint32_t *) (p_ctrl->dest_end_address + p_ctrl->operations_remaining *
                                  BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
                uint32_t * p_src =
                    (uint32_t *) (p_ctrl->source_start_address + p_ctrl->operations_remaining *
                                  BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE);
                *p_dst       = *p_src;
                *(p_dst + 1) = *(p_src + 1); // Address = half_word/sizeof(uint32_t)
                pe_completed = false;
            }
        }
        else if (NVMC_W_OPERATION_NON_BGO == p_ctrl->current_operation)
        {
            /* After a reset where an ongoing write/erase was stopped. */

            /* Clear NVMC event */
            NVMC->NVMC_CLR_REG = NVMC_W_CLR_REG_PE_ECC_MSK;
        }
    }

    if ((p_ctrl->current_operation != NVMC_W_OPERATION_NON_BGO) && (true == pe_completed))
    {
        p_ctrl->current_operation = NVMC_W_OPERATION_NON_BGO;

        /* Finished current operation. Exit P/E mode*/
        r_nvmc_w_enter_mode(p_ctrl->timeout_exit_pe_mode_iter, NVMC_W_MODE_STANDBY_READ);

        /* Disable RWPEM. */
        NVMC->NVMC_CTRL_REG_b.NVM_RWPEM = 0;

        operation_completed = true;
    }

    /* If the operation completed (ECC or PE event) call the callback if available. */
    if (true == operation_completed)
    {
        /* Bus error flags stay latched until they are reported with the completed operation, so that a bus error
         * during a multi-interrupt BGO operation is not lost. */
        NVMC->NVMC_CLR_REG = stat_reg_val & NVMC_W_STAT_REG_BUS_ERROR_MSK;

        r_nvmc_w_call_callback(p_ctrl, cb_data.event, stat_reg_val);
    }

    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in]  p_ctrl         Pointer to the NVMC_W control block.
 * @param[in]  event          Callback event.
 * @param[in]  stat_reg_val   NVMC status register value captured by the ISR.
 **********************************************************************************************************************/
static void r_nvmc_w_call_callback (nvmc_w_instance_ctrl_t * const p_ctrl,
                                    flash_event_t const            event,
                                    uint32_t const                 stat_reg_val)
{
    if (NULL == p_ctrl->p_callback)
    {
        return;
    }

    nvmc_w_cb_event_data_t * p_val = (nvmc_w_cb_event_data_t *) p_ctrl->p_context;

    if (NULL != p_val)
    {
        /* Return NVM status info in user callback data. */
        p_val->bus_error = (0U != (stat_reg_val & NVMC_W_STAT_REG_BUS_ERROR_MSK));

        if (FLASH_EVENT_ERR_ONE_BIT == event)
        {
            p_val->ecc_e1   = (stat_reg_val >> NVMC_NVMC_STAT_REG_NVM_E1_Pos) & 1;
            p_val->ecc_ec   = (stat_reg_val >> NVMC_NVMC_STAT_REG_NVM_EC_Pos) & 1;
            p_val->ecc_ue   = (stat_reg_val >> NVMC_NVMC_STAT_REG_NVM_UE_Pos) & 1;
            p_val->addr_reg = NVMC->NVMC_ADDR_REG_b.NVM_ADDR_UE;
        }
    }

    flash_callback_args_t   args;
    flash_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        p_args = &args;
    }
    else
    {
        args = *p_args;
    }

    p_args->event     = event;
    p_args->data      = 0U;
    p_args->p_context = p_ctrl->p_context;

#if BSP_TZ_SECURE_BUILD
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        p_ctrl->p_callback(p_args);
    }
    else
    {
        nvmc_w_prv_ns_callback p_callback = (nvmc_w_prv_ns_callback) p_ctrl->p_callback;
        p_callback(p_args);
    }

#else
    p_ctrl->p_callback(p_args);
#endif

    if (NULL != p_ctrl->p_callback_memory)
    {
        *p_ctrl->p_callback_memory = args;
    }
}

/*******************************************************************************************************************//**
 * This function will calculate the timeout values for various operations.
 * @param[in]  p_ctrl          Pointer to the Flash control block
 **********************************************************************************************************************/
static void r_nvmc_w_init_timeouts (nvmc_w_instance_ctrl_t * p_ctrl)
{
    /* The calculations below calculates the number of SYS_CLK ticks needed for the timeout delay. */
    p_ctrl->timeout_init_ready_iter = (uint32_t) (NVMC_W_MAX_INIT_READY_TIME_US);

    p_ctrl->timeout_power_down_iter = (uint32_t) (NVMC_W_MAX_ENTER_POWER_DOWN_MODE_TIME_US);

    p_ctrl->timeout_enter_pe_mode_iter = (uint32_t) (NVMC_W_MAX_ENTER_PE_MODE_TIME_US);

    p_ctrl->timeout_exit_pe_mode_iter = (uint32_t) (NVMC_W_MAX_EXIT_PE_MODE_TIME_US);

    p_ctrl->timeout_write_word_iter = (uint32_t) (NVMC_W_MAX_WRITE_WORD_TIME_US);

    p_ctrl->timeout_erase_word_iter = p_ctrl->timeout_write_word_iter;

    p_ctrl->timeout_erase_sector_iter = (BSP_FEATURE_FLASH_NVMC_W_BLOCK_SIZE / BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE) *
                                        p_ctrl->timeout_erase_word_iter;

    p_ctrl->timeout_erase_chip_iter = BSP_FEATURE_FLASH_NVMC_W_BLOCK_NUM * p_ctrl->timeout_erase_sector_iter;
}

/*******************************************************************************************************************//**
 * This function resets the NVMC.
 *
 * @param[in]  p_ctrl                   Pointer to the Flash control block
 * @retval     FSP_SUCCESS              Success.
 * @retval     FSP_ERR_TIMEOUT          Timed out waiting for operation to complete.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_reset (nvmc_w_instance_ctrl_t * const p_ctrl)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Cancel any in progress BGO operation. */
    p_ctrl->current_operation = NVMC_W_OPERATION_NON_BGO;

    /* Reset the NVMC. */
    err = r_nvmc_w_enter_mode(p_ctrl->timeout_power_down_iter, NVMC_W_MODE_POWER_DOWN);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    err = r_nvmc_w_enter_mode(p_ctrl->timeout_init_ready_iter, NVMC_W_MODE_STANDBY_READ);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function checks if the specified Flash address range is blank.
 *
 * @param[in]  p_ctrl                      Pointer to the Flash control block
 * @param[in]  start_address               The starting address of the Flash area to blank check.
 * @param[in]  num_bytes                   Specifies the number of bytes that need to be checked.
 * @param[out] result                      Pointer that will be populated by the API with the results of the blank check
 *                                         operation.
 *
 * @retval     FSP_SUCCESS                 Blankcheck operation completed with result in result.
 **********************************************************************************************************************/
static fsp_err_t r_nvmc_w_blankcheck (nvmc_w_instance_ctrl_t * const p_ctrl,
                                      uint32_t                       start_address,
                                      uint32_t                       num_bytes,
                                      flash_result_t               * result)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    uint64_t * ptr       = (uint64_t *) start_address;
    uint32_t   num_words = num_bytes / BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE; // num_bytes is a multiple of word size
    *result = FLASH_RESULT_BLANK;

    for (uint32_t i = 0; i < num_words; i++)
    {
        if (*ptr != BSP_FEATURE_FLASH_NVMC_W_BLANK_WORD_VALUE)
        {
            *result = FLASH_RESULT_NOT_BLANK;
            break;
        }

        ptr++;
    }

    return FSP_SUCCESS;
}
