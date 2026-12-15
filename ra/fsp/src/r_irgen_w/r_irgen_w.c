/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "r_irgen_w_cfg.h"
#include "r_irgen_w.h"

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define IRGEN_OPEN    (0x49524745U)    /* "IRGE" in ASCII */

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * irgen_w_prv_ns_callback)(irgen_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile irgen_w_prv_ns_callback)(irgen_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
static const irgen_w_message_t g_reserved_data =
{
    .paint.message_type0 = IRGEN_W_MESSAGE_TYPE_PAINT,
    .paint.symbol_type0  = IRGEN_SYMBOL_TYPE_SPACE,
    .paint.duration0     = 1U,
    .paint.message_type1 = IRGEN_W_MESSAGE_TYPE_PAINT,
    .paint.symbol_type1  = IRGEN_SYMBOL_TYPE_SPACE,
    .paint.duration1     = 0U,
};
#endif

static fsp_err_t irgen_w_get_fifo_words(irgen_w_instance_ctrl_t * p_instance_ctrl,
                                        irgen_fifo_t              fifo_type,
                                        uint8_t                 * p_fifo_words);
static fsp_err_t irgen_w_write_fifo(irgen_fifo_t fifo_type, uint32_t data);
static fsp_err_t irgen_w_append_and_write_digital_message(irgen_w_instance_ctrl_t * p_instance_ctrl,
                                                          irgen_fifo_t              fifo_type,
                                                          uint8_t const           * p_data,
                                                          uint16_t                  data_bits);
static fsp_err_t irgen_w_append_and_write_paint_message(irgen_w_instance_ctrl_t  * p_instance_ctrl,
                                                        irgen_fifo_t               fifo_type,
                                                        irgen_paint_data_t const * p_data,
                                                        uint16_t                   data_length);

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_irgen_w_open_cfg_check(irgen_cfg_t const * const p_cfg);

#endif

void irgen_w_isr(void);

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* IRGEN Implementation of IRGEN API. */
const irgen_api_t g_irgen_on_irgen_w =
{
    .open             = R_IRGEN_W_Open,
    .close            = R_IRGEN_W_Close,
    .start            = R_IRGEN_W_Start,
    .stop             = R_IRGEN_W_Stop,
    .write            = R_IRGEN_W_Write,
    .repeatWrite      = R_IRGEN_W_RepeatWrite,
    .paintWrite       = R_IRGEN_W_PaintWrite,
    .paintRepeatWrite = R_IRGEN_W_PaintRepeatWrite,
    .statusGet        = R_IRGEN_W_StatusGet,
    .callbackSet      = R_IRGEN_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup IRGEN_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize the IRGEN peripheral. Enables the clock, configures carrier frequency, symbol timing,
 * control settings, and repeat configuration.
 * Implements @ref irgen_api_t::open.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_Open
 *
 * @retval FSP_SUCCESS                    Module is ready for use.
 * @retval FSP_ERR_ASSERTION              An input argument is invalid.
 * @retval FSP_ERR_ALREADY_OPEN           The instance control structure has already been opened.
 * @retval FSP_ERR_IRQ_BSP_DISABLED       A callback is provided, but the interrupt is not enabled.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Open (irgen_ctrl_t * const p_ctrl, irgen_cfg_t const * const p_cfg)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);

    /* Verify the configuration parameters are valid */
    fsp_err_t err = r_irgen_w_open_cfg_check(p_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Verify this unit has not already been initialized */
    FSP_ERROR_RETURN(IRGEN_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);

    /* If a callback is used, then make sure an interrupt is enabled */
    if (NULL != p_cfg->p_callback)
    {
        FSP_ERROR_RETURN(p_cfg->irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);
    }
#endif

    /* Save configurations. */
    p_instance_ctrl->p_cfg             = p_cfg;
    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;

    /* Clear pending message information. */
    memset(&p_instance_ctrl->pending_message_code_fifo, 0, sizeof(p_instance_ctrl->pending_message_code_fifo));
    memset(&p_instance_ctrl->pending_message_repeat_fifo, 0, sizeof(p_instance_ctrl->pending_message_repeat_fifo));

    /* Enable IRGEN clock */
    CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_IRGEN_ENABLE_Msk;

    /* Enable peripheral and explicitly reset FIFOs to ensure clean state on re-open */
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_EN              = 1U;
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_CODE_FIFO_RESET = 1U;
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_REP_FIFO_RESET  = 1U;

    /* Configure carrier frequency */
    uint32_t carrier;
    uint32_t carrier_on;
    uint32_t carrier_off;

    if (0 == p_cfg->carrier_freq)
    {
        carrier_on  = 1U;
        carrier_off = 0U;
    }
    else
    {
        carrier     = (uint32_t) BSP_DIVN_FREQ_HZ / p_cfg->carrier_freq;
        carrier_on  = carrier * p_cfg->carrier_duty_ratio / IRGEN_CARRIER_DUTY_RATIO_SCALE_FACTOR;
        carrier_off = carrier - carrier_on;
    }

    IRGEN->IRGEN_CARRIER_TIME_REG =
        (carrier_on << IRGEN_IRGEN_CARRIER_TIME_REG_IRGEN_FREQ_CARRIER_ON_Pos) |
        (carrier_off << IRGEN_IRGEN_CARRIER_TIME_REG_IRGEN_FREQ_CARRIER_OFF_Pos);

    /* Configure symbol timing */
    IRGEN->IRGEN_SYMBOL_TIME_REG =
        ((uint32_t) p_cfg->one_space << IRGEN_IRGEN_SYMBOL_TIME_REG_IRGEN_LOGIC_ONE_SPACE_Pos) |
        ((uint32_t) p_cfg->one_mark << IRGEN_IRGEN_SYMBOL_TIME_REG_IRGEN_LOGIC_ONE_MARK_Pos) |
        ((uint32_t) p_cfg->zero_space << IRGEN_IRGEN_SYMBOL_TIME_REG_IRGEN_LOGIC_ZERO_SPACE_Pos) |
        ((uint32_t) p_cfg->zero_mark << IRGEN_IRGEN_SYMBOL_TIME_REG_IRGEN_LOGIC_ZERO_MARK_Pos);

    /* Configure control register flags (clear then set to handle re-open with different config) */
    uint32_t ctrl_reg = IRGEN->IRGEN_CTRL_REG;
    ctrl_reg &= ~(IRGEN_IRGEN_CTRL_REG_IRGEN_INVERT_OUTPUT_Msk |
                  IRGEN_IRGEN_CTRL_REG_IRGEN_LOGIC_ZERO_FORMAT_Msk |
                  IRGEN_IRGEN_CTRL_REG_IRGEN_LOGIC_ONE_FORMAT_Msk |
                  IRGEN_IRGEN_CTRL_REG_IRGEN_REPEAT_TYPE_Msk);
    ctrl_reg             |= ((uint32_t) p_cfg->invert_output << IRGEN_IRGEN_CTRL_REG_IRGEN_INVERT_OUTPUT_Pos);
    ctrl_reg             |= ((uint32_t) p_cfg->zero_format << IRGEN_IRGEN_CTRL_REG_IRGEN_LOGIC_ZERO_FORMAT_Pos);
    ctrl_reg             |= ((uint32_t) p_cfg->one_format << IRGEN_IRGEN_CTRL_REG_IRGEN_LOGIC_ONE_FORMAT_Pos);
    ctrl_reg             |= ((uint32_t) p_cfg->repeat_type << IRGEN_IRGEN_CTRL_REG_IRGEN_REPEAT_TYPE_Pos);
    IRGEN->IRGEN_CTRL_REG = ctrl_reg;

    /* Configure repeat timing */
    IRGEN->IRGEN_REPEAT_TIME_REG =
        ((uint32_t) p_cfg->repeat_time << IRGEN_IRGEN_REPEAT_TIME_REG_IRGEN_REPEAT_TIME_Pos) |
        ((uint32_t) p_cfg->repeat_iterations << IRGEN_IRGEN_REPEAT_TIME_REG_IRGEN_REPEAT_ITERATIONS_Pos);

    /* Configure interrupt */
    if (BSP_IRQ_DISABLED != p_cfg->ipl)
    {
        R_BSP_IrqCfgEnable(p_cfg->irq, p_cfg->ipl, p_instance_ctrl);
        IRGEN->IRGEN_CTRL_REG_b.IRGEN_IRQ_EN = 1U;
    }

#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
    IRGEN->IRGEN_CODE_FIFO_REG   = g_reserved_data.data;
    IRGEN->IRGEN_REPEAT_FIFO_REG = g_reserved_data.data;
#endif

    /* Mark driver as opened */
    p_instance_ctrl->open = IRGEN_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops any transmission in progress, disables the IRGEN peripheral and its clock, and disables interrupts.
 * Implements @ref irgen_api_t::close.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_Close
 *
 * @retval FSP_SUCCESS                 Module closed.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Close (irgen_ctrl_t * const p_ctrl)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Disable interrupt */
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_IRQ_EN = 0U;

    if (BSP_IRQ_DISABLED != p_instance_ctrl->p_cfg->ipl)
    {
        R_BSP_IrqDisable(p_instance_ctrl->p_cfg->irq);
    }

    /* Stop transmitting and disable the peripheral.
     * Disabling IRGEN_EN also resets the Code and Repeat FIFOs. */
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_TX_START = 0U;
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_EN       = 0U;

    /* Disable IRGEN clock */
    CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_IRGEN_ENABLE_Msk;

    /* Mark driver as closed */
    p_instance_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Starts IR transmission from the Code FIFO.
 * Implements @ref irgen_api_t::start.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_Start
 *
 * @retval FSP_SUCCESS                 Transmission started.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_INVALID_STATE       Code FIFO is empty.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Start (irgen_ctrl_t * const p_ctrl)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;
    irgen_w_message_t       * p_message;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* If pending messages for the Code and Repeat FIFO, write them before starting of transmission. */
    p_message = &p_instance_ctrl->pending_message_code_fifo;
    if (((IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type) && (0U != p_message->digital.length)) ||
        ((IRGEN_W_MESSAGE_TYPE_PAINT == p_message->paint.message_type0) && (0U != p_message->paint.duration0)))
    {
        /* Do not check the return code here because the functions that write data to the Code FIFO
         * have already ensured that the pending data cannot cause the overflow error. */
        irgen_w_write_fifo(IRGEN_FIFO_CODE, p_message->data);

        /* Clear the pending data for Code FIFO. */
        memset(p_message, 0, sizeof(irgen_w_message_t));
    }

    p_message = &p_instance_ctrl->pending_message_repeat_fifo;
    if (((IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type) && (0U != p_message->digital.length)) ||
        ((IRGEN_W_MESSAGE_TYPE_PAINT == p_message->paint.message_type0) && (0U != p_message->paint.duration0)))
    {
        /* Do not check the return code here because the functions that write data to the Repeat FIFO
         * have already ensured that the pending data cannot cause the overflow error. */
        irgen_w_write_fifo(IRGEN_FIFO_REPEAT, p_message->data);

        /* Clear the pending data for Repeat FIFO. */
        memset(p_message, 0, sizeof(irgen_w_message_t));
    }

    /* Check for valid data. */
#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
    FSP_ERROR_RETURN((1U < IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_WRDS) ||
                     (0U != IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_FULL),
                     FSP_ERR_INVALID_STATE);
#else
    FSP_ERROR_RETURN((0U != IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_WRDS) ||
                     (0U != IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_FULL),
                     FSP_ERR_INVALID_STATE);
#endif

    IRGEN->IRGEN_CTRL_REG_b.IRGEN_TX_START = 1U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops IR transmission. Clearing TX_START automatically flushes the Code FIFO and the Repeat FIFO.
 * Implements @ref irgen_api_t::stop.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_Stop
 *
 * @retval FSP_SUCCESS                 Transmission stopped.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Stop (irgen_ctrl_t * const p_ctrl)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    IRGEN->IRGEN_CTRL_REG_b.IRGEN_TX_START = 0U;

    /* Wait for the busy flag to clear after stopping transmission. */
    FSP_HARDWARE_REGISTER_WAIT(IRGEN->IRGEN_STATUS_REG_b.IRGEN_BUSY, 0U);

    /* Reset FIFOs to remove all data in them */
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_CODE_FIFO_RESET = 1U;
    IRGEN->IRGEN_CTRL_REG_b.IRGEN_REP_FIFO_RESET  = 1U;

#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
    IRGEN->IRGEN_CODE_FIFO_REG   = g_reserved_data.data;
    IRGEN->IRGEN_REPEAT_FIFO_REG = g_reserved_data.data;
#endif

    /* Clear pending message information. */
    memset(&p_instance_ctrl->pending_message_code_fifo, 0, sizeof(p_instance_ctrl->pending_message_code_fifo));
    memset(&p_instance_ctrl->pending_message_repeat_fifo, 0, sizeof(p_instance_ctrl->pending_message_repeat_fifo));

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Writes digital IR data to the Code FIFO.
 * Implements @ref irgen_api_t::write.
 *
 * @note If the specified number of data bits (data_bits) exceeds the available space in the Code FIFO, this
 * function returns FSP_ERR_OVERFLOW. In this case, the FIFO becomes full and no additional data can be written.
 * To recover from this condition, call R_IRGEN_W_Stop() to clear both the Code FIFO and the Repeat FIFO.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_Write
 *
 * @retval FSP_SUCCESS                 Data written to Code FIFO.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_OVERFLOW            Code FIFO is full.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Write (irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t                 err;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Append digital data to a digital message, and write it to Code FIFO each time a digital message
     * is fully packed. */
    err = irgen_w_append_and_write_digital_message(p_instance_ctrl, IRGEN_FIFO_CODE, p_data, data_bits);

    return err;
}

/*******************************************************************************************************************//**
 * Writes paint-type IR data to the Code FIFO.
 * Implements @ref irgen_api_t::paintWrite.
 *
 * @note The duration member of p_data must be between 1 and 0x3FFF.
 * @note If the specified data length (data_length) exceeds the available space in the Code FIFO, this
 * function returns FSP_ERR_OVERFLOW. In this case, the FIFO becomes full and no additional data can be written.
 * To recover from this condition, call R_IRGEN_W_Stop() to clear both the Code FIFO and the Repeat FIFO.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_PaintWrite
 *
 * @retval FSP_SUCCESS                 Data written to Code FIFO.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_OVERFLOW            Code FIFO is full.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_PaintWrite (irgen_ctrl_t * const       p_ctrl,
                                irgen_paint_data_t const * p_data,
                                uint16_t const             data_length)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t                 err;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Append paint data to a paint message, and write it to Code FIFO each time two paint data items are appended. */
    err = irgen_w_append_and_write_paint_message(p_instance_ctrl, IRGEN_FIFO_CODE, p_data, data_length);

    return err;
}

/*******************************************************************************************************************//**
 * Writes digital IR data to the Repeat FIFO.
 * Implements @ref irgen_api_t::repeatWrite.
 *
 * @note If the specified number of data bits (data_bits) exceeds the available space in the Repeat FIFO, this
 * function returns FSP_ERR_OVERFLOW. In this case, the FIFO becomes full and no additional data can be written.
 * To recover from this condition, call R_IRGEN_W_Stop() to clear both the Code FIFO and the Repeat FIFO.
 *
 * @retval FSP_SUCCESS                 Data written to Repeat FIFO.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_OVERFLOW            Repeat FIFO is full.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_RepeatWrite (irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t                 err;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Append digital data to a digital message, and write it to Repeat FIFO each time a digital message
     * is fully packed. */
    err = irgen_w_append_and_write_digital_message(p_instance_ctrl, IRGEN_FIFO_REPEAT, p_data, data_bits);

    return err;
}

/*******************************************************************************************************************//**
 * Writes paint-type IR data to the Repeat FIFO.
 * Implements @ref irgen_api_t::paintRepeatWrite.
 *
 * @note The duration member of p_data must be between 1 and 0x3FFF.
 * @note If the specified data length (data_length) exceeds the available space in the Repeat FIFO, this
 * function returns FSP_ERR_OVERFLOW. In this case, the FIFO becomes full and no additional data can be written.
 * To recover from this condition, call R_IRGEN_W_Stop() to clear both the Code FIFO and the Repeat FIFO.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_PaintRepeatWrite
 *
 * @retval FSP_SUCCESS                 Data written to Repeat FIFO.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_OVERFLOW            Repeat FIFO is full.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_PaintRepeatWrite (irgen_ctrl_t * const       p_ctrl,
                                      irgen_paint_data_t const * p_data,
                                      uint16_t const             data_length)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t                 err;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Append paint data to a paint message, and write it to Repeat FIFO each time two paint data items are appended. */
    err = irgen_w_append_and_write_paint_message(p_instance_ctrl, IRGEN_FIFO_REPEAT, p_data, data_length);

    return err;
}

/*******************************************************************************************************************//**
 * Returns the current status of the IRGEN peripheral including FIFO levels and busy flag.
 * Implements @ref irgen_api_t::statusGet.
 *
 * Example:
 * @snippet r_irgen_w_example.c R_IRGEN_W_StatusGet
 *
 * @retval FSP_SUCCESS                 Status read successfully.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_StatusGet (irgen_ctrl_t * const p_ctrl, irgen_status_t * const p_status)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    uint8_t fifo_words;

    irgen_w_get_fifo_words(p_instance_ctrl, IRGEN_FIFO_CODE, &fifo_words);
    p_status->code_fifo_words = fifo_words;

    irgen_w_get_fifo_words(p_instance_ctrl, IRGEN_FIFO_REPEAT, &fifo_words);
    p_status->rep_fifo_words = fifo_words;

    p_status->busy = (bool) (IRGEN->IRGEN_STATUS_REG_b.IRGEN_BUSY);

    if (IRGEN_W_CODE_FIFO_MAX_WORDS == p_status->code_fifo_words)
    {
        p_status->code_fifo_full = true;
    }
    else
    {
        p_status->code_fifo_full = false;
    }

    if (IRGEN_W_REPEAT_FIFO_MAX_WORDS == p_status->rep_fifo_words)
    {
        p_status->rep_fifo_full = true;
    }
    else
    {
        p_status->rep_fifo_full = false;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the user callback.
 * Implements @ref irgen_api_t::callbackSet.
 *
 * @retval FSP_SUCCESS                 Callback updated successfully.
 * @retval FSP_ERR_ASSERTION           A required pointer is NULL.
 * @retval FSP_ERR_INVALID_POINTER     p_context is not in non-secure memory when p_callback is non-secure.
 * @retval FSP_ERR_NOT_OPEN            IRGEN is not open.
 * @retval FSP_ERR_NO_CALLBACK_MEMORY  p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_CallbackSet (irgen_ctrl_t * const          p_ctrl,
                                 void (                      * p_callback)(irgen_callback_args_t *),
                                 void * const                  p_context,
                                 irgen_callback_args_t * const p_callback_memory)
{
    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) p_ctrl;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(IRGEN_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback. */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    /* A non-secure callback requires argument storage that the callback can access. */
    irgen_callback_args_t * const p_callback_memory_ns_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                           CMSE_AU_NONSECURE);
    if (!callback_is_secure)
    {
        FSP_ERROR_RETURN(NULL != p_callback_memory_ns_checked, FSP_ERR_NO_CALLBACK_MEMORY);
    }

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }
#endif

    /* Store callback and context. */
#if BSP_TZ_SECURE_BUILD
    p_instance_ctrl->p_callback = callback_is_secure ? p_callback :
                                  (void (*)(irgen_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_instance_ctrl->p_callback = p_callback;
#endif
#if BSP_TZ_SECURE_BUILD
    p_instance_ctrl->p_context         = p_context;
    p_instance_ctrl->p_callback_memory = p_callback_memory;
#else
    p_instance_ctrl->p_context         = p_context;
    p_instance_ctrl->p_callback_memory = p_callback_memory;
#endif

    return FSP_SUCCESS;
}

/** @} (end addtogroup IRGEN_W) */

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Validates the configuration parameters for R_IRGEN_W_Open.
 *
 * @retval FSP_SUCCESS                 Configuration is valid.
 * @retval FSP_ERR_ASSERTION           A configuration parameter is invalid.
 **********************************************************************************************************************/
static fsp_err_t r_irgen_w_open_cfg_check (irgen_cfg_t const * const p_cfg)
{
    FSP_ASSERT(NULL != p_cfg);

    /* All symbol mark/space durations must be > 0 */
    FSP_ASSERT(p_cfg->one_mark > 0U);
    FSP_ASSERT(p_cfg->one_space > 0U);
    FSP_ASSERT(p_cfg->zero_mark > 0U);
    FSP_ASSERT(p_cfg->zero_space > 0U);

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * ISR for IRGEN transmit complete. Called when Code FIFO transmission is finished.
 **********************************************************************************************************************/
void irgen_w_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    irgen_w_instance_ctrl_t * p_instance_ctrl = (irgen_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    /* Clear IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    /* If a callback was provided, call it with the argument */
    if (NULL != p_instance_ctrl->p_callback)
    {
        /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
         * stored in non-secure memory so they can be accessed by a non-secure callback function. */
        irgen_callback_args_t   args;
        irgen_callback_args_t * p_args = p_instance_ctrl->p_callback_memory;
        if (NULL == p_args)
        {
            /* Store on stack. */
            p_args = &args;
        }
        else
        {
            /* Save current arguments on the stack in case this is a nested interrupt. */
            args = *p_args;
        }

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
            /* If p_callback is Non-secure, then the project must change to Non-secure state in order to
             * call the callback. */
            irgen_w_prv_ns_callback p_callback = (irgen_w_prv_ns_callback) (p_instance_ctrl->p_callback);
            p_callback(p_args);
        }

#else

        /* If the project is not Trustzone Secure, then it will never need to change security state in
         * order to call the callback. */
        p_instance_ctrl->p_callback(p_args);
#endif
        if (NULL != p_instance_ctrl->p_callback_memory)
        {
            /* Restore callback memory in case this is a nested interrupt. */
            *p_instance_ctrl->p_callback_memory = args;
        }
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Get the number of words in the Code or Repeat FIFO, including any pending digital or paint data not yet
 * written to the FIFO.
 *
 * @retval FSP_SUCCESS                 The number of words was obtained successfully.
 * @retval FSP_ERR_OVERFLOW            The FIFO has overflowed due to the pending data.
 **********************************************************************************************************************/
static fsp_err_t irgen_w_get_fifo_words (irgen_w_instance_ctrl_t * p_instance_ctrl,
                                         irgen_fifo_t              fifo_type,
                                         uint8_t                 * p_fifo_words)
{
    uint8_t             fifo_words;
    irgen_w_message_t * p_message;
    fsp_err_t           err = FSP_SUCCESS;

    if (IRGEN_FIFO_CODE == fifo_type)
    {
        uint8_t code_fifo_full = IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_FULL;

        if (code_fifo_full)
        {
            fifo_words = IRGEN_W_CODE_FIFO_MAX_WORDS;
        }
        else
        {
            fifo_words = IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_WRDS;

#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
            fifo_words--;
#endif
        }

        /* If pending data exist, increment code_fifo_words. */
        p_message = &p_instance_ctrl->pending_message_code_fifo;
        if (((IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type) &&
             (0U != p_message->digital.length)) ||
            ((IRGEN_W_MESSAGE_TYPE_PAINT == p_message->paint.message_type0) &&
             (0U != p_message->paint.duration0)))
        {
            if (IRGEN_W_CODE_FIFO_MAX_WORDS == fifo_words)
            {
                err = FSP_ERR_OVERFLOW;
            }
            else
            {
                fifo_words++;
            }
        }
    }
    else
    {
        uint8_t rep_fifo_full = IRGEN->IRGEN_STATUS_REG_b.IRGEN_REP_FIFO_FULL;

        if (rep_fifo_full)
        {
            fifo_words = IRGEN_W_REPEAT_FIFO_MAX_WORDS;
        }
        else
        {
            fifo_words = IRGEN->IRGEN_STATUS_REG_b.IRGEN_REP_FIFO_WRDS;

#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
            fifo_words--;
#endif
        }

        /* If pending data exist, increment rep_fifo_words. */
        p_message = &p_instance_ctrl->pending_message_repeat_fifo;
        if (((IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type) &&
             (0U != p_message->digital.length)) ||
            ((IRGEN_W_MESSAGE_TYPE_PAINT == p_message->paint.message_type0) &&
             (0U != p_message->paint.duration0)))
        {
            if (IRGEN_W_REPEAT_FIFO_MAX_WORDS == fifo_words)
            {
                err = FSP_ERR_OVERFLOW;
            }
            else
            {
                fifo_words++;
            }
        }
    }

    *p_fifo_words = fifo_words;

    return err;
}

/*******************************************************************************************************************//**
 * Write a 32-bit data value to the Code or Repeat FIFO.
 *
 * @retval FSP_SUCCESS                 Data is written to the FIFO successfully.
 * @retval FSP_ERR_OVERFLOW            FIFO is full.
 **********************************************************************************************************************/
static fsp_err_t irgen_w_write_fifo (irgen_fifo_t fifo_type, uint32_t data)
{
    if (IRGEN_FIFO_CODE == fifo_type)
    {
        FSP_ERROR_RETURN(0U == IRGEN->IRGEN_STATUS_REG_b.IRGEN_CODE_FIFO_FULL, FSP_ERR_OVERFLOW);
    }
    else
    {
        FSP_ERROR_RETURN(0U == IRGEN->IRGEN_STATUS_REG_b.IRGEN_REP_FIFO_FULL, FSP_ERR_OVERFLOW);
    }

    irgen_w_message_t * p_message = (irgen_w_message_t *) &data;

    if (IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type)
    {
        /* The length field of a digital message encodes as the number of valid bits minus 1.
         * Subtract 1 only here, right before writing to the FIFO. */
        p_message->digital.length -= (uint8_t) 1U;
    }

    if (IRGEN_FIFO_CODE == fifo_type)
    {
        IRGEN->IRGEN_CODE_FIFO_REG = data;
    }
    else
    {
        IRGEN->IRGEN_REPEAT_FIFO_REG = data;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Append digital data to a digital message, and write it to the Code or Repeat FIFO each time a digital message
 * is fully packed.
 *
 * @retval FSP_SUCCESS                 Data is written to the FIFO successfully.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_OVERFLOW            FIFO is full.
 **********************************************************************************************************************/
static fsp_err_t irgen_w_append_and_write_digital_message (irgen_w_instance_ctrl_t * p_instance_ctrl,
                                                           irgen_fifo_t              fifo_type,
                                                           uint8_t const           * p_data,
                                                           uint16_t                  data_bits)
{
    uint32_t            payload      = 0U; /* Bits accumulated so far. */
    uint16_t            payload_bits = 0U; /* Number of valid bits in payload. */
    irgen_w_message_t * p_message;
    fsp_err_t           err;

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(0U != data_bits);
#endif

    /* Set a pointer to pending messages. */
    if (IRGEN_FIFO_CODE == fifo_type)
    {
        p_message = &p_instance_ctrl->pending_message_code_fifo;
    }
    else
    {
        p_message = &p_instance_ctrl->pending_message_repeat_fifo;
    }

    /* Read a pending digital/paint message. */
    if (IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type)
    {
        /* Copy a pending digital message (payload, length). */
        payload      = p_message->digital.payload;
        payload_bits = p_message->digital.length;
    }
    else
    {
        /* If a pending paint message exists, write it to Code FIFO first. */
        if (0U != p_message->paint.duration0)
        {
            err = irgen_w_write_fifo(fifo_type, p_message->data);
            memset(p_message, 0, sizeof(irgen_w_message_t));
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
        }
    }

    /* Pack incoming bits to "payload" (up to IRGEN_W_DIGITAL_MESSAGE_MAX_PAYLOAD_LEN_IN_BITS).
     * Write it to Code FIFO if fully packed. */
    uint16_t append_bits;                /* Number of bits to append to "payload". */
    uint16_t remaining_bits = data_bits; /* Remaining data bits. */
    uint8_t  bit_pos        = 0U;        /* Current bit position within one data item. (0 = MSB) */
    uint8_t  data           = 0U;        /* Data item read from p_data. */

    while (0U != remaining_bits)
    {
        append_bits = (uint16_t) IRGEN_W_DIGITAL_MESSAGE_MAX_PAYLOAD_LEN_IN_BITS - payload_bits;

        if (remaining_bits < append_bits)
        {
            append_bits = remaining_bits;
        }

        remaining_bits -= append_bits;
        payload_bits   += append_bits;

        while (0U != append_bits)
        {
            if (0U == bit_pos)
            {
                data = *p_data++;
            }

            payload = (payload << 1U) | ((data >> (7U - bit_pos)) & 1U);
            bit_pos = (bit_pos + 1U) & 7U; /* 0..7, wraps back to 0. */
            append_bits--;
        }

        if (IRGEN_W_DIGITAL_MESSAGE_MAX_PAYLOAD_LEN_IN_BITS == payload_bits)
        {
            irgen_w_message_t message;

            message.digital.message_type = IRGEN_W_MESSAGE_TYPE_DIGITAL;
            message.digital.payload      = payload & 0x03FFFFFFU;
            message.digital.length       = (uint8_t) payload_bits & 0x001FU;

            err = irgen_w_write_fifo(fifo_type, message.data);
            memset(p_message, 0, sizeof(irgen_w_message_t));
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

            payload_bits = 0U;
            payload      = 0U;
        }
    }

    /* Store the remaining bits that is not written to the FIFO as a pending digital message.
     * Keep "payload_bits" as the actual bit count (not subtracted by 1) so that 0 bit (nothing pending) and
     * 1 bit can be distinguished. The encoding (subtracted by 1) is applied only when this message is written
     * to the FIFO. */
    p_message->digital.message_type = IRGEN_W_MESSAGE_TYPE_DIGITAL;
    p_message->digital.payload      = payload & 0x03FFFFFFU;
    p_message->digital.length       = (uint8_t) payload_bits & 0x001FU;

    /* Check if an overflow will occur when the pending digital data is written to Code/Repeat FIFO. */
    if (0U != payload_bits)
    {
        uint8_t fifo_words;

        err = irgen_w_get_fifo_words(p_instance_ctrl, fifo_type, &fifo_words);
        if (FSP_SUCCESS != err)
        {
            memset(p_message, 0, sizeof(irgen_w_message_t));

            return err;
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Append paint data to a paint message, and write it to the Code or Repeat FIFO each time two paint data items
 * are appended.
 *
 * @retval FSP_SUCCESS                 Data is written to the FIFO successfully.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_INVALID_ARGUMENT    Argument has an invalid value.
 * @retval FSP_ERR_OVERFLOW            FIFO is full.
 **********************************************************************************************************************/
static fsp_err_t irgen_w_append_and_write_paint_message (irgen_w_instance_ctrl_t  * p_instance_ctrl,
                                                         irgen_fifo_t               fifo_type,
                                                         irgen_paint_data_t const * p_data,
                                                         uint16_t                   data_length)
{
    irgen_w_message_t * p_message;
    fsp_err_t           err;
    uint16_t            paint_data_count = 0U;
    irgen_paint_data_t  paint_data[IRGEN_W_PAINT_MESSAGE_MAX_ITEMS] = {{IRGEN_SYMBOL_TYPE_SPACE, 0U}};

#if IRGEN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(0U != data_length);

    for (uint16_t i = 0; i < data_length; i++)
    {
        /* The duration of paint data must be between 1 and 0x3FFF. */
        FSP_ERROR_RETURN(0x3FFFU >= p_data[i].duration, FSP_ERR_INVALID_ARGUMENT);
        FSP_ERROR_RETURN(0U != p_data[i].duration, FSP_ERR_INVALID_ARGUMENT);
    }
#endif

    /* Set a pointer to pending messages. */
    if (IRGEN_FIFO_CODE == fifo_type)
    {
        p_message = &p_instance_ctrl->pending_message_code_fifo;
    }
    else
    {
        p_message = &p_instance_ctrl->pending_message_repeat_fifo;
    }

    /* Read a pending digital/paint message. */
    if (IRGEN_W_MESSAGE_TYPE_DIGITAL == p_message->digital.message_type)
    {
        /* If a pending digital message exists, write it to Code FIFO first. */
        if (0U != p_message->digital.length)
        {
            err = irgen_w_write_fifo(fifo_type, p_message->data);
            memset(p_message, 0, sizeof(irgen_w_message_t));
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
        }
    }
    else
    {
        /* Copy a pending paint message (symbol_type0, duration0).
         * Maximum number of pending paint message is one. */
        if (0U != p_message->paint.duration0)
        {
            paint_data[0].symbol_type = (irgen_symbol_type_t) p_message->paint.symbol_type0;
            paint_data[0].duration    = p_message->paint.duration0;
            paint_data_count          = 1U;
        }
    }

    /* Pack incoming paint data to paint_data (up to two data items).
     * Write it to Code FIFO if fully packed. */
    uint16_t remaining_length = data_length; /* Remaining data length. */
    uint16_t append_length;                  /* Length to pack paint data to paint_data. */

    while (0U != remaining_length)
    {
        append_length = (uint16_t) IRGEN_W_PAINT_MESSAGE_MAX_ITEMS - paint_data_count;

        if (remaining_length < append_length)
        {
            append_length = remaining_length;
        }

        remaining_length -= append_length;

        while (0U != append_length)
        {
            paint_data[paint_data_count].symbol_type = p_data->symbol_type;
            paint_data[paint_data_count].duration    = p_data->duration;

            p_data++;
            paint_data_count++;
            append_length--;
        }

        if ((uint16_t) IRGEN_W_PAINT_MESSAGE_MAX_ITEMS == paint_data_count)
        {
            irgen_w_message_t message;

            message.paint.message_type0 = IRGEN_W_MESSAGE_TYPE_PAINT;
            message.paint.symbol_type0  = paint_data[0].symbol_type;
            message.paint.duration0     = paint_data[0].duration & 0x3FFFU;
            message.paint.message_type1 = IRGEN_W_MESSAGE_TYPE_PAINT;
            message.paint.symbol_type1  = paint_data[1].symbol_type;
            message.paint.duration1     = paint_data[1].duration & 0x3FFFU;

            err = irgen_w_write_fifo(fifo_type, message.data);
            memset(p_message, 0, sizeof(irgen_w_message_t));
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

            paint_data[0].duration = 0U;
            paint_data[1].duration = 0U;
            paint_data_count       = 0U;
        }
    }

    /* Store the remaining paint data that is not written to the FIFO as a pending paint message. */
    p_message->paint.message_type0 = IRGEN_W_MESSAGE_TYPE_PAINT;
    p_message->paint.symbol_type0  = paint_data[0].symbol_type;
    p_message->paint.duration0     = paint_data[0].duration & 0x3FFFU;
    p_message->paint.message_type1 = IRGEN_W_MESSAGE_TYPE_PAINT;
    p_message->paint.symbol_type1  = 0U;
    p_message->paint.duration1     = 0U;

    /* Check if an overflow will occur when the pending paint data is written to Code/Repeat FIFO. */
    if (0U != paint_data_count)
    {
        uint8_t fifo_words;

        err = irgen_w_get_fifo_words(p_instance_ctrl, fifo_type, &fifo_words);
        if (FSP_SUCCESS != err)
        {
            memset(p_message, 0, sizeof(irgen_w_message_t));

            return err;
        }
    }

    return FSP_SUCCESS;
}

/* End of file R_IRGEN_W. */
