/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_qdec_w.h"
#include "bsp_common.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "QDEC" in ASCII, used to determine if device is open. */
#define QDEC_W_OPEN        (0x51444543ULL)
#define QDEC_W_CLOSE       (0U)

#define QDEC_W_REG_SIZE    (QDEC2_BASE - QDEC_BASE)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void     r_qdec_w_init(qdec_w_instance_ctrl_t * const p_instance_ctrl, qdec_cfg_t const * const p_cfg);
static void     r_qdec_w_deinit(qdec_w_instance_ctrl_t * const p_instance_ctrl);
static uint32_t r_qdec_w_calc_actual_gpio(bsp_io_port_pin_t qdec_gpio);
static void     r_qdec_w_led_configure(qdec_w_instance_ctrl_t * const      p_instance_ctrl,
                                       qdec_w_extended_cfg_t const * const p_extend);

static void                   r_qdec_w_irq_enable(IRQn_Type irq, uint8_t ipl, void * p_context);
static void                   r_qdec_w_irq_disable(IRQn_Type irq);
__STATIC_INLINE qdec_ctrl_t * r_qdec_w_isr_context_get(void);
void                          qdec_w_int_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** Quadrature Decoder Implementation  */
const qdec_api_t g_qdec_on_qdec_w =
{
    .open    = R_QDEC_W_Open,
    .close   = R_QDEC_W_Close,
    .enable  = R_QDEC_W_Enable,
    .disable = R_QDEC_W_Disable,
};

/*******************************************************************************************************************//**
 * @addtogroup QDEC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Opens and configures the Quadrature driver module. Implements @ref qdec_api_t::open.
 * Configuration includes clock source, input port sselection for the three axes(X,Y and Z) and interrupt callback function.
 *
 * @retval FSP_SUCCESS              Initialization was successful and Quadrature decoder has started.
 * @retval FSP_ERR_ASSERTION        Invalid p_ctrl or p_cfg pointer.
 * @retval FSP_ERR_ALREADY_OPEN     Module is already open.
 **********************************************************************************************************************/
fsp_err_t R_QDEC_W_Open (qdec_ctrl_t * const p_ctrl, qdec_cfg_t const * const p_cfg)
{
    qdec_w_instance_ctrl_t * p_instance_ctrl = (qdec_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t                err             = FSP_SUCCESS;

    /* Parameter checking */
#if QDEC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(QDEC_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* QDEC has no callback-memory input in qdec_cfg_t, so a non-secure callback cannot be used safely. */
    bool callback_is_secure = (NULL == p_cfg->p_callback) ||
                              (NULL ==
                               cmse_check_address_range((void *) p_cfg->p_callback, sizeof(void *), CMSE_AU_NONSECURE));
    FSP_ERROR_RETURN(callback_is_secure, FSP_ERR_NO_CALLBACK_MEMORY);
#endif

    p_instance_ctrl->p_reg = ((QDEC_Type *) (QDEC_BASE + (QDEC_W_REG_SIZE * p_cfg->channel)));

    /* Save the module's configuration. */
    p_instance_ctrl->p_cfg = p_cfg;

    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;

    r_qdec_w_init(p_instance_ctrl, p_cfg);

    r_qdec_w_irq_enable(p_instance_ctrl->p_cfg->qdec_irq, p_instance_ctrl->p_cfg->qdec_irq_prio, p_instance_ctrl);

    /** Mark driver as open by initializing it to "QDEC" in its ASCII equivalent. */
    p_instance_ctrl->open = QDEC_W_OPEN;

    return err;
}

/*******************************************************************************************************************//**
 * Close the QDEC_W driver.
 * Implements @ref qdec_api_t::close
 *
 * @retval FSP_SUCCESS          De-Initialization was successful and Quadrature driver closed.
 * @retval FSP_ERR_ASSERTION    Invalid p_ctrl.
 * @retval FSP_ERR_NOT_OPEN     Driver not open already for close.
 **********************************************************************************************************************/
fsp_err_t R_QDEC_W_Close (qdec_ctrl_t * const p_ctrl)
{
    qdec_w_instance_ctrl_t * p_instance_ctrl = (qdec_w_instance_ctrl_t *) p_ctrl;

    /* Parameter checking */
#if QDEC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(QDEC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    r_qdec_w_irq_disable(p_instance_ctrl->p_cfg->qdec_irq);

    r_qdec_w_deinit(p_instance_ctrl);

    p_instance_ctrl->open = QDEC_W_CLOSE;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the Quadrature driver and register the interrupt.
 * Implements @ref qdec_api_t::enable
 *
 * @retval FSP_SUCCESS          Initialization was successful and Quadrature driver is enabled.
 * @retval FSP_ERR_ASSERTION    Invalid p_ctrl.
 * @retval FSP_ERR_NOT_OPEN     Driver not open already for close.
 **********************************************************************************************************************/
fsp_err_t R_QDEC_W_Enable (qdec_ctrl_t * const p_ctrl)
{
    FSP_CRITICAL_SECTION_DEFINE;

    qdec_w_instance_ctrl_t * p_instance_ctrl = (qdec_w_instance_ctrl_t *) p_ctrl;

    /* Parameter checking */
#if QDEC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(QDEC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    FSP_CRITICAL_SECTION_ENTER;

    /** Enable Clock for Quadrature Decoder. */
    if (0 == p_instance_ctrl->p_cfg->channel)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC_CLK_ENABLE = 1;
    }
    else if (1 == p_instance_ctrl->p_cfg->channel)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC2_CLK_ENABLE = 1;
    }

    FSP_CRITICAL_SECTION_EXIT;

    /* Enable LED output */
    qdec_w_extended_cfg_t * p_extend = (qdec_w_extended_cfg_t *) p_instance_ctrl->p_cfg->p_extend;
    p_instance_ctrl->p_reg->QDEC_LED_REG_b.QDEC_LED_ENABLE = p_extend->led_enable;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable the Quadrature driver.
 * Implements @ref qdec_api_t::disable
 *
 * @retval FSP_SUCCESS          De-Initialization was successful and Quadrature driver closed.
 * @retval FSP_ERR_ASSERTION    Invalid p_ctrl.
 * @retval FSP_ERR_NOT_OPEN     Driver not open already for close.
 **********************************************************************************************************************/
fsp_err_t R_QDEC_W_Disable (qdec_ctrl_t * const p_ctrl)
{
    FSP_CRITICAL_SECTION_DEFINE;

    qdec_w_instance_ctrl_t * p_instance_ctrl = (qdec_w_instance_ctrl_t *) p_ctrl;

#if QDEC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(QDEC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Disable LED output */
    p_instance_ctrl->p_reg->QDEC_LED_REG_b.QDEC_LED_ENABLE = 0;

    FSP_CRITICAL_SECTION_ENTER;

    /** Disable Quadrature Clock */
    if (p_instance_ctrl->p_cfg->channel == 0)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC_CLK_ENABLE = 0;
    }
    else if (p_instance_ctrl->p_cfg->channel == 1)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC2_CLK_ENABLE = 0;
    }

    FSP_CRITICAL_SECTION_EXIT;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtpgroup QDEC_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in]     p_ctrl     Pointer to QDEC_W instance control block
 **********************************************************************************************************************/
static void r_qdec_w_call_callback (qdec_w_instance_ctrl_t * p_ctrl)
{
    qdec_callback_args_t args;
    int16_t              new_x_raw;
    int16_t              new_y_raw;
    int16_t              new_z_raw;
    uint8_t              new_evnt_cnt_raw;

    /* Store callback arguments in memory provided by user if available. This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    qdec_callback_args_t * p_args = p_ctrl->p_callback_memory;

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

    p_args->channel   = p_ctrl->p_cfg->channel;
    p_args->p_context = p_ctrl->p_context;

    new_x_raw        = (int16_t) p_ctrl->p_reg->QDEC_XCNT_REG_b.QDEC_X_CNT;
    new_y_raw        = (int16_t) p_ctrl->p_reg->QDEC_YCNT_REG_b.QDEC_Y_CNT;
    new_z_raw        = (int16_t) p_ctrl->p_reg->QDEC_ZCNT_REG_b.QDEC_Z_CNT;
    new_evnt_cnt_raw = p_ctrl->p_reg->QDEC_EVENT_CNT_REG_b.QDEC_EVENT_CNT;

    p_args->hw_values.quad_xcnt_raw = new_x_raw;

    p_args->hw_values.quad_ycnt_raw = new_y_raw;

    p_args->hw_values.quad_zcnt_raw      = new_z_raw;
    p_args->hw_values.quad_event_cnt_raw = new_evnt_cnt_raw;

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
    p_ctrl->p_callback(p_args);
}

static void r_qdec_w_init (qdec_w_instance_ctrl_t * const p_instance_ctrl, qdec_cfg_t const * const p_cfg)
{
    qdec_w_extended_cfg_t const * p_extend = (qdec_w_extended_cfg_t const *) p_cfg->p_extend;

    /** Quadrature Decoder Initialization */
    p_instance_ctrl->p_reg->QDEC_CLOCKDIV_REG =
        ((uint32_t) p_instance_ctrl->p_cfg->clk_div << QDEC_QDEC_CLOCKDIV_REG_QDEC_CLOCKDIV_Pos) |
        ((uint32_t) p_extend->clk_prescaler << QDEC_QDEC_CLOCKDIV_REG_QDEC_PRESCALER_EN_Pos);

    /* Program the interrupt threshold; the interrupt itself is enabled in R_QDEC_W_Enable. */
    p_instance_ctrl->p_reg->QDEC_CTRL_REG = ((uint32_t) p_cfg->irq_thres << QDEC_QDEC_CTRL_REG_QDEC_IRQ_THRES_Pos) &
                                            QDEC_QDEC_CTRL_REG_QDEC_IRQ_THRES_Msk;

    uint32_t port_a;
    uint32_t port_b;

    port_a = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chx_port_a_sel);
    port_b = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chx_port_b_sel);

    p_instance_ctrl->p_reg->QDEC_CTRL_CHX_REG =
        ((uint32_t) p_instance_ctrl->p_cfg->chx_event_mode << QDEC_QDEC_CTRL_CHX_REG_QDEC_EVENT_MODE_Pos) |
        (port_a << QDEC_QDEC_CTRL_CHX_REG_QDEC_A_PORT_SEL_Pos) | (port_b << QDEC_QDEC_CTRL_CHX_REG_QDEC_B_PORT_SEL_Pos);

    port_a = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chy_port_a_sel);
    port_b = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chy_port_b_sel);
    p_instance_ctrl->p_reg->QDEC_CTRL_CHY_REG =
        ((uint32_t) p_instance_ctrl->p_cfg->chy_event_mode << QDEC_QDEC_CTRL_CHY_REG_QDEC_EVENT_MODE_Pos) |
        (port_a << QDEC_QDEC_CTRL_CHY_REG_QDEC_A_PORT_SEL_Pos) | (port_b << QDEC_QDEC_CTRL_CHY_REG_QDEC_B_PORT_SEL_Pos);

    port_a = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chz_port_a_sel);
    port_b = r_qdec_w_calc_actual_gpio(p_instance_ctrl->p_cfg->chz_port_b_sel);
    p_instance_ctrl->p_reg->QDEC_CTRL_CHZ_REG =
        ((uint32_t) p_instance_ctrl->p_cfg->chz_event_mode << QDEC_QDEC_CTRL_CHZ_REG_QDEC_EVENT_MODE_Pos) |
        (port_a << QDEC_QDEC_CTRL_CHZ_REG_QDEC_A_PORT_SEL_Pos) | (port_b << QDEC_QDEC_CTRL_CHZ_REG_QDEC_B_PORT_SEL_Pos);

    /* Configure LED output */
    r_qdec_w_led_configure(p_instance_ctrl, p_extend);
}

static void r_qdec_w_deinit (qdec_w_instance_ctrl_t * const p_instance_ctrl)
{
    FSP_CRITICAL_SECTION_DEFINE;

    FSP_CRITICAL_SECTION_ENTER;

    /** Enable Quadrature Clock */
    if (p_instance_ctrl->p_cfg->channel == 0)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC_CLK_ENABLE = 1;
    }
    else if (p_instance_ctrl->p_cfg->channel == 1)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC2_CLK_ENABLE = 1;
    }

    FSP_CRITICAL_SECTION_EXIT;

    /** Reset Quadrature Decoder Registers */
    p_instance_ctrl->p_reg->QDEC_CTRL_REG     = 0x2 << QDEC_QDEC_CTRL_REG_QDEC_IRQ_THRES_Pos;
    p_instance_ctrl->p_reg->QDEC_CLOCKDIV_REG = 0x3E7;

    p_instance_ctrl->p_reg->QDEC_CTRL_CHX_REG = QUAD_CHANNEL_EVENT_MODE_EDGE_CNT <<
                                                QDEC_QDEC_CTRL_CHX_REG_QDEC_EVENT_MODE_Pos;
    p_instance_ctrl->p_reg->QDEC_CTRL_CHY_REG = QUAD_CHANNEL_EVENT_MODE_EDGE_CNT <<
                                                QDEC_QDEC_CTRL_CHX_REG_QDEC_EVENT_MODE_Pos;
    p_instance_ctrl->p_reg->QDEC_CTRL_CHZ_REG = QUAD_CHANNEL_EVENT_MODE_EDGE_CNT <<
                                                QDEC_QDEC_CTRL_CHX_REG_QDEC_EVENT_MODE_Pos;

    p_instance_ctrl->p_reg->QDEC_LED_REG = 0;

    FSP_CRITICAL_SECTION_ENTER;

    /** Disable Quadrature Clock */
    if (p_instance_ctrl->p_cfg->channel == 0)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC_CLK_ENABLE = 0;
    }
    else if (p_instance_ctrl->p_cfg->channel == 1)
    {
        CRG_TOP->CLK_PD_SLP_REG_b.QDEC2_CLK_ENABLE = 0;
    }

    FSP_CRITICAL_SECTION_EXIT;
}

/***********************************************************************************************************************
 * Function Name: r_qdec_w_calc_actual_gpio
 * Description  : Calculate the actual qdec gpio configure register value
 * Arguments    : qdec_gpio
 *                      The GPIO assigned to the Quadrature channels
 * Return Value : actual_pin value
 **********************************************************************************************************************/
static uint32_t r_qdec_w_calc_actual_gpio (bsp_io_port_pin_t qdec_gpio)
{
    uint32_t          actual_pin;
    bsp_io_port_pin_t pin_id;
    bsp_io_port_t     port_id;

    if (QDEC_PIN_NOT_USED == qdec_gpio)
    {
        return 0U;
    }

    pin_id  = (bsp_io_port_pin_t) (BSP_IO_PIN_BITS & (uint16_t) qdec_gpio);
    port_id = (bsp_io_port_t) ((BSP_IO_PORT_BITS & (uint16_t) qdec_gpio) >> BSP_IO_PORT_OFFSET);

    actual_pin = (port_id == 0U) ? pin_id + 1U :
                 (port_id == 1U) ? pin_id + 1U + BSP_FEATURE_IO_PORT0_GPIO_COUNT :
                 pin_id + 1U + BSP_FEATURE_IO_PORT1_GPIO_COUNT + BSP_FEATURE_IO_PORT0_GPIO_COUNT;

    return actual_pin;
}

/*******************************************************************************************************************//**
 * Enables the requested IRQ.
 *
 * @param[in]  irq        IRQ to enable
 * @param[in]  ipl        Interrupt priority
 * @param[in]  p_context  Pointer to interrupt context
 **********************************************************************************************************************/
static void r_qdec_w_irq_enable (IRQn_Type irq, uint8_t ipl, void * p_context)
{
    qdec_w_instance_ctrl_t * p_instance_ctrl = (qdec_w_instance_ctrl_t *) p_context;

    p_instance_ctrl->p_reg->QDEC_CTRL_REG |= QDEC_QDEC_CTRL_REG_QDEC_IRQ_ENABLE_Msk |
                                             QDEC_QDEC_CTRL_REG_QDEC_IRQ_STATUS_Msk |
                                             QDEC_QDEC_CTRL_REG_QDEC_EVENT_CNT_CLR_Msk;

    if (irq >= 0)
    {
        R_BSP_IrqCfgEnable(irq, ipl, p_context);
    }
}

static void r_qdec_w_led_configure (qdec_w_instance_ctrl_t * const      p_instance_ctrl,
                                    qdec_w_extended_cfg_t const * const p_extend)
{
    uint32_t reg = p_instance_ctrl->p_reg->QDEC_LED_REG;

    FSP_REG_VAR_FIELD_SET(QDEC, QDEC_LED_REG, QDEC_LED_TIME_ON, reg, (uint8_t) p_extend->tLed);
    FSP_REG_VAR_FIELD_SET(QDEC, QDEC_LED_REG, QDEC_LED_PORT_SEL, reg,
                          r_qdec_w_calc_actual_gpio(p_extend->qdec_led_port_sel));
    FSP_REG_VAR_FIELD_SET(QDEC, QDEC_LED_REG, QDEC_LED_POLARITY, reg, p_extend->led_polarity);

    p_instance_ctrl->p_reg->QDEC_LED_REG = reg;
}

/*******************************************************************************************************************//**
 * Disables and clears context for the requested IRQ.
 *
 * @param[in]  irq  IRQ to disable
 **********************************************************************************************************************/
static void r_qdec_w_irq_disable (IRQn_Type irq)
{
    if (irq >= 0)
    {
        R_BSP_IrqDisable(irq);
        R_FSP_IsrContextSet(irq, NULL);
    }
}

/*******************************************************************************************************************//**
 * ISR for handling the Generic IRQ. The Generic IRQ occurs when a predefined threshold of pulses reached.
 **********************************************************************************************************************/
void qdec_w_int_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    qdec_w_instance_ctrl_t * p_ctrl = r_qdec_w_isr_context_get();

    p_ctrl->p_reg->QDEC_CTRL_REG_b.QDEC_IRQ_STATUS = 1;

    if (NULL != p_ctrl->p_callback)
    {
        r_qdec_w_call_callback(p_ctrl);
    }

    p_ctrl->p_reg->QDEC_CTRL_REG_b.QDEC_EVENT_CNT_CLR = 1;

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Get the control instance associated with the active IRQ.
 **********************************************************************************************************************/
__STATIC_INLINE qdec_ctrl_t * r_qdec_w_isr_context_get (void)
{
    IRQn_Type                irq    = R_FSP_CurrentIrqGet();
    qdec_w_instance_ctrl_t * p_ctrl = (qdec_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    R_BSP_IrqStatusClear(irq);

    return p_ctrl;
}
