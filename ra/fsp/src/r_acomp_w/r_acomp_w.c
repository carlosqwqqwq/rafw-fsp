/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include "bsp_api.h"
#include "r_acomp_w_cfg.h"
#include "r_acomp_w.h"

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define ACOMP_W_OPEN    (0x434d5057U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * acomp_w_prv_ns_callback)(comparator_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile acomp_w_prv_ns_callback)(comparator_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void acomp_w_hardware_initialize(acomp_w_instance_ctrl_t * const p_instance_ctrl);

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
void comp_w_int_isr(void);

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* ACOMP_W Implementation of comparator interface. */
const comparator_api_t g_comparator_on_acomp_w =
{
    .open         = R_ACOMP_W_Open,
    .outputEnable = R_ACOMP_W_OutputEnable,
    .infoGet      = R_ACOMP_W_InfoGet,
    .statusGet    = R_ACOMP_W_StatusGet,
    .close        = R_ACOMP_W_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup ACOMP_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configures the comparator and starts operation. Implements @ref comparator_api_t::open().
 *
 * Comparator inputs must be configured in the application code prior to calling this function.
 *
 * @retval FSP_SUCCESS                    Open successful.
 * @retval FSP_ERR_ASSERTION              An input pointer is NULL
 * @retval FSP_ERR_INVALID_ARGUMENT       p_cfg->p_callback is not NULL, but ISR is not enabled. ISR must be enabled to
 *                                        use callback function.
 * @retval FSP_ERR_ALREADY_OPEN           The control block is already open or the hardware lock is taken.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_Open (comparator_ctrl_t * const p_ctrl, comparator_cfg_t const * const p_cfg)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

#if ACOMP_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_instance_ctrl);

    /* Verify the control block has not already been initialized. */
    FSP_ERROR_RETURN(ACOMP_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);

    /* Callback should not be NULL when interrupt is configured */
    if (p_cfg->irq >= 0)
    {
        FSP_ERROR_RETURN(BSP_IRQ_DISABLED != p_cfg->ipl, FSP_ERR_INVALID_ARGUMENT);
        FSP_ASSERT(NULL != p_cfg->p_callback);
    }
#endif

    /* Save the configuration  */
    p_instance_ctrl->p_cfg = p_cfg;

    /* TrustZone: Initialize callback memory pointer for non-secure callbacks */
    p_instance_ctrl->p_callback_memory = NULL;

#if ACOMP_W_CFG_PARAM_CHECKING_ENABLE
    acomp_w_extended_cfg_t * p_extend = (acomp_w_extended_cfg_t *) p_instance_ctrl->p_cfg->p_extend;

    /* Check vref scaler is not out of range */
    FSP_ASSERT(p_extend->vref_scaler <= ACOMP_W_VREF_SCALER_MAX);
#endif

    /* Disable Output at initialization */
    p_instance_ctrl->output_enabled = 0U;

    /* Configure interrupt priority. The interrupt is disabled until @ref comparator_api_t::outputEnable() is called. */
    if (p_instance_ctrl->p_cfg->irq >= 0)
    {
        R_BSP_IrqCfg(p_instance_ctrl->p_cfg->irq, p_cfg->ipl, p_instance_ctrl);
    }

    /*
     * Interrupts are enabled as configured in R_ACOMP_W_OutputEnable() because they should only be enabled
     * after the stabilization wait time has elapsed.
     */
    acomp_w_hardware_initialize(p_instance_ctrl);

    /* Mark the control block as open */
    p_instance_ctrl->open = ACOMP_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provides the minimum stabilization wait time in microseconds. Implements @ref comparator_api_t::infoGet().
 *
 * @retval  FSP_SUCCESS                Information stored in p_info.
 * @retval  FSP_ERR_ASSERTION          An input pointer was NULL.
 * @retval  FSP_ERR_NOT_OPEN           Instance control block is not open.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_InfoGet (comparator_ctrl_t * const p_ctrl, comparator_info_t * const p_info)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

    /* Perform parameter checking  */
#if (1 == ACOMP_W_CFG_PARAM_CHECKING_ENABLE)

    /* Verify the pointers are not NULL and ensure the ACOMP_W is already open. */
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_info);
    FSP_ERROR_RETURN(ACOMP_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif

    /* Provide the minimum stabilization time. */
    p_info->min_stabilization_wait_us = BSP_FEATURE_ACOMP_W_MIN_WAIT_TIME_US;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enables the comparator output, which can be polled using @ref comparator_api_t::statusGet(). Also enables
 * interrupts as configured during @ref comparator_api_t::open(). Implements @ref comparator_api_t::outputEnable().
 *
 * @retval  FSP_SUCCESS                Comparator output is enabled.
 * @retval  FSP_ERR_ASSERTION          An input pointer was NULL.
 * @retval  FSP_ERR_NOT_OPEN           Instance control block is not open.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_OutputEnable (comparator_ctrl_t * const p_ctrl)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

#if (1 == ACOMP_W_CFG_PARAM_CHECKING_ENABLE)

    /* Verify the pointers are not NULL and ensure the ACOMP_W is already open. */
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ACOMP_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Enable interrupt. */
    if (p_instance_ctrl->p_cfg->irq >= 0)
    {
        ACOMP->ACOMP_CTRL_REG_b.ACOMP_IRQ_ENABLE = 1U;
        R_BSP_IrqEnable(p_instance_ctrl->p_cfg->irq);
    }

    p_instance_ctrl->output_enabled = 1U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provides the operating status of the comparator. Implements @ref comparator_api_t::statusGet().
 *
 * @retval  FSP_SUCCESS                Operating status of the comparator is provided in p_status.
 * @retval  FSP_ERR_ASSERTION          An input pointer was NULL.
 * @retval  FSP_ERR_NOT_OPEN           Instance control block is not open.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_StatusGet (comparator_ctrl_t * const p_ctrl, comparator_status_t * const p_status)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

#if (1 == ACOMP_W_CFG_PARAM_CHECKING_ENABLE)

    /* Verify the pointers are not NULL and ensure the ACOMP_W is already open. */
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(ACOMP_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    uint8_t state = 0;

    if (0U == p_instance_ctrl->output_enabled)
    {
        p_status->state = COMPARATOR_STATE_OUTPUT_DISABLED;
    }
    else
    {
        /* Read the operating status of the comparator. */
        state           = ACOMP->ACOMP_STATUS_REG_b.ACOMP_IN;
        p_status->state = (comparator_state_t) state;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Configures the comparator's power mode.
 *
 * @retval  FSP_SUCCESS                Instance control block closed successfully.
 * @retval  FSP_ERR_ASSERTION          An input pointer was NULL.
 * @retval  FSP_ERR_NOT_OPEN           Instance control block is not open.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_PowerModeSet (comparator_ctrl_t * const p_ctrl, bool const lp_mode)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

#if (1 == ACOMP_W_CFG_PARAM_CHECKING_ENABLE)

    /* Verify the pointers are not NULL and ensure the ACOMP_W is already open. */
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ACOMP_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif

    ACOMP->ACOMP_CTRL_REG_b.ACOMP_CFG_SLP = lp_mode;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops the comparator. Implements @ref comparator_api_t::close().
 *
 * @retval  FSP_SUCCESS                Instance control block closed successfully.
 * @retval  FSP_ERR_ASSERTION          An input pointer was NULL.
 * @retval  FSP_ERR_NOT_OPEN           Instance control block is not open.
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_Close (comparator_ctrl_t * p_ctrl)
{
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) p_ctrl;

    /* Perform parameter checking*/
#if (1 == ACOMP_W_CFG_PARAM_CHECKING_ENABLE)

    /* Verify the pointers are not NULL and ensure the ACMPLP is already open. */
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ACOMP_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Stop the comparator and disable output to VCOUT. */
    ACOMP->ACOMP_SETTLE_REG = ACOMP_W_DEFAULT_SETTLING_TIME;
    ACOMP->ACOMP_CTRL_REG   = 0U;

    /* Disable interrupt. */
    if (p_instance_ctrl->p_cfg->irq >= 0)
    {
        R_BSP_IrqDisable(p_instance_ctrl->p_cfg->irq);
        R_FSP_IsrContextSet(p_instance_ctrl->p_cfg->irq, NULL);
    }

    /* Mark driver as closed   */
    p_instance_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup ACMPLP)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Performs hardware initialization of the ACOMP_W.
 *
 * @param[in]  p_instance_ctrl        Instance control block.
 **********************************************************************************************************************/
static void acomp_w_hardware_initialize (acomp_w_instance_ctrl_t * const p_instance_ctrl)
{
    /* Save pointer to extended configuration structure. */
    acomp_w_extended_cfg_t * p_extend = (acomp_w_extended_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
    uint32_t                 ctrl_reg = 0U;

    /* Set inverting and non-inverting comparator inputs. */
    FSP_REG_VAR_FIELD_SET(ACOMP, ACOMP_CTRL_REG, ACOMP_SEL_P, ctrl_reg, p_extend->gpio_channel);
    FSP_REG_VAR_FIELD_SET(ACOMP, ACOMP_CTRL_REG, ACOMP_SEL_M, ctrl_reg, p_extend->reference_voltage);

    /* Vref Scaler only applies when scaled reference_voltage is used.  */
    if (ACOMP_W_REFERENCE_INTERNAL_SCALED == p_extend->reference_voltage)
    {
        FSP_REG_VAR_FIELD_SET(ACOMP, ACOMP_CTRL_REG, ACOMP_SCALAR_VREF, ctrl_reg, p_extend->vref_scaler);
    }

    FSP_REG_VAR_FIELD_SET(ACOMP, ACOMP_CTRL_REG, ACOMP_TRIG_MODE, ctrl_reg, p_instance_ctrl->p_cfg->trigger);
    FSP_REG_VAR_FIELD_SET(ACOMP, ACOMP_CTRL_REG, ACOMP_ENABLE, ctrl_reg, 1U);

    ACOMP->ACOMP_SETTLE_REG = p_extend->settling_time;
    ACOMP->ACOMP_CTRL_REG   = ctrl_reg;
}

/*******************************************************************************************************************//**
 * Comparator interrupt
 **********************************************************************************************************************/
void comp_w_int_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type                 irq             = R_FSP_CurrentIrqGet();
    acomp_w_instance_ctrl_t * p_instance_ctrl = (acomp_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    /* Clear the IR flag in the ICU */
    R_BSP_IrqStatusClear(irq);

    /* Call user callback if one was provided. */
    if (p_instance_ctrl->p_cfg->p_callback)
    {
        comparator_callback_args_t args;

        args.channel   = p_instance_ctrl->p_cfg->channel;
        args.p_context = p_instance_ctrl->p_cfg->p_context;

        /* TrustZone: Handle secure and non-secure callbacks */
#if BSP_TZ_SECURE_BUILD
        if (cmse_is_nsfptr((void *) p_instance_ctrl->p_cfg->p_callback))
        {
            /* Non-secure callback: invoke via callback memory */
            acomp_w_prv_ns_callback ns_callback = 
                (acomp_w_prv_ns_callback) cmse_nsfptr_create(p_instance_ctrl->p_cfg->p_callback);
            if (p_instance_ctrl->p_callback_memory != NULL)
            {
                *p_instance_ctrl->p_callback_memory = args;
                ns_callback(p_instance_ctrl->p_callback_memory);
            }
        }
        else
        {
            /* Secure callback: invoke directly from stack */
            p_instance_ctrl->p_cfg->p_callback(&args);
        }
#else
        /* Non-secure environment: invoke callback directly */
        p_instance_ctrl->p_cfg->p_callback(&args);
#endif
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}
