/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "r_dmac_w_b.h"
#include "r_dmac_w_b_cfg.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Driver ID (DMAC in ASCII). */
#define DMAC_W_B_ID                          (0x444d4143U)

#define DMAC_W_B_PRV_MUX_CH_OFFSET           (4U)
#define DMAC_W_B_PRV_CHANNEL_PRIO_HIGHEST    (7U)
#define DMAC_W_B_SECURE_CHANNEL              (7U)

#if BSP_FEATURE_DMAC_HAS_SOFTWARE_TRIGGER
 #define DMAC_W_B_SOFTWARE_START             (1U)
 #define DMAC_W_B_SOFTWARE_STOP              (1U)
#endif

/* Calculate the mask bits for byte alignment from the transfer_size_t. */
#define DMAC_W_B_PRV_MASK_ALIGN_N_BYTES(x)    ((1U << (x)) - 1U)

#define DMAC_W_B_PRV_REG(ch)                  ((DMA_Type *) (&DMA->DMA0_A_START_REG + \
                                                             (&DMA->DMA1_A_START_REG - &DMA->DMA0_A_START_REG) * (ch)))

#if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1 || BSP_MCU_GROUP_RA6B2
 #define DMAC_W_B_PRV_MUX_SEL_MASK    (DMA_DMA_REQ_MUX_REG_DMA0_SEL_Msk)
 #define DMAC_W_B_PRV_MUX_SEL_BITS    (DMA_DMA_REQ_MUX_REG_DMA1_SEL_Pos - DMA_DMA_REQ_MUX_REG_DMA0_SEL_Pos)
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * dmac_w_b_prv_ns_callback)(dmac_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile dmac_w_b_prv_ns_callback)(dmac_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_dmac_w_b_open_parameter_checking(dmac_w_b_instance_ctrl_t * const p_ctrl,
                                                    transfer_cfg_t const * const     p_cfg);
static fsp_err_t r_dmac_w_b_reconfigure_parameter_checking(transfer_info_t const * const p_info);
static fsp_err_t r_dmac_w_b_enable_parameter_checking(dmac_w_b_instance_ctrl_t * const p_ctrl);

#endif

static fsp_err_t r_dmac_w_b_config_transfer_info(dmac_w_b_instance_ctrl_t * p_ctrl, transfer_info_t * p_info);
static fsp_err_t r_dmac_w_b_channel_enable(dmac_w_b_instance_ctrl_t * p_ctrl);
static void      r_dmac_w_b_peripherals_map(dmac_w_b_instance_ctrl_t * const p_ctrl);
static void      r_dmac_w_b_peripherals_unmap(dmac_w_b_instance_ctrl_t * const p_ctrl);
static void      r_dmac_w_b_interrupt_handle(dmac_w_b_instance_ctrl_t * const p_ctrl);
static void      r_dmac_w_b_irq_enable(dmac_w_b_instance_ctrl_t * const p_ctrl);
static void      r_dmac_w_b_irq_disable(dmac_w_b_instance_ctrl_t * const p_ctrl);

#if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1 || BSP_MCU_GROUP_RA6B2
static void r_dmac_w_b_dma_mux_reg_set(uint8_t channel, bsp_dmac_trig_t periph_trigger);

#endif

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/
void dmac_w_b_int_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
static dmac_w_b_instance_ctrl_t * volatile gp_dmac_w_b_ctrls[BSP_FEATURE_DMAC_MAX_CHANNEL];
#endif

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/* DMAC_W_B implementation of transfer API. */
const transfer_api_t g_transfer_on_dmac_w_b =
{
    .open          = R_DMAC_W_B_Open,
    .reconfigure   = R_DMAC_W_B_Reconfigure,
    .reset         = R_DMAC_W_B_Reset,
    .infoGet       = R_DMAC_W_B_InfoGet,
    .softwareStart = R_DMAC_W_B_SoftwareStart,
    .softwareStop  = R_DMAC_W_B_SoftwareStop,
    .enable        = R_DMAC_W_B_Enable,
    .disable       = R_DMAC_W_B_Disable,
    .reload        = R_DMAC_W_B_Reload,
    .callbackSet   = R_DMAC_W_B_CallbackSet,
    .close         = R_DMAC_W_B_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup DMAC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configure a DMAC_W_B channel.
 *
 * Example:
 * @snippet r_dmac_w_b_example.c R_DMAC_W_B_Open
 *
 * @param[in] p_api_ctrl                  Pointer to transfer control block.
 * @param[in] p_cfg                       Pointer to transfer configuration structure.
 *
 * @retval FSP_SUCCESS                    Successful open.
 * @retval FSP_ERR_ASSERTION              An input parameter is invalid.
 * @retval FSP_ERR_IP_CHANNEL_NOT_PRESENT The configured channel is invalid.
 * @retval FSP_ERR_IRQ_BSP_DISABLED       The IRQ associated with the activation source is not enabled in the BSP.
 * @retval FSP_ERR_ALREADY_OPEN           The control structure is already opened.
 * @retval FSP_ERR_UNSUPPORTED            A Selected setting is not supported by this API.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Open (transfer_ctrl_t * const p_api_ctrl, transfer_cfg_t const * const p_cfg)
{
    fsp_err_t err = FSP_SUCCESS;
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    err = r_dmac_w_b_open_parameter_checking(p_api_ctrl, p_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    dmac_w_b_instance_ctrl_t * p_ctrl   = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
    dmac_w_b_extended_cfg_t  * p_extend = (dmac_w_b_extended_cfg_t *) p_cfg->p_extend;

    p_ctrl->p_cfg = p_cfg;
    p_ctrl->p_reg = (DMA_Type *) DMAC_W_B_PRV_REG(p_extend->channel);

    /* Set callback and context pointers, if configured. */
    p_ctrl->p_callback        = p_extend->p_callback;
    p_ctrl->p_context         = p_extend->p_context;
    p_ctrl->p_callback_memory = NULL;

    /* Configure the transfer settings. */
    err = r_dmac_w_b_config_transfer_info(p_ctrl, p_cfg->p_info);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Mark driver as open by initializing "DMAC" in its ASCII equivalent.*/
    p_ctrl->open = DMAC_W_B_ID;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reconfigure the transfer with new transfer info.
 *
 * @param[in] p_api_ctrl            Pointer to transfer control block.
 * @param[in] p_info                Pointer to transfer info structure.
 *
 * @retval FSP_SUCCESS              Transfer is configured and will start when R_DMAC_W_B_Enable() is called.
 * @retval FSP_ERR_ASSERTION        An input parameter is invalid.
 * @retval FSP_ERR_UNSUPPORTED      A Selected setting is not supported by this API.
 * @retval FSP_ERR_NOT_OPEN         Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Reconfigure (transfer_ctrl_t * const p_api_ctrl, transfer_info_t * p_info)
{
    fsp_err_t err;
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;

#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
    err = r_dmac_w_b_reconfigure_parameter_checking(p_info);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Reconfigure the transfer settings. */
    err = r_dmac_w_b_config_transfer_info(p_ctrl, p_info);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reset transfer source and destination.
 *
 * @param[in] p_api_ctrl            Pointer to transfer control block.
 * @param[in] p_src                 Source address pointer.
 * @param[in] p_dest                Destination address pointer.
 * @param[in] num_transfers         Transfer length.
 *
 * @retval FSP_SUCCESS              DMA channel is successfully activated for transfer after the
 *                                  source pointer,destination pointer and transfer length is reset.
 * @retval FSP_ERR_ASSERTION        An input parameter is invalid.
 * @retval FSP_ERR_UNSUPPORTED      A Selected setting is not supported by this API.
 * @retval FSP_ERR_NOT_OPEN         Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Reset (transfer_ctrl_t * const p_api_ctrl,
                            void const * volatile   p_src,
                            void * volatile         p_dest,
                            uint16_t const          num_transfers)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(p_src);
    FSP_PARAMETER_NOT_USED(p_dest);
    FSP_PARAMETER_NOT_USED(num_transfers);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * If the mode is TRANSFER_START_MODE_SINGLE initiate a single transfer with software. If the mode is
 * TRANSFER_START_MODE_REPEAT continue triggering transfers until all of the transfers are completed.
 *
 * @retval FSP_ERR_UNSUPPORTED      This feature is not supported.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_SoftwareStart (transfer_ctrl_t * const p_api_ctrl, transfer_start_mode_t mode)
{
    FSP_PARAMETER_NOT_USED(mode);
#if BSP_FEATURE_DMAC_HAS_SOFTWARE_TRIGGER
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
 #if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    uint32_t reg_data = p_ctrl->p_reg->DMA_SW_TRIG_REQ_STATUS_REG;

    FSP_HARDWARE_REGISTER_WAIT(((reg_data >> p_extend->channel) & 1U), 0U);

    p_ctrl->p_reg->DMA_SET_SW_TRIG_REQ_REG |= (DMAC_W_B_SOFTWARE_START << p_extend->channel);

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    return FSP_ERR_UNSUPPORTED;
#endif
}

/*******************************************************************************************************************//**
 * Stop software transfers if they were started with TRANSFER_START_MODE_REPEAT.
 *
 * @retval FSP_ERR_UNSUPPORTED      This feature is not supported.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_SoftwareStop (transfer_ctrl_t * const p_api_ctrl)
{
#if BSP_FEATURE_DMAC_HAS_SOFTWARE_TRIGGER
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
 #if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    p_ctrl->p_reg->DMA_RESET_SW_TRIG_REQ_REG |= (DMAC_W_B_SOFTWARE_STOP << p_extend->channel);

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    return FSP_ERR_UNSUPPORTED;
#endif
}

/*******************************************************************************************************************//**
 * Enable a DMAC_W_B channel.
 *
 * Example:
 * @snippet r_dmac_w_b_example.c R_DMAC_W_B_Enable
 *
 * @param[in] p_api_ctrl            Pointer to transfer control block.
 *
 * @retval FSP_SUCCESS              DMAC_W_B channel activated successfully.
 * @retval FSP_ERR_ASSERTION        An input parameter is invalid.
 * @retval FSP_ERR_NOT_OPEN         Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Enable (transfer_ctrl_t * const p_api_ctrl)
{
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
    fsp_err_t err = r_dmac_w_b_channel_enable(p_ctrl);

    return err;
}

/*******************************************************************************************************************//**
 * Disable a DMAC_W_B channel.
 *
 * @param[in] p_api_ctrl            Pointer to transfer control block.
 *
 * @retval FSP_SUCCESS              DMAC_W_B channel disabled successfully.
 * @retval FSP_ERR_ASSERTION        An input parameter is invalid.
 * @retval FSP_ERR_NOT_OPEN         Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Disable (transfer_ctrl_t * const p_api_ctrl)
{
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
    p_ctrl->p_reg->DMA0_CTRL_REG_b.DMA_ON = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get driver specific information in the provided pointer.
 *
 * @param[in]  p_api_ctrl           Pointer to transfer control block.
 * @param[out] p_info               Pointer to driver specific transfer information.
 *
 * @retval FSP_SUCCESS              Information has been written to p_info.
 * @retval FSP_ERR_NOT_OPEN         Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 * @retval FSP_ERR_ASSERTION        An input parameter is invalid.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_InfoGet (transfer_ctrl_t * const p_api_ctrl, transfer_properties_t * const p_info)
{
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_info);
#endif

    p_info->block_count_remaining = 0U;
    p_info->block_count_max       = 0U;
    p_info->transfer_length_max   = DMAC_W_B_MAX_NORMAL_TRANSFER_LENGTH;

    uint32_t len_reg = p_ctrl->p_reg->DMA0_LEN_REG;
    uint32_t idx_reg = p_ctrl->p_reg->DMA0_IDX_REG;

    if ((len_reg == idx_reg) && (0U != len_reg))
    {
        p_info->transfer_length_remaining = 0U;
    }
    else
    {
        p_info->transfer_length_remaining = (len_reg + 1) - idx_reg;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * To update next transfer information without interruption during transfer.
 *
 * @retval FSP_ERR_UNSUPPORTED        This feature is not supported.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Reload (transfer_ctrl_t * const p_api_ctrl,
                             void const            * p_src,
                             void                  * p_dest,
                             uint32_t const          num_transfers)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(p_src);
    FSP_PARAMETER_NOT_USED(p_dest);
    FSP_PARAMETER_NOT_USED(num_transfers);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Updates the user callback with the option to provide memory for the callback argument structure.
 *
 * @param[in] p_api_ctrl                 Pointer to transfer control block.
 * @param[in] p_callback                 Function pointer to the callback function.
 * @param[in] p_context                  Pointer to context to be passed into callback function.
 * @param[in] p_callback_memory          Pointer to non-secure memory for callback abort.
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_IRQ_BSP_DISABLED     The IRQ associated with the activation source is not enabled in the BSP.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_CallbackSet (transfer_ctrl_t * const      p_api_ctrl,
                                  void (                     * p_callback)(dmac_callback_args_t *),
                                  void * const                 p_context,
                                  dmac_callback_args_t * const p_callback_memory)
{
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;

#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(p_callback);
    FSP_ERROR_RETURN(p_ctrl->open == DMAC_W_B_ID, FSP_ERR_NOT_OPEN);
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    FSP_ERROR_RETURN(p_extend->irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);
#endif
#if BSP_TZ_SECURE_BUILD

    /* Determine if the callback is secure or non-secure. */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    dmac_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                       CMSE_AU_NONSECURE);
    if (!callback_is_secure)
    {
        /* Non-secure callback: validate and require callback memory. */
        FSP_ERROR_RETURN(NULL != p_callback_memory_checked, FSP_ERR_NO_CALLBACK_MEMORY);

        p_ctrl->p_callback = (void (*)(dmac_callback_args_t *))
                             cmse_nsfptr_create(p_callback);
    }
    else
    {
        p_ctrl->p_callback = p_callback;
    }

    p_ctrl->p_callback_memory = p_callback_memory;
#else
    p_ctrl->p_callback = p_callback;
    FSP_PARAMETER_NOT_USED(p_callback_memory);
#endif

    p_ctrl->p_context = p_context;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable transfer and clean up internal data. Implements @ref transfer_api_t::close.
 *
 * @param[in]  p_api_ctrl        Pointer to transfer control block.
 *
 * @retval FSP_SUCCESS           Successful close.
 * @retval FSP_ERR_ASSERTION     An input parameter is invalid.
 * @retval FSP_ERR_NOT_OPEN      Handle is not initialized.Call R_DMAC_W_B_Open to initialize the control block.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Close (transfer_ctrl_t * const p_api_ctrl)
{
    dmac_w_b_instance_ctrl_t * p_ctrl = (dmac_w_b_instance_ctrl_t *) p_api_ctrl;
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    p_ctrl->p_reg->DMA0_CTRL_REG_b.DMA_ON = 0U;

    r_dmac_w_b_peripherals_unmap(p_ctrl);

    if (NULL != p_ctrl->p_callback)
    {
        r_dmac_w_b_irq_disable(p_ctrl);

        R_BSP_DMAC_ChannelInterruptsDisable(p_extend->channel);

#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
        gp_dmac_w_b_ctrls[p_extend->channel] = NULL;
#endif
    }

    /* Clear ID so control block can be reused. */
    p_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Temporarily freeze/unfreeze all channels of the DMAC_W_B controller.
 *
 * Example:
 * @snippet r_dmac_w_b_example.c R_DMAC_W_B_Freeze
 *
 * @param[in] freeze     Freeze/unfreeze request( true to freeze and false to unfreeze the DMAC_W_B channels).
 *
 * @retval FSP_SUCCESS   Successful freeze.
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Freeze (bool freeze)
{
    if (freeze)
    {
        R_BSP_PeripheralFreeze(BSP_FREEZE_PERIPHERAL_DMA);
    }
    else
    {
        R_BSP_PeripheralUnFreeze(BSP_FREEZE_PERIPHERAL_DMA);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup DMAC_W_B)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Write the transfer info to the hardware registers.
 *
 * @param[in] p_ctrl         Pointer to the instance control structure.
 * @param[in] p_info         Pointer to transfer info structure.
 *
 * @retval FSP_SUCCESS       Configuration of the transfer info is successful.
 * @retval FSP_ERR_ASSERTION DMAC_W_B channel is not secure channel number( channel 7 ) when the secure mode is enabled.
 **********************************************************************************************************************/
static fsp_err_t r_dmac_w_b_config_transfer_info (dmac_w_b_instance_ctrl_t * p_ctrl, transfer_info_t * p_info)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Disable the DMAC_W_B channel. */
    p_ctrl->p_reg->DMA0_CTRL_REG_b.DMA_ON = 0U;

    uint32_t a_inc = ((TRANSFER_ADDR_MODE_INCREMENTED == p_info->transfer_settings_word_b.src_addr_mode) ? 1 : 0);
    uint32_t b_inc = ((TRANSFER_ADDR_MODE_INCREMENTED == p_info->transfer_settings_word_b.dest_addr_mode) ? 1 : 0);

    /* Set DMAx_CTRL_REG with provided settings. */
    p_ctrl->p_reg->DMA0_CTRL_REG =
        ((uint32_t) p_info->transfer_settings_word_b.size << DMA_DMA0_CTRL_REG_BW_Pos) |
        ((uint32_t) p_extend->start_mode << DMA_DMA0_CTRL_REG_DREQ_MODE_Pos) |
        (a_inc << DMA_DMA0_CTRL_REG_AINC_Pos) |
        (b_inc << DMA_DMA0_CTRL_REG_BINC_Pos) |
        ((uint32_t) p_info->transfer_settings_word_b.mode << DMA_DMA0_CTRL_REG_CIRCULAR_Pos) |
        ((uint32_t) p_extend->channel_prio << DMA_DMA0_CTRL_REG_DMA_PRIO_Pos) |
        ((uint32_t) p_extend->idle_mode << DMA_DMA0_CTRL_REG_DMA_IDLE_Pos) |
        ((uint32_t) p_extend->init_mode << DMA_DMA0_CTRL_REG_DMA_INIT_Pos) |
        ((uint32_t) p_info->transfer_settings_word_b.burst_mode << DMA_DMA0_CTRL_REG_BURST_MODE_Pos) |

        /* Always enable bus error detection. */
        (DMA_DMA0_CTRL_REG_BUS_ERROR_DETECT_Msk);

    if (NULL != p_ctrl->p_callback)
    {
#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
        gp_dmac_w_b_ctrls[p_extend->channel] = p_ctrl;
#endif
        R_BSP_DMAC_ChannelInterruptsEnable(p_extend->channel);

        r_dmac_w_b_irq_enable(p_ctrl);
    }
    else
    {
        R_BSP_DMAC_ChannelInterruptsDisable(p_extend->channel);
    }

    if (BSP_DMAC_TRIG_NONE != p_extend->periph_trigger)
    {
        r_dmac_w_b_peripherals_map(p_ctrl);
    }

    if (R_BSP_DMAC_IsEdgeSensitiveTrigger(p_extend->periph_trigger))
    {
        p_ctrl->p_reg->DMA0_CTRL_REG_b.REQ_SENSE = 1U;
    }

    p_ctrl->p_reg->DMA0_A_START_REG = (uint32_t) p_info->p_src;
    p_ctrl->p_reg->DMA0_B_START_REG = (uint32_t) p_info->p_dest;

    if (p_extend->irq_num_of_trans > 0)
    {
        p_ctrl->p_reg->DMA0_INT_REG = (uint32_t) (p_extend->irq_num_of_trans - 1);
    }
    else
    {
        p_ctrl->p_reg->DMA0_INT_REG = (uint32_t) (p_info->length - 1);
    }

    p_ctrl->p_reg->DMA0_LEN_REG = (uint32_t) (p_info->length - 1);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable transfers for the channel.
 *
 * @param[in]  p_ctrl             Pointer to the instance control structure.
 *
 * @retval     FSP_SUCCESS        Successful enable.
 * @retval     FSP_ERR_ASSERTION  An input parameter is invalid.
 **********************************************************************************************************************/
static fsp_err_t r_dmac_w_b_channel_enable (dmac_w_b_instance_ctrl_t * p_ctrl)
{
#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE
    fsp_err_t err = r_dmac_w_b_enable_parameter_checking(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    p_ctrl->p_reg->DMA0_CTRL_REG_b.DMA_ON = 1U;

    return FSP_SUCCESS;
}

#if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1 || BSP_MCU_GROUP_RA6B2

/*******************************************************************************************************************//**
 * Set DMA MUX mapping for the requested channel / trigger combination.
 *
 * @param[in]  channel            DMA channel.
 * @param[in]  periph_trigger     The peripheral trigger to map on the DMAC_W_B channel.
 **********************************************************************************************************************/
static void r_dmac_w_b_dma_mux_reg_set (uint8_t channel, bsp_dmac_trig_t periph_trigger)
{
    uint8_t             mux_index          = (uint8_t) (channel / DMAC_W_B_PRV_MUX_CH_OFFSET);
    uint8_t             mux_sel            = (uint8_t) (channel % DMAC_W_B_PRV_MUX_CH_OFFSET);
    volatile uint32_t * p_dma_req_mux_regs = &DMA->DMA_REQ_MUX_REG;

    /* DMAC_W_B MUX registers are placed in the memory one after another.
     * We can access every MUX register as an array element. */

    p_dma_req_mux_regs[mux_index] = ((p_dma_req_mux_regs[mux_index] &
                                      ~(DMAC_W_B_PRV_MUX_SEL_MASK << (mux_sel * DMAC_W_B_PRV_MUX_SEL_BITS))) |
                                     ((uint32_t) periph_trigger << (mux_sel * DMAC_W_B_PRV_MUX_SEL_BITS)));
}

#endif

/*******************************************************************************************************************//**
 * Map DMAC_W_B channel to specific peripheral trigger.
 *
 * @param[in]  p_ctrl             Pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_dmac_w_b_peripherals_map (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;
    r_dmac_w_b_dma_mux_reg_set(p_extend->channel, p_extend->periph_trigger);
    FSP_CRITICAL_SECTION_EXIT;
}

/*******************************************************************************************************************//**
 * Disable peripheral mapping on the DMAC_W_B channel.
 *
 * @param[in]  p_ctrl            Pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_dmac_w_b_peripherals_unmap (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    FSP_CRITICAL_SECTION_DEFINE;

    FSP_CRITICAL_SECTION_ENTER;
    r_dmac_w_b_dma_mux_reg_set(p_extend->channel, BSP_DMAC_TRIG_NONE);
    FSP_CRITICAL_SECTION_EXIT;
}

#if DMAC_W_B_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Parameter checking of R_DMAC_W_B_Open.
 *
 * @param[in]   p_ctrl                    Pointer to the instance control structure.
 * @param[in]   p_cfg                     Pointer to transfer configuration structure. All elements of the structure
 *                                        must be set by user.
 *
 * @retval FSP_SUCCESS                    Input Parameters are valid.
 * @retval FSP_ERR_ASSERTION              An input parameter is invalid.
 * @retval FSP_ERR_IP_CHANNEL_NOT_PRESENT The configured channel is invalid.
 * @retval FSP_ERR_IRQ_BSP_DISABLED       Callback is not NULL but the DMAC_W_B IRQ is not enabled.
 * @retval FSP_ERR_ALREADY_OPEN           The control structure is already opened.
 * @retval FSP_ERR_UNSUPPORTED            A Selected setting is not supported by this API.
 **********************************************************************************************************************/
static fsp_err_t r_dmac_w_b_open_parameter_checking (dmac_w_b_instance_ctrl_t * const p_ctrl,
                                                     transfer_cfg_t const * const     p_cfg)
{
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DMAC_W_B_ID != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ASSERT(NULL != p_cfg);
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_cfg->p_extend;
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ASSERT(DMAC_W_B_PRV_CHANNEL_PRIO_HIGHEST >= p_extend->channel_prio);
    FSP_ERROR_RETURN(BSP_FEATURE_DMAC_MAX_CHANNEL > p_extend->channel, FSP_ERR_IP_CHANNEL_NOT_PRESENT);

    if (NULL != p_extend->p_callback)
    {
        FSP_ERROR_RETURN(p_extend->irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);
    }

    fsp_err_t err = r_dmac_w_b_reconfigure_parameter_checking(p_cfg->p_info);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Checks for errors in the transfer info structure.
 *
 * @param[in]   p_info              Pointer to the transfer info structure.
 *
 * @retval FSP_SUCCESS              The transfer info is valid.
 * @retval FSP_ERR_ASSERTION        A transfer info setting is invalid.
 * @retval FSP_ERR_UNSUPPORTED      A Selected setting is not supported by this API.
 **********************************************************************************************************************/
static fsp_err_t r_dmac_w_b_reconfigure_parameter_checking (transfer_info_t const * const p_info)
{
    FSP_ASSERT(NULL != p_info);
    FSP_ASSERT(0 < p_info->length);

    FSP_ERROR_RETURN((TRANSFER_ADDR_MODE_FIXED == p_info->transfer_settings_word_b.src_addr_mode) ||
                     (TRANSFER_ADDR_MODE_INCREMENTED == p_info->transfer_settings_word_b.src_addr_mode),
                     FSP_ERR_UNSUPPORTED);

    FSP_ERROR_RETURN((TRANSFER_ADDR_MODE_FIXED == p_info->transfer_settings_word_b.dest_addr_mode) ||
                     (TRANSFER_ADDR_MODE_INCREMENTED == p_info->transfer_settings_word_b.dest_addr_mode),
                     FSP_ERR_UNSUPPORTED);
 #ifndef BSP_MCU_GROUP_RA6B2
    FSP_ERROR_RETURN((TRANSFER_MODE_NORMAL == p_info->transfer_settings_word_b.mode) ||
                     (TRANSFER_MODE_REPEAT == p_info->transfer_settings_word_b.mode),
                     FSP_ERR_UNSUPPORTED);
 #endif

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Parameter checking for transfer configuration.
 *
 * @param[in]   p_ctrl                 Pointer to the instance control structure.
 *
 * @retval      FSP_SUCCESS            Alignment on source and destination pointers is valid.
 * @retval      FSP_ERR_ASSERTION      The current configuration is invalid.
 **********************************************************************************************************************/
static fsp_err_t r_dmac_w_b_enable_parameter_checking (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    FSP_ASSERT(0U == p_ctrl->p_reg->DMA0_CTRL_REG_b.DMA_ON);

    void const * p_src  = (void const *) p_ctrl->p_reg->DMA0_A_START_REG;
    void const * p_dest = (void const *) p_ctrl->p_reg->DMA0_B_START_REG;

    transfer_size_t size = (transfer_size_t) p_ctrl->p_reg->DMA0_CTRL_REG_b.BW;
    transfer_mode_t mode = (transfer_mode_t) p_ctrl->p_reg->DMA0_CTRL_REG_b.CIRCULAR;

    /* The source and destination pointers cannot be NULL. */
    FSP_ASSERT(NULL != p_src);
    FSP_ASSERT(NULL != p_dest);

    /* The source and destination pointers must be aligned to the transfer size. */

    FSP_ASSERT(0U == ((uint32_t) p_dest & DMAC_W_B_PRV_MASK_ALIGN_N_BYTES(size)));
    FSP_ASSERT(0U == ((uint32_t) p_src & DMAC_W_B_PRV_MASK_ALIGN_N_BYTES(size)));

    if (TRANSFER_MODE_REPEAT == mode)
    {
        FSP_ASSERT(1U == p_ctrl->p_reg->DMA0_CTRL_REG_b.DREQ_MODE);
    }

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * Enable IRQ for DMA channel.
 *
 * @param[in]  p_ctrl             Pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_dmac_w_b_irq_enable (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
    for (uint8_t ch = 0; BSP_FEATURE_DMAC_MAX_CHANNEL > ch; ch++)
    {
        if ((NULL != gp_dmac_w_b_ctrls[ch]) && (ch != p_extend->channel))
        {

            /* If we have registered channel previously,no need to enable DMA IRQ again. */
            return;
        }
    }
#endif

    R_BSP_IrqCfgEnable(p_extend->irq, p_extend->ipl, p_ctrl);
}

/*******************************************************************************************************************//**
 * Disable IRQ for DMA channel.
 *
 * @param[in]  p_ctrl             Pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_dmac_w_b_irq_disable (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
    for (uint8_t ch = 0; BSP_FEATURE_DMAC_MAX_CHANNEL > ch; ch++)
    {
        if ((NULL != gp_dmac_w_b_ctrls[ch]) && (ch != p_extend->channel))
        {

            /* It isn't last registered channel. No need to disable DMA IRQ just yet. */
            return;
        }
    }
#endif

    R_BSP_IrqDisable(p_extend->irq);
    R_FSP_IsrContextSet(p_extend->irq, NULL);
}

/*******************************************************************************************************************//**
 * Process interrupt on specific DMA channel.
 *
 * @param[in]  p_ctrl             Pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_dmac_w_b_interrupt_handle (dmac_w_b_instance_ctrl_t * const p_ctrl)
{
    dmac_w_b_extended_cfg_t * p_extend = (dmac_w_b_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    dmac_callback_args_t      args;
    dmac_callback_args_t      saved_args = {0};

    DMA->DMA_CLEAR_INT_REG = 1 << p_extend->channel;

    /* Call user callback with TrustZone security dispatch. */
    args.p_context = p_ctrl->p_context;

    dmac_callback_args_t * p_args_memory = p_ctrl->p_callback_memory;
    if (NULL == p_args_memory)
    {
        p_args_memory = &args;
    }
    else
    {
        /* Preserve callback arguments in case this interrupt nests another callback. */
        saved_args     = *p_args_memory;
        *p_args_memory = args;
    }

#if BSP_TZ_SECURE_BUILD
    if (cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* Invoke the non-secure callback through a non-secure function pointer. */
        dmac_w_b_prv_ns_callback p_ns_callback = (dmac_w_b_prv_ns_callback) p_ctrl->p_callback;
        p_ns_callback(p_args_memory);
    }
    else
    {
        /* Secure callback: invoke directly on the stack. */
        p_ctrl->p_callback(p_args_memory);
    }

#else
    p_ctrl->p_callback(p_args_memory);
#endif

    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this interrupt nested another callback. */
        *p_ctrl->p_callback_memory = saved_args;
    }
}

/*******************************************************************************************************************//**
 * Interrupt handler for generated interrupt of a DMAC_W_B channel.
 **********************************************************************************************************************/
void dmac_w_b_int_isr (void)
{
    /* Save context if RTOS is used. */
    FSP_CONTEXT_SAVE;

#if BSP_FEATURE_BSP_HAS_ICU || BSP_FEATURE_DMAC_HAS_SHARED_IRQ == 0
    IRQn_Type irq = R_FSP_CurrentIrqGet();

 #if BSP_FEATURE_BSP_HAS_ICU

    /* Clear IRQ to make sure it doesn't fire again after exiting. */
    R_BSP_IrqStatusClear(irq);
 #endif
#endif

#if BSP_FEATURE_DMAC_HAS_SHARED_IRQ
    uint32_t channel_interrupts = DMA->DMA_INT_STATUS_REG;

    /* Go over all the DMA channels. Check for interrupt events. */
    for (uint8_t ch = 0;
         0 != channel_interrupts && BSP_FEATURE_DMAC_MAX_CHANNEL > ch;
         channel_interrupts >>= 1, ch++)
    {
        if (0 != (channel_interrupts & 1))
        {
            if (NULL != gp_dmac_w_b_ctrls[ch])
            {
                r_dmac_w_b_interrupt_handle(gp_dmac_w_b_ctrls[ch]);
            }
        }
    }

#else

    /* Handle interrupt for a channel associated with received IRQn. */
    dmac_w_b_instance_ctrl_t * p_ctrl = R_FSP_IsrContextGet(irq);

    r_dmac_w_b_interrupt_handle(p_ctrl);
#endif

    /* Restore context if RTOS is used. */
    FSP_CONTEXT_RESTORE;
}
