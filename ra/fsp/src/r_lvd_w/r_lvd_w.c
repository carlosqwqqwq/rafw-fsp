/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "r_lvd_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "LVDW" in ASCII, used to determine if the channel is open. */
#define LVD_W_OPENED    (0x4C564457U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * lvd_w_prv_ns_callback)(lvd_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile lvd_w_prv_ns_callback)(lvd_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

static void r_lvd_w_bod_configure(lvd_w_instance_ctrl_t * p_ctrl);
static void r_lvd_w_vbatmon_configure(lvd_w_instance_ctrl_t * p_ctrl);

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/

static void lvd_w_common_isr_handler(lvd_w_instance_ctrl_t * p_ctrl);
static void lvd_w_nmi_handler(bsp_grp_irq_t irq);
void        lvd_w_vbatmon_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Stored context for NMI handler. */
static lvd_w_instance_ctrl_t * gp_ctrl = NULL;

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* Instance of low voltage detection peripheral driver interface. */
const lvd_api_t g_lvd_on_lvd_w =
{
    .open        = R_LVD_W_Open,
    .statusGet   = R_LVD_W_StatusGet,
    .statusClear = R_LVD_W_StatusClear,
    .close       = R_LVD_W_Close,
    .callbackSet = R_LVD_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup LVD_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize the VBAT monitor via the LVD API.
 *
 * Configures the VBATMON peripheral and, if requested, the VBAT analog comparator
 * in BOD_CTRL_REG.
 *
 * Implements @ref lvd_api_t::open.
 *
 * @retval FSP_SUCCESS               VBAT monitor initialised successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl or p_cfg is NULL.
 * @retval FSP_ERR_ALREADY_OPEN      Driver is already open.
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_Open (lvd_ctrl_t * const p_api_ctrl, lvd_cfg_t const * const p_cfg)
{
    lvd_w_instance_ctrl_t * p_ctrl = (lvd_w_instance_ctrl_t *) p_api_ctrl;

#if LVD_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(p_cfg->irq >= 0);
    FSP_ERROR_RETURN(LVD_W_OPENED != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    /* Store configuration. */
    p_ctrl->p_cfg             = p_cfg;
    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_context         = p_cfg->p_context;
    p_ctrl->p_callback_memory = NULL;

    /* Store control structure so it can be accessed from NMI handler. */
    gp_ctrl = p_ctrl;

    /* Configure VBAT analog comparator in BOD_CTRL_REG (PMU_ANA). */
    r_lvd_w_bod_configure(p_ctrl);

    /* Configure the VBATMON peripheral. */
    r_lvd_w_vbatmon_configure(p_ctrl);

    /* Enable interrupt if requested. */
    if (LVD_RESPONSE_INTERRUPT == p_ctrl->p_cfg->detection_response)
    {
        R_BSP_IrqCfgEnable(p_cfg->irq, p_cfg->monitor_ipl, p_ctrl);
    }

    /* Mark driver as open. */
    p_ctrl->open = LVD_W_OPENED;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current status of the VBAT monitor.
 *
 * Implements @ref lvd_api_t::statusGet.
 *
 * @retval FSP_SUCCESS               Status retrieved successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl or p_lvd_status is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 *
 * @note When voltage_slope is configured as LVD_VOLTAGE_SLOPE_BOTH, current_state is always set to
 * LVD_CURRENT_STATE_BELOW_THRESHOLD.
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_StatusGet (lvd_ctrl_t * const p_api_ctrl, lvd_status_t * p_lvd_status)
{
    lvd_w_instance_ctrl_t * p_ctrl = (lvd_w_instance_ctrl_t *) p_api_ctrl;

#if LVD_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_lvd_status);
    FSP_ERROR_RETURN(LVD_W_OPENED == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Latched crossing detection flag. */
    p_lvd_status->crossing_detected = (lvd_threshold_crossing_t) VBATMON->VBATMON_STAT_REG_b.VBATMON_IRQ_STAT;

    /* Instantaneous comparator output. */
    if (LVD_VOLTAGE_SLOPE_RISING == p_ctrl->p_cfg->voltage_slope)
    {
        p_lvd_status->current_state = LVD_CURRENT_STATE_ABOVE_THRESHOLD;
    }
    else
    {
        p_lvd_status->current_state = LVD_CURRENT_STATE_BELOW_THRESHOLD;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Clear the latched crossing-detected status.
 *
 * Implements @ref lvd_api_t::statusClear.
 *
 * @retval FSP_SUCCESS               Status cleared.
 * @retval FSP_ERR_ASSERTION         p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_StatusClear (lvd_ctrl_t * const p_api_ctrl)
{
    lvd_w_instance_ctrl_t * p_ctrl = (lvd_w_instance_ctrl_t *) p_api_ctrl;

#if LVD_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(LVD_W_OPENED == p_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Write 1 to clear the VBATMON_IRQ_STAT. */
    VBATMON->VBATMON_CTRL_REG_b.VBATMON_CLEAR_IRQ_STAT = 1U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Update the callback function and context for the VBAT monitor.
 *
 * Implements @ref lvd_api_t::callbackSet.
 *
 * @retval FSP_SUCCESS               Callback set successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl or p_callback is NULL.
 * @retval FSP_ERR_INVALID_POINTER   p_context is not in non-secure memory when p_callback is non-secure.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_CallbackSet (lvd_ctrl_t * const          p_api_ctrl,
                               void (                    * p_callback)(lvd_callback_args_t *),
                               void * const                p_context,
                               lvd_callback_args_t * const p_callback_memory)
{
    lvd_w_instance_ctrl_t * p_ctrl = (lvd_w_instance_ctrl_t *) p_api_ctrl;

#if LVD_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(LVD_W_OPENED == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback. */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure. */
    lvd_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }
#endif

    /* Store callback and context. */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(lvd_callback_args_t *))cmse_nsfptr_create(p_callback);
    p_ctrl->p_context = p_context;
#else
    p_ctrl->p_callback = p_callback;
#endif
#if !BSP_TZ_SECURE_BUILD
    p_ctrl->p_context = p_context;
#endif
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Close the VBAT monitor driver, disable the VBATMON peripheral and VBAT comparator.
 *
 * Implements @ref lvd_api_t::close.
 *
 * @retval FSP_SUCCESS               Driver closed.
 * @retval FSP_ERR_ASSERTION         p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_Close (lvd_ctrl_t * const p_api_ctrl)
{
    lvd_w_instance_ctrl_t * p_ctrl = (lvd_w_instance_ctrl_t *) p_api_ctrl;

#if LVD_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(LVD_W_OPENED == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Disable VBATMON interrupt. */
    if (LVD_RESPONSE_INTERRUPT == p_ctrl->p_cfg->detection_response)
    {
        R_BSP_IrqDisable(p_ctrl->p_cfg->irq);
    }

    /* Disable VBATMON peripheral. */
    VBATMON->VBATMON_CTRL_REG = VBATMON_VBATMON_CTRL_REG_VBATMON_CLEAR_IRQ_STAT_Msk;

    /* Mask BOD POR. */
    bsp_bod_vbat_comparator_mask();

    /* A stabilization delay is required between the mask and disable sequence.
     * Otherwise, an unintended POR may be triggered. */
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);

    /* Disable analog comparator. */
    bsp_bod_vbat_comparator_disable();

    p_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/** @} (end addtogroup LVD_W) */

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configure the BOD peripheral registers.
 *
 * @param[in] p_ctrl Pointer to the control block structure for the driver instance
 **********************************************************************************************************************/
static void r_lvd_w_bod_configure (lvd_w_instance_ctrl_t * p_ctrl)
{
    /* Set the threshold level. */
    bsp_bod_vbat_comparator_level_set(p_ctrl->p_cfg->voltage_threshold);

    /* Enable BOD comparator.*/
    bsp_bod_vbat_comparator_enable();

    /* A stabilization delay is required between the enable and mask/unmask sequence.
     * Otherwise, an unintended POR may be triggered. */
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);

    /* Set BOD mask to trigger POR. */
    if (LVD_RESPONSE_RESET == p_ctrl->p_cfg->detection_response)
    {
        bsp_bod_vbat_comparator_unmask();
    }
    else
    {
        bsp_bod_vbat_comparator_mask();
    }
}

/*******************************************************************************************************************//**
 * Configure the VBATMON peripheral registers.
 *
 * @param[in] p_ctrl Pointer to the control block structure for the driver instance
 **********************************************************************************************************************/
static void r_lvd_w_vbatmon_configure (lvd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t ctrl = 0U;

    /* Set detection direction (slope). */
    ctrl |= ((uint32_t) (p_ctrl->p_cfg->voltage_slope + 1) << VBATMON_VBATMON_CTRL_REG_VBATMON_TRANSITION_DIR_Pos) &
            VBATMON_VBATMON_CTRL_REG_VBATMON_TRANSITION_DIR_Msk;

    /* Enable the VBATMON peripheral. */
    ctrl |= VBATMON_VBATMON_CTRL_REG_VBATMON_EN_Msk;

    /* Enable VBAT IRQ. It is required not only for LVD_RESPONSE_INTERRUPT,
     * but also for LVD_RESPONSE_NMI and when polling with R_LVD_W_StatusGet for LVD_RESPONSE_NONE. */
    ctrl |= VBATMON_VBATMON_CTRL_REG_VBATMON_THR_IRQ_EN_Msk;

    VBATMON->VBATMON_CTRL_REG = ctrl;

    /* After enabling VBAMON, unexpected detection may occur, so add a delay before clearing the status. */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MICROSECONDS);
    VBATMON->VBATMON_CTRL_REG_b.VBATMON_CLEAR_IRQ_STAT = 1U;

    /* Enable NMI if needed. */
    if (LVD_RESPONSE_NMI == p_ctrl->p_cfg->detection_response)
    {
        /* After enabling VBAMON, an unexpected NMI flag may be set, so clear it before enabling NMI. */
        ICU->ICU_NMICLR_REG = ICU_ICU_NMICLR_REG_ICU_VBATMON_THR_CLR_Msk;

        /* Enable the NMI handler. */
        R_BSP_GroupIrqWrite(BSP_GRP_IRQ_VBATT, lvd_w_nmi_handler);

        /* Enable VBATMON NMI. */
        ICU->ICU_NMIER_REG = ICU_ICU_NMIER_REG_ICU_VBATMON_THR_EN_Msk;
    }
}

/*******************************************************************************************************************//**
 * Common code needed for all LVD ISRs.
 *
 * @param[in] p_ctrl Pointer to the control block structure for the driver instance
 *
 * @note When voltage_slope is configured as LVD_VOLTAGE_SLOPE_BOTH, current_state is always set to
 * LVD_CURRENT_STATE_BELOW_THRESHOLD.
 **********************************************************************************************************************/
static void lvd_w_common_isr_handler (lvd_w_instance_ctrl_t * p_ctrl)
{
    /* Invoke user callback if configured. */
    if (NULL != p_ctrl->p_callback)
    {
        lvd_callback_args_t callback_args;

        /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
         * stored in non-secure memory so they can be accessed by a non-secure callback function. */
        lvd_callback_args_t * p_args = p_ctrl->p_callback_memory;
        if (NULL == p_args)
        {
            /* Store on stack. */
            p_args = &callback_args;
        }
        else
        {
            /* Save current arguments on the stack in case this is a nested interrupt. */
            callback_args = *p_args;
        }

        p_args->monitor_number = p_ctrl->p_cfg->monitor_number;
        p_args->p_context      = p_ctrl->p_context;

        if (LVD_VOLTAGE_SLOPE_RISING == p_ctrl->p_cfg->voltage_slope)
        {
            p_args->current_state = LVD_CURRENT_STATE_ABOVE_THRESHOLD;
        }
        else
        {
            p_args->current_state = LVD_CURRENT_STATE_BELOW_THRESHOLD;
        }

#if BSP_TZ_SECURE_BUILD

        /* p_callback can point to a secure function or a non-secure function. */
        if (!cmse_is_nsfptr(p_ctrl->p_callback))
        {
            /* If p_callback is secure, then the project does not need to change security state. */
            p_ctrl->p_callback(p_args);
        }
        else
        {
            /* If p_callback is Non-secure,
             * then the project must change to Non-secure state in order to call the callback. */
            lvd_w_prv_ns_callback p_callback = (lvd_w_prv_ns_callback) (p_ctrl->p_callback);
            p_callback(p_args);
        }

#else

        /* If the project is not Trustzone Secure,
         * then it will never need to change security state in order to call the callback. */
        p_ctrl->p_callback(p_args);
#endif

        if (NULL != p_ctrl->p_callback_memory)
        {
            /* Restore callback memory in case this is a nested interrupt. */
            *p_ctrl->p_callback_memory = callback_args;
        }
    }
}

/*******************************************************************************************************************//**
 * ISR handler for non-maskable interrupts
 *
 * @param[in] irq BSP group IRQ identifier
 **********************************************************************************************************************/
static void lvd_w_nmi_handler (bsp_grp_irq_t irq)
{
    FSP_PARAMETER_NOT_USED(irq);

    /* Save context if RTOS is used. */
    FSP_CONTEXT_SAVE;

    /* Clear VBATMON NMI flag. */
    ICU->ICU_NMICLR_REG = ICU_ICU_NMICLR_REG_ICU_VBATMON_THR_CLR_Msk;

    /* Call common isr handler. */
    lvd_w_common_isr_handler(gp_ctrl);

    /* Restore context if RTOS is used. */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * VBATMON interrupt service routine.
 **********************************************************************************************************************/
void lvd_w_vbatmon_isr (void)
{
    /* Save context if RTOS is used. */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Clear the IR flag in the NVIC. */
    R_BSP_IrqStatusClear(irq);

    /* Clear the VBATMON interrupt flag. */
    VBATMON->VBATMON_CTRL_REG_b.VBATMON_CLEAR_IRQ_STAT = 1U;

    /* Call common isr handler. */
    lvd_w_common_isr_handler((lvd_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq));

    /* Restore context if RTOS is in use */
    FSP_CONTEXT_RESTORE;
}
