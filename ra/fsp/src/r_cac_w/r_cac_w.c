/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_cac_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "CACW" in ASCII, used to determine if channel is open. */
#define CAC_W_OPEN    (0x43414357ULL)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * cac_w_prv_ns_callback)(cac_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile cac_w_prv_ns_callback)(cac_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

static void          r_cac_w_hw_configure(cac_w_instance_ctrl_t * const p_instance_ctrl);
__STATIC_INLINE void r_cac_w_cfg_reset(void);

void r_cac_w_clk_calibration_isr(void);

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* CAC_W Implementation. */
const cac_api_t g_cac_on_cac_w =
{
    .open             = R_CAC_W_Open,
    .startMeasurement = R_CAC_W_StartMeasurement,
    .stopMeasurement  = R_CAC_W_StopMeasurement,
    .read             = R_CAC_W_Read,
    .callbackSet      = R_CAC_W_CallbackSet,
    .close            = R_CAC_W_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup CAC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * The Open function configures the CAC_W based on the provided user configuration settings.
 *
 * @retval     FSP_SUCCESS               CAC_W is available and available for measurement(s).
 * @retval     FSP_ERR_ASSERTION         An argument is invalid.
 * @retval     FSP_ERR_ALREADY_OPEN      The CAC_W has already been opened.
 * @retval     FSP_ERR_UNSUPPORTED       Measurement overflow and frequency error interrupts are not supported.
 *
 * @note       There is only a single CAC_W peripheral.
 * @warning    If cac_ref_clock.clock == CAC_W_CLOCK_SOURCE_EXTERNAL, the measurement clock is not used,
 *             and the peripheral operates for a single measurement cycle. The value returned by R_CAC_W_Read()
 *             is the number of clock cycles of DIVN counted during a single positive pulse of the external
 *             reference clock source used.
 *             The external clock source must be applied to a pin with a PID equal to IOPORT_PERIPHERAL_UART_RX.
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_Open (cac_ctrl_t * const p_ctrl, cac_cfg_t const * const p_cfg)
{
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;

#if (CAC_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(CAC_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);

    FSP_ASSERT(CAC_CLOCK_SOURCE_EXTERNAL != p_cfg->cac_meas_clock.clock);

    if (CAC_CLOCK_SOURCE_EXTERNAL == p_cfg->cac_ref_clock.clock)
    {
        cac_w_extended_cfg_t const * p_extend = p_cfg->p_extend;
        FSP_ASSERT(1 == p_extend->msr_cycles);
    }

    if (p_cfg->p_callback)
    {
        FSP_ASSERT(FSP_INVALID_VECTOR != p_cfg->mendi_irq);
        FSP_ASSERT(BSP_IRQ_DISABLED != p_cfg->mendi_ipl);
    }

    FSP_ERROR_RETURN(FSP_INVALID_VECTOR == p_cfg->ovfi_irq, FSP_ERR_UNSUPPORTED);
    FSP_ERROR_RETURN(BSP_IRQ_DISABLED == p_cfg->ovfi_ipl, FSP_ERR_UNSUPPORTED);
    FSP_ERROR_RETURN(FSP_INVALID_VECTOR == p_cfg->ferri_irq, FSP_ERR_UNSUPPORTED);
    FSP_ERROR_RETURN(BSP_IRQ_DISABLED == p_cfg->ferri_ipl, FSP_ERR_UNSUPPORTED);
#endif

    p_instance_ctrl->p_cfg = p_cfg;

    /* Set callback and context pointers, if configured */
    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;

    /* Configure the CAC_W per the configuration. */
    r_cac_w_hw_configure(p_instance_ctrl);

    /* Mark driver as open by initializing it to "CAC_W" - its ASCII equivalent. */
    p_instance_ctrl->open = CAC_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Start the CAC_W measurement process.
 *
 * @retval     FSP_SUCCESS        CAC_W measurement started.
 * @retval     FSP_ERR_ASSERTION  NULL provided for p_instance_ctrl or p_cfg.
 * @retval     FSP_ERR_NOT_OPEN   R_CAC_W_Open() has not been successfully called.
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_StartMeasurement (cac_ctrl_t * const p_ctrl)
{
#if (CAC_W_CFG_PARAM_CHECKING_ENABLE == 1)
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN((CAC_W_OPEN == p_instance_ctrl->open), FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    ANAMISC->CLK_CAL_IRQ_REG = 1U;

    /* Start CAC_W measurement. */
    ANAMISC->CLK_REF_SEL_REG_b.REF_CAL_START = 1U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stop the CAC_W measurement process.
 *
 * @warning    The CAC_W measurement process cannot be stopped when started RAFW devices.
 *             A call to this API only disables the IRQ associated with the end of the CAC_W measurement.
 *
 * @retval     FSP_SUCCESS          CAC_W measurent end IRQ disabled.
 * @retval     FSP_ERR_ASSERTION    NULL pointer provided for p_ctrl.
 * @retval     FSP_ERR_NOT_OPEN     R_CAC_W_Open() has not been successfully called.
 * @retval     FSP_ERR_UNSUPPORTED  ! NOT APPLICABLE in DA1469x Devices !
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_StopMeasurement (cac_ctrl_t * const p_ctrl)
{
#if (CAC_W_CFG_PARAM_CHECKING_ENABLE == 1)
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN((CAC_W_OPEN == p_instance_ctrl->open), FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* CAC_W measurement will be completed, but no interrupt will be triggered. */
    ANAMISC->CLK_CAL_IRQ_REG = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Read and return the CAC_W status and counter registers.
 *
 * @retval     FSP_SUCCESS            CAC_W read successful.
 * @retval     FSP_ERR_ASSERTION      An argument is NULL.
 * @retval     FSP_ERR_NOT_OPEN       R_CAC_W_Open() has not been successfully called.
 * @retval     FSP_ERR_IN_USE         Measurement operation has not been completed yet.
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_Read (cac_ctrl_t * const p_ctrl, uint32_t * const p_counter)
{
#if (CAC_W_CFG_PARAM_CHECKING_ENABLE == 1)
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_counter);
    FSP_ERROR_RETURN((CAC_W_OPEN == p_instance_ctrl->open), FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    if (1U == ANAMISC->CLK_REF_SEL_REG_b.REF_CAL_START)
    {

        /* Measurement operation is not finished yet. */
        return FSP_ERR_IN_USE;
    }

    /* Read the CAC_W count buffer. */
    *p_counter = ANAMISC->CLK_REF_VAL_REG;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the user callback with the option to provide memory for the callback argument structure.
 * Implements @ref cac_api_t::callbackSet.
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 * @retval  FSP_ERR_UNSUPPORTED          ! NOT APPLICABLE in DA1469x Devices !
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_CallbackSet (cac_ctrl_t * const          p_ctrl,
                               void (                    * p_callback)(cac_callback_args_t *),
                               void * const                p_context,
                               cac_callback_args_t * const p_callback_memory)
{
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;

#if CAC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_instance_ctrl);
    FSP_ASSERT(p_callback);
    FSP_ERROR_RETURN(CAC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    cac_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    /* Store callback and context */
    p_instance_ctrl->p_callback = callback_is_secure ? p_callback :
                                  (void (*)(cac_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_instance_ctrl->p_callback = p_callback;
#endif
    p_instance_ctrl->p_context         = p_context;
    p_instance_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Release any resources that were allocated by the Open() or any subsequent CAC_W operations.
 *
 * @retval     FSP_SUCCESS        Successful close.
 * @retval     FSP_ERR_ASSERTION  NULL pointer provided for p_ctrl.
 * @retval     FSP_ERR_NOT_OPEN   R_CAC_W_Open() has not been successfully called.
 **********************************************************************************************************************/
fsp_err_t R_CAC_W_Close (cac_ctrl_t * const p_ctrl)
{
    cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) p_ctrl;
#if (CAC_W_CFG_PARAM_CHECKING_ENABLE == 1)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN((CAC_W_OPEN == p_instance_ctrl->open), FSP_ERR_NOT_OPEN);
#endif

    /* Disable interrupts in NVIC. */
    if (FSP_INVALID_VECTOR != p_instance_ctrl->p_cfg->mendi_irq)
    {
        R_BSP_IrqDisable(p_instance_ctrl->p_cfg->mendi_irq);
        R_FSP_IsrContextSet(p_instance_ctrl->p_cfg->mendi_irq, NULL);
    }

    /* Wait for current measurement to complete. */
    FSP_HARDWARE_REGISTER_WAIT(ANAMISC->CLK_REF_SEL_REG_b.REF_CAL_START, 0);

    /* Reset the configuration of CAC_W to the default values. */
    r_cac_w_cfg_reset();

    ANAMISC->CLK_CAL_IRQ_REG = 0;

    p_instance_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup CAC_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Write the configuration to CAC_W registers.
 * @param[in]  p_instance_ctrl  A pointer to the instance control structure.
 **********************************************************************************************************************/
static void r_cac_w_hw_configure (cac_w_instance_ctrl_t * const p_instance_ctrl)
{
    cac_cfg_t const            * p_cfg    = p_instance_ctrl->p_cfg;
    cac_w_extended_cfg_t const * p_extend = p_cfg->p_extend;

    /* Clock measurement must initially be disabled. */
    FSP_HARDWARE_REGISTER_WAIT(ANAMISC->CLK_REF_SEL_REG_b.REF_CAL_START, 0);

    /* Configure number of clock cycles for measurement. */
    ANAMISC->CLK_REF_CNT_REG = p_extend->msr_cycles;

    uint32_t meas_clock_masked;

    if (CAC_CLOCK_SOURCE_EXTERNAL == p_cfg->cac_ref_clock.clock)
    {
        /* Refer to Calibration Circuit specification. In this case, CAL_CLK_SEL selects the measurement clock. */
        meas_clock_masked = (((uint32_t) p_cfg->cac_meas_clock.clock << ANAMISC_CLK_REF_SEL_REG_CAL_CLK_SEL_Pos) &
                             ANAMISC_CLK_REF_SEL_REG_CAL_CLK_SEL_Msk);

        ANAMISC->CLK_REF_SEL_REG = meas_clock_masked | (1U << ANAMISC_CLK_REF_SEL_REG_EXT_CNT_EN_SEL_Pos);
    }
    else
    {
        uint32_t ref_clock_masked;

        meas_clock_masked = (((uint32_t) p_cfg->cac_meas_clock.clock << ANAMISC_CLK_REF_SEL_REG_REF_CLK_SEL_Pos) &
                             ANAMISC_CLK_REF_SEL_REG_REF_CLK_SEL_Msk);

        ref_clock_masked =
            (((uint32_t) p_cfg->cac_ref_clock.clock << ANAMISC_CLK_REF_SEL_REG_CAL_CLK_SEL_Pos) &
             ANAMISC_CLK_REF_SEL_REG_CAL_CLK_SEL_Msk);

        ANAMISC->CLK_REF_SEL_REG = meas_clock_masked | ref_clock_masked;
    }

    if (FSP_INVALID_VECTOR != p_instance_ctrl->p_cfg->mendi_irq)
    {
        /* Enable the measurement end interrupt. */
        R_BSP_IrqCfgEnable(p_cfg->mendi_irq, p_cfg->mendi_ipl, p_instance_ctrl);
    }
}

/*******************************************************************************************************************//**
 * Reset configuration of CAC_W back to the default values.
 **********************************************************************************************************************/
__STATIC_INLINE void r_cac_w_cfg_reset (void)
{
    ANAMISC->CLK_REF_CNT_REG = 0U;
    ANAMISC->CLK_REF_SEL_REG = 0U;
}

/*******************************************************************************************************************//**
 * Generic routine for handling all of the CAC_W interrupts.
 **********************************************************************************************************************/
void r_cac_w_clk_calibration_isr (void)
{
    IRQn_Type irq = R_FSP_CurrentIrqGet();
    volatile cac_w_instance_ctrl_t * p_instance_ctrl = (cac_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    if (NULL != p_instance_ctrl->p_callback)
    {
        /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
         * stored in non-secure memory so they can be accessed by a non-secure callback function. */
        cac_callback_args_t   args;
        cac_callback_args_t * p_args = p_instance_ctrl->p_callback_memory;
        if (NULL == p_args)
        {
            /* Store on stack */
            p_args = &args;
        }
        else
        {
            /* Save current arguments on the stack in case this is a nested interrupt. */
            args = *p_args;
        }

        p_args->event     = CAC_EVENT_MEASUREMENT_COMPLETE;
        p_args->p_context = p_instance_ctrl->p_context;

#if BSP_TZ_SECURE_BUILD

        /* p_callback can point to a secure function or a non-secure function. */
        if (!cmse_is_nsfptr(p_instance_ctrl->p_callback))
        {
            /* If p_callback is secure, then the project does not need to change security state. */
            p_instance_ctrl->p_callback(p_args);
        }
        else
        {
            /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
            cac_w_prv_ns_callback p_callback = (cac_w_prv_ns_callback) (p_instance_ctrl->p_callback);
            p_callback(p_args);
        }

#else

        /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
        p_instance_ctrl->p_callback(p_args);
#endif

        if (NULL != p_instance_ctrl->p_callback_memory)
        {
            /* Restore callback memory in case this is a nested interrupt. */
            *p_instance_ctrl->p_callback_memory = args;
        }
    }

    R_BSP_IrqStatusClear(irq);
}
