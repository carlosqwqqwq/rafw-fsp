/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* FSP includes. */
#include "rm_littlefs_flash.h"
#include "rm_littlefs_flash_cfg.h"

/* Get the data flash block size defined in bsp_feature.h for this MCU. */
#if BSP_FEATURE_FLASH_LP_DF_BLOCK_SIZE != 0
 #define RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE      BSP_FEATURE_FLASH_LP_DF_BLOCK_SIZE
#elif BSP_FEATURE_FLASH_HP_DF_BLOCK_SIZE != 0
 #define RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE      BSP_FEATURE_FLASH_HP_DF_BLOCK_SIZE
#elif BSP_FEATURE_FLASH_NVMC_W_VERSION
 #define RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE      BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE
#elif BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES != 0
 #define RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE      BSP_FEATURE_MRAM_PROGRAMMING_SIZE_BYTES
#else
 #error "Missing data flash block size as defined in bsp_feature.h"
#endif

/* Size of one NVMC erase unit (num_blocks = 1). */
#if BSP_FEATURE_FLASH_NVMC_W_B_VERSION
 #define RM_LITTLEFS_FLASH_NVMC_ERASE_UNIT_SIZE (BSP_FEATURE_FLASH_NVMC_W_B_WRITE_SIZE)
#elif BSP_FEATURE_FLASH_NVMC_W_VERSION
 #define RM_LITTLEFS_FLASH_NVMC_ERASE_UNIT_SIZE (BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE)
#endif

#if BSP_FEATURE_FLASH_NVMC_W_VERSION
 #define RM_LITTLEFS_FLASH_NVMC_RESERVED_BYTES  (0x8000U)
 /* Mask off NVMC alias-window selector bits (NS/S and CBUS/SBUS), keeping the lower 28 bits as the normalized physical NVM address. */
 #define RM_LITTLEFS_FLASH_NVMC_ALIAS_MASK      (0x0FFFFFFFU)
 #define RM_LITTLEFS_FLASH_MEMORY_SIZE_BYTES    (BSP_FEATURE_FLASH_NVMC_W_SIZE_BYTES - RM_LITTLEFS_FLASH_NVMC_RESERVED_BYTES)
 #define RM_LITTLEFS_FLASH_DEFAULT_START        (BSP_FEATURE_FLASH_NVMC_W_S_DATA_START + RM_LITTLEFS_FLASH_NVMC_RESERVED_BYTES)
#else
 #define RM_LITTLEFS_FLASH_MEMORY_SIZE_BYTES    BSP_DATA_FLASH_SIZE_BYTES
 #define RM_LITTLEFS_FLASH_DEFAULT_START        BSP_FEATURE_FLASH_DATA_FLASH_START
#endif

#define RM_LITTLEFS_FLASH_MINIMUM_BLOCK_SIZE    (104)

#ifndef RM_LITTLEFS_FLASH_SEMAPHORE_TIMEOUT
 #define RM_LITTLEFS_FLASH_SEMAPHORE_TIMEOUT    UINT32_MAX
#endif

#ifdef RM_LITTLEFS_FLASH_DATA_START
static const uint32_t rm_littlefs_flash_data_start = RM_LITTLEFS_FLASH_DATA_START;
#else
 #define rm_littlefs_flash_data_start    p_extend->memory_address
#endif

/** "RLFS" in ASCII, used to determine if channel is open. */
#define RM_LITTLEFS_FLASH_OPEN           (0x524C4653ULL)

/** LittleFS API mapping for LittleFS Port interface */
const rm_littlefs_api_t g_rm_littlefs_on_flash =
{
    .open  = RM_LITTLEFS_FLASH_Open,
    .close = RM_LITTLEFS_FLASH_Close,
};

#if BSP_FEATURE_FLASH_NVMC_W_VERSION

static uint64_t rm_littlefs_flash_nvmc_phys_addr (uint64_t address)
{
    return BSP_FEATURE_FLASH_NVMC_W_S_DATA_START | (address & RM_LITTLEFS_FLASH_NVMC_ALIAS_MASK);
}

#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
static uint32_t rm_littlefs_flash_code_end_get (void)
{
#if defined(__ICCARM__)
    extern uint32_t __ddsc_FLASH_END;

    return (uint32_t) &__ddsc_FLASH_END;
#elif defined(__ARMCC_VERSION)
    extern const uint32_t Image$$__ddsc_FLASH_END$$Base;

    return (uint32_t) &Image$$__ddsc_FLASH_END$$Base;
#elif defined(__GNUC__)
    extern uint32_t __ddsc_FLASH_END;

    return (uint32_t) &__ddsc_FLASH_END;
#else
    return BSP_FEATURE_FLASH_CODE_FLASH_START;
#endif
}
#endif
#endif

/*******************************************************************************************************************//**
 * @addtogroup RM_LITTLEFS_FLASH
 * @{
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Opens the driver and initializes lower layer driver.
 *
 * Implements @ref rm_littlefs_api_t::open().
 *
 * @retval     FSP_SUCCESS                Success.
 * @retval     FSP_ERR_ASSERTION          An input parameter was invalid.
 * @retval     FSP_ERR_ALREADY_OPEN       Module is already open.
 * @retval     FSP_ERR_INVALID_SIZE       The provided block size is invalid.
 * @retval     FSP_ERR_INVALID_ARGUMENT   Flash BGO mode must be disabled.
 * @retval     FSP_ERR_INTERNAL           Failed to create the semaphore.
 *
 * @return     See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes. This
 *             function calls:
 *             * @ref flash_api_t::open
 **********************************************************************************************************************/
fsp_err_t RM_LITTLEFS_FLASH_Open (rm_littlefs_ctrl_t * const p_ctrl, rm_littlefs_cfg_t const * const p_cfg)
{
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) p_ctrl;

#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_lfs_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);

    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_cfg->p_extend;
    FSP_ASSERT(NULL != p_extend->p_flash);

    FSP_ERROR_RETURN(false == ((flash_instance_t *) p_extend->p_flash)->p_cfg->data_flash_bgo,
                     FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ERROR_RETURN(p_cfg->p_lfs_cfg->block_size >= RM_LITTLEFS_FLASH_MINIMUM_BLOCK_SIZE, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN((p_cfg->p_lfs_cfg->block_size % RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE) == 0, FSP_ERR_INVALID_SIZE);
#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    FSP_ERROR_RETURN((p_cfg->p_lfs_cfg->prog_size % BSP_FEATURE_FLASH_NVMC_W_WRITE_SIZE) == 0, FSP_ERR_INVALID_SIZE);
#endif

    uint64_t const region_start = rm_littlefs_flash_data_start;
    uint64_t const region_size  = (uint64_t) p_cfg->p_lfs_cfg->block_size * (uint64_t) p_cfg->p_lfs_cfg->block_count;
    uint64_t const memory_start = RM_LITTLEFS_FLASH_DEFAULT_START;
    uint64_t const memory_size  = RM_LITTLEFS_FLASH_MEMORY_SIZE_BYTES;

    FSP_ERROR_RETURN(region_size > 0U, FSP_ERR_INVALID_SIZE);

#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    uint64_t const region_start_cmp = rm_littlefs_flash_nvmc_phys_addr(region_start);
    uint64_t const memory_start_cmp = rm_littlefs_flash_nvmc_phys_addr(memory_start);

    FSP_ERROR_RETURN(region_start_cmp >= memory_start_cmp, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN((region_start_cmp - memory_start_cmp) <= memory_size, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN(region_size <= (memory_size - (region_start_cmp - memory_start_cmp)), FSP_ERR_INVALID_SIZE);

    uint64_t const region_end       = region_start + region_size;
    uint64_t const region_start_phy = rm_littlefs_flash_nvmc_phys_addr(region_start);
    uint64_t const region_end_phy   = rm_littlefs_flash_nvmc_phys_addr(region_end);
    uint64_t const code_start_phy   = rm_littlefs_flash_nvmc_phys_addr(BSP_FEATURE_FLASH_CODE_FLASH_START);
    uint64_t const code_end_phy     = rm_littlefs_flash_nvmc_phys_addr(rm_littlefs_flash_code_end_get());

    /* On MCUs with NVMC, the LittleFS data area resides in the same physical NVM memory. This check ensures that the regions do not overlap. */
    FSP_ERROR_RETURN((region_start_phy >= code_end_phy) || (code_start_phy >= region_end_phy), FSP_ERR_INVALID_SIZE);
#else
    /* Legacy assertions for non-NVMC MCUs. */
    FSP_ERROR_RETURN(region_start >= memory_start, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN((region_start - memory_start) <= memory_size, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN(region_size <= (memory_size - (region_start - memory_start)), FSP_ERR_INVALID_SIZE);
#endif
#else
    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_cfg->p_extend;
#endif

    p_instance_ctrl->p_cfg = p_cfg;

    /* Open the underlying driver. */
    flash_instance_t const * p_flash = p_extend->p_flash;
    fsp_err_t                err     = p_flash->p_api->open(p_flash->p_ctrl, p_flash->p_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

#ifdef LFS_THREADSAFE
    p_instance_ctrl->xSemaphore = xSemaphoreCreateMutexStatic(&p_instance_ctrl->xMutexBuffer);

    if (NULL == p_instance_ctrl->xSemaphore)
    {
        p_flash->p_api->close(p_flash->p_ctrl);

        return FSP_ERR_INTERNAL;
    }
#endif

    /* This module is now open. */
    p_instance_ctrl->open = RM_LITTLEFS_FLASH_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Closes the lower level driver.
 *
 * Implements @ref rm_littlefs_api_t::close().
 *
 * @retval FSP_SUCCESS           Media device closed.
 * @retval FSP_ERR_ASSERTION     An input parameter was invalid.
 * @retval FSP_ERR_NOT_OPEN      Module not open.
 *
 * @return See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes.
 *         This function calls:
 *             * @ref flash_api_t::close
 **********************************************************************************************************************/
fsp_err_t RM_LITTLEFS_FLASH_Close (rm_littlefs_ctrl_t * const p_ctrl)
{
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) p_ctrl;
#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_instance_ctrl->open = 0;

    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
    flash_instance_t const        * p_flash  = p_extend->p_flash;

    p_flash->p_api->close(p_extend->p_flash->p_ctrl);

#ifdef LFS_THREADSAFE
    vSemaphoreDelete(p_instance_ctrl->xSemaphore);
#endif

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup RM_LITTLEFS_FLASH)
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Read from the flash driver. Negative error codes are propogated to the user.
 *
 * @param[in]  c           Pointer to the LittleFS config block.
 * @param[in]  block       The block number
 * @param[in]  off         Offset in bytes
 * @param[out] buffer      The buffer to copy data into
 * @param[in]  size        The size in bytes
 *
 * @retval     LFS_ERR_OK  Read is complete.
 * @retval     LFS_ERR_IO  Lower level driver is not open.
 **********************************************************************************************************************/
int rm_littlefs_flash_read (const struct lfs_config * c,
                            lfs_block_t               block,
                            lfs_off_t                 off,
                            void                    * buffer,
                            lfs_size_t                size)
{
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) c->context;
#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, LFS_ERR_IO);
#endif
#ifndef RM_LITTLEFS_FLASH_DATA_START
    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
#endif

    uint32_t data_start = rm_littlefs_flash_data_start;
#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    data_start = (uint32_t) rm_littlefs_flash_nvmc_phys_addr(data_start);
#endif

    /* Read directly from the flash. */
    memcpy(buffer,
           (uint8_t *) (data_start + (p_instance_ctrl->p_cfg->p_lfs_cfg->block_size * block) + off),
           size);

    return LFS_ERR_OK;
}

/*******************************************************************************************************************//**
 * Writes requested bytes to flash.
 *
 * @param[in]  c           Pointer to the LittleFS config block.
 * @param[in]  block       The block number
 * @param[in]  off         Offset in bytes
 * @param[in]  buffer      The buffer containing data to be written.
 * @param[in]  size        The size in bytes
 *
 * @retval     LFS_ERR_OK  Success.
 * @retval     LFS_ERR_IO  Lower layer is not open or failed to write the flash.
 **********************************************************************************************************************/
int rm_littlefs_flash_write (const struct lfs_config * c,
                             lfs_block_t               block,
                             lfs_off_t                 off,
                             const void              * buffer,
                             lfs_size_t                size)
{
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) c->context;
#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, LFS_ERR_IO);
#endif

    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
    flash_instance_t const        * p_flash  = p_extend->p_flash;

    uint32_t data_start = rm_littlefs_flash_data_start;
#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    data_start = (uint32_t) rm_littlefs_flash_nvmc_phys_addr(data_start);
#endif

    uint32_t const write_address = (data_start +
                                    (p_instance_ctrl->p_cfg->p_lfs_cfg->block_size * block) + off);

    /* Call the underlying driver. */
    fsp_err_t err =
        p_flash->p_api->write(p_flash->p_ctrl,
                              (uint32_t) buffer,
                              write_address,
                              size);
                              
    /* Write failed. Return IO error. Negative error codes are propogated to the user. */
    FSP_ERROR_RETURN(FSP_SUCCESS == err, LFS_ERR_IO);

    return LFS_ERR_OK;
}

/*******************************************************************************************************************//**
 * Erase the logical block. The location and number of blocks to be erased will depend on block size.
 *
 * @param[in]  c           Pointer to the LittleFS config block.
 * @param[in]  block       The logical block number
 *
 * @retval     LFS_ERR_OK  Success.
 * @retval     LFS_ERR_IO  Lower layer is not open or failed to erase the flash.
 **********************************************************************************************************************/
int rm_littlefs_flash_erase (const struct lfs_config * c, lfs_block_t block)
{
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) c->context;
#if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, LFS_ERR_IO);
#endif
    rm_littlefs_flash_cfg_t const * p_extend = (rm_littlefs_flash_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
    flash_instance_t const        * p_flash  = p_extend->p_flash;

    uint32_t data_start = rm_littlefs_flash_data_start;
#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    data_start = (uint32_t) rm_littlefs_flash_nvmc_phys_addr(data_start);
#endif

    uint32_t const erase_address = (data_start + (p_instance_ctrl->p_cfg->p_lfs_cfg->block_size * block));

#if BSP_FEATURE_FLASH_NVMC_W_VERSION
    uint32_t const unit_count = p_instance_ctrl->p_cfg->p_lfs_cfg->block_size / RM_LITTLEFS_FLASH_NVMC_ERASE_UNIT_SIZE;

    /* NVMC erases num_blocks units when 0 < num_blocks < UINT32_MAX. Erase all units in the logical LittleFS block. */
    fsp_err_t err = p_flash->p_api->erase(p_flash->p_ctrl, erase_address, unit_count);

    /* Erase failed. Return IO error. Negative error codes are propogated to the user. */
    FSP_ERROR_RETURN(FSP_SUCCESS == err, LFS_ERR_IO);
#else
    /* Call the underlying driver. */
    fsp_err_t err =
        p_flash->p_api->erase(p_flash->p_ctrl,
                              erase_address,
                              p_instance_ctrl->p_cfg->p_lfs_cfg->block_size / RM_LITTLEFS_FLASH_DATA_BLOCK_SIZE);

    /* Erase failed. Return IO error. Negative error codes are propogated to the user. */
    FSP_ERROR_RETURN(FSP_SUCCESS == err, LFS_ERR_IO);
#endif

    return LFS_ERR_OK;
}

/*******************************************************************************************************************//**
 * Returns the version of this module.
 *
 * @retval     LFS_ERR_OK  Success.
 * @retval     LFS_ERR_IO  Lower layer is not open or failed to lock the flash.
 **********************************************************************************************************************/
int rm_littlefs_flash_lock (const struct lfs_config * c)
{
#ifdef LFS_THREADSAFE
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) c->context;
 #if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    BaseType_t err = xSemaphoreTake(p_instance_ctrl->xSemaphore, RM_LITTLEFS_FLASH_SEMAPHORE_TIMEOUT);

    FSP_ERROR_RETURN(true == err, LFS_ERR_IO);

    return LFS_ERR_OK;
#else
    FSP_PARAMETER_NOT_USED(c);

    return LFS_ERR_IO;
#endif
}

/*******************************************************************************************************************//**
 * Returns the version of this module.
 *
 * @retval     LFS_ERR_OK  Success.
 * @retval     LFS_ERR_IO  Lower layer is not open or failed to unlock the flash.
 **********************************************************************************************************************/
int rm_littlefs_flash_unlock (const struct lfs_config * c)
{
#ifdef LFS_THREADSAFE
    rm_littlefs_flash_instance_ctrl_t * p_instance_ctrl = (rm_littlefs_flash_instance_ctrl_t *) c->context;
 #if RM_LITTLEFS_FLASH_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(RM_LITTLEFS_FLASH_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    BaseType_t err = xSemaphoreGive(p_instance_ctrl->xSemaphore);

    FSP_ERROR_RETURN(true == err, LFS_ERR_IO);

    return LFS_ERR_OK;
#else
    FSP_PARAMETER_NOT_USED(c);

    return LFS_ERR_IO;
#endif
}

/*******************************************************************************************************************//**
 * Stub function required by LittleFS. All calls immedialy write/erase the lower layer.
 * @param[in]  c           Pointer to the LittleFS config block.
 * @retval     LFS_ERR_OK  Success.
 **********************************************************************************************************************/
int rm_littlefs_flash_sync (const struct lfs_config * c)
{
    FSP_PARAMETER_NOT_USED(c);

    return LFS_ERR_OK;
}
