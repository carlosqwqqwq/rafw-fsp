/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * Includes
 **********************************************************************************************************************/
#include <stdint.h>
#include "bsp_api.h"
#include "r_kbscn_w.h"
#include "bsp_common.h"
#include "fsp_common_api.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Macro used to determine if the module is open */
#define KBSCN_W_OPEN          (0xFFFFFFFFU)
#define KBSCN_W_CLOSED        (0x00000000U)
#define KBSCN_W_FIFO_DEPTH    (13U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * kbscn_w_prv_ns_callback)(kbscn_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile kbscn_w_prv_ns_callback)(kbscn_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

/* ISR function prototypes. */
void kbscn_w_gen_isr(void);

static fsp_err_t r_kbscn_w_init(kbscn_w_instance_ctrl_t * const p_instance_ctrl, kbscn_cfg_t const * const p_cfg);
static fsp_err_t r_kbscn_w_init_matrix(kbscn_w_instance_ctrl_t * const p_instance_ctrl);
static void      r_kbscn_w_enable_irq(IRQn_Type const irq, uint32_t priority, void * p_context);
static void      r_kbscn_w_disable_irq(IRQn_Type const irq);
static uint32_t  r_kbscn_w_clock_is_enabled(void);
static void      r_kbscn_w_call_callback(kbscn_w_instance_ctrl_t * p_ctrl, kbscn_callback_args_t * p_args);
static void      r_kbscn_w_fifo_read(kbscn_w_instance_ctrl_t * p_ctrl,
                                     kbscn_fifo_message_t    * msg_rd_ptr,
                                     uint8_t                 * msg_num_read,
                                     uint8_t                   capacity);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* KBSCN_W Implementation of KBSCN Interface  */
const kbscn_api_t g_kbscn_on_kbscn_w =
{
    .open                 = R_KBSCN_W_Open,
    .close                = R_KBSCN_W_Close,
    .enable               = R_KBSCN_W_Enable,
    .disable              = R_KBSCN_W_Disable,
    .inactivityTimeoutSet = R_KBSCN_W_InactivityTimeoutSet,
    .fifoReset            = R_KBSCN_W_FifoReset,
    .callbackSet          = R_KBSCN_W_CallbackSet
};

/*******************************************************************************************************************//**
 * @addtogroup KBSCN_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initializes the scanner clock, timing, matrix mapping, and callback state. Implements @ref kbscn_api_t::open.
 * GPIO pad modes must be configured separately before scanning.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_Open
 *
 * @param[out] p_ctrl                  Pointer to the instance control structure.
 * @param[in]  p_cfg                   Configuration structure which contains all the user provided configurations.
 *
 * @retval FSP_SUCCESS                  Scanner initialization completed without starting scanning.
 * @retval FSP_ERR_ASSERTION            p_ctrl, p_cfg, p_cfg->p_fifo_buffer, or p_cfg->p_extend is NULL.
 * @retval FSP_ERR_INVALID_ARGUMENT     Matrix dimensions or inactivity timeout exceed their maximum,
 *                                      or FIFO buffer length is smaller than KBSCN_W_FIFO_DEPTH.
 * @retval FSP_ERR_ALREADY_OPEN         Module is already open.
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_Open (kbscn_ctrl_t * const p_ctrl, const kbscn_cfg_t * p_cfg)
{
    fsp_err_t                 err             = FSP_SUCCESS;
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;

#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_fifo_buffer);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(p_cfg->inactive_timeout <= KBSCN_W_INACT_TMO_MAX, FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(p_cfg->fifo_buffer_length >= KBSCN_W_FIFO_DEPTH, FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(KBSCN_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ERROR_RETURN(bsp_pd_is_up_check(BSP_PD_COM), FSP_ERR_INVALID_HW_CONDITION); /* Kbscn power domain must be up */
#endif

    /* Initialize registers with the clock on before scanning begins. */
    err = r_kbscn_w_init(p_instance_ctrl, p_cfg);

    if (err == FSP_SUCCESS)            /* Initialization successful */
    {
        /* Set driver status to open */
        p_instance_ctrl->open = KBSCN_W_OPEN;
    }
    else
    {
        /* Initialization failed; do not leave the KBSCN clock running. */
        CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_KBSCN_ENABLE_Msk; /* atomic operation */
    }

    return err;
}

/*******************************************************************************************************************//**
 * Stops scanning, disables the IRQ, gates the clock, and closes the instance. Implements @ref kbscn_api_t::close.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_Close
 *
 * @retval FSP_SUCCESS             The KBSCN_W was successfully uninitialized
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_Close (kbscn_ctrl_t * const p_ctrl)
{
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;

#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    KBSCN->KBSCN_CTRL_REG_b.KBSCN_EN = 0;
    r_kbscn_w_disable_irq(p_instance_ctrl->p_cfg->kbscn_irq);
    CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_KBSCN_ENABLE_Msk; /* atomic operation */

    /* Set state to closed */
    p_instance_ctrl->open = KBSCN_W_CLOSED;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enables the scanner clock and a valid IRQ, then starts matrix scanning. Implements @ref kbscn_api_t::enable.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_Enable
 *
 * @retval FSP_SUCCESS             Scan Key Matrix enabled successfully
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_Enable (kbscn_ctrl_t * const p_ctrl)
{
#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    KBSCN->KBSCN_CTRL_REG_b.KBSCN_EN = 1;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops scanning, disables the IRQ, and gates the clock without resetting the FIFO.
 * Implements @ref kbscn_api_t::disable.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_Disable
 *
 * @retval FSP_SUCCESS             Scan Key Matrix disabled successfully
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_Disable (kbscn_ctrl_t * const p_ctrl)
{
#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Stop the scanner */
    KBSCN->KBSCN_CTRL_REG_b.KBSCN_EN = 0;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set KBSCN_W inactivity timeout interval. Measured in scan cycles. Implements @ref kbscn_api_t::inactivityTimeoutSet
 * A timeout value of 0 disables inactivity scan stop.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_InactivityTimeoutSet
 *
 * @retval FSP_SUCCESS              KBSCN_W inactivity behavior is configured successfully
 * @retval FSP_ERR_ASSERTION        p_ctrl was NULL
 * @retval FSP_ERR_INVALID_ARGUMENT The inactive_timeout parameter is greater than maximum supported value
 * @retval FSP_ERR_NOT_OPEN         The module has not been opened
 * @retval FSP_ERR_NOT_ENABLED      The KBSCN clock is disabled
 *
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_InactivityTimeoutSet (kbscn_ctrl_t * const p_ctrl, uint8_t const inactive_timeout)
{
#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(inactive_timeout <= KBSCN_W_INACT_TMO_MAX, FSP_ERR_INVALID_ARGUMENT);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* The clock is on after Open, but may be gated by Disable. */
    if (!r_kbscn_w_clock_is_enabled())
    {
        return FSP_ERR_NOT_ENABLED;
    }

    if (KBSCN_W_INACT_TMO_ZERO == inactive_timeout)
    {
        KBSCN->KBSCN_CTRL_REG_b.KBSCN_INACTIVE_EN = 0;

        return FSP_SUCCESS;
    }

    KBSCN->KBSCN_CTRL_REG_b.KBSCN_INACTIVE_TIME = (uint32_t) inactive_timeout & KBSCN_W_INACT_TMO_MAX;
    KBSCN->KBSCN_CTRL_REG_b.KBSCN_INACTIVE_EN   = 1;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reset KBSCN_W FIFO. Implements @ref kbscn_api_t::fifoReset
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_FifoReset
 *
 * @retval FSP_SUCCESS              KBSCN_W FIFO is reset
 * @retval FSP_ERR_ASSERTION        p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN         The module has not been opened
 * @retval FSP_ERR_NOT_ENABLED      The KBSCN clock is disabled
 *
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_FifoReset (kbscn_ctrl_t * const p_ctrl)
{
#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* The FIFO may be reset before Enable while Open still owns the clock. */
    if (!r_kbscn_w_clock_is_enabled())
    {
        return FSP_ERR_NOT_ENABLED;
    }

    KBSCN->KBSCN_CTRL_REG_b.KBSCN_RESET_FIFO = 1;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates callback state while open, including when the scanner clock is disabled.
 * Implements @ref kbscn_api_t::callbackSet. Callback argument memory is separate from the configured FIFO buffer.
 *
 * Example:
 * @snippet r_kbscn_w_example.c R_KBSCN_W_CallbackSet
 *
 * @param[in,out] p_api_ctrl             Pointer to the instance control structure.
 * @param[in]     p_callback             Callback invoked by the scanner ISR.
 * @param[in]     p_context              Optional context passed to the callback.
 * @param[in]     p_callback_memory      Application-provided storage for callback arguments.
 *                                       Required for a non-secure callback.
 *
 * @retval  FSP_SUCCESS                  Callback was successfully updated.
 * @retval  FSP_ERR_ASSERTION            p_api_ctrl or p_callback is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback_memory is NULL or is not in non-secure memory when
 *                                       p_callback is non-secure.
 **********************************************************************************************************************/
fsp_err_t R_KBSCN_W_CallbackSet (kbscn_ctrl_t * const          p_api_ctrl,
                                 void (                      * p_callback)(kbscn_callback_args_t *),
                                 void const * const            p_context,
                                 kbscn_callback_args_t * const p_callback_memory)
{
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) p_api_ctrl;
#if (1 == KBSCN_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(KBSCN_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
#if BSP_TZ_SECURE_BUILD
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    kbscn_callback_args_t * const p_callback_memory_checked =
        cmse_check_pointed_object(p_callback_memory, CMSE_AU_NONSECURE);

    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range((void *) p_context, 1U, CMSE_AU_NONSECURE),
                         FSP_ERR_INVALID_POINTER);
    }

    p_instance_ctrl->p_callback = callback_is_secure ? p_callback :
                                  (void (*)(kbscn_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_instance_ctrl->p_callback = p_callback;
#endif
    p_instance_ctrl->p_context         = p_context;
    p_instance_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*********************************************************************************************************************
 * KBSCN_W Callback ISR for new fifo message, fifo errors (ovf/unr) and inactivity timeout interrupt.
 **********************************************************************************************************************/
void kbscn_w_gen_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    /* Recover ISR context saved in open. */
    kbscn_w_instance_ctrl_t * p_instance_ctrl = (kbscn_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    uint32_t kb_status;
    kb_status = KBSCN->KBSCN_STATUS_REG;
    kbscn_event_t event = (kbscn_event_t) 0;

    kbscn_callback_args_t args = {0};
    args.p_fifo_buffer = p_instance_ctrl->p_cfg->p_fifo_buffer;

    if ((kb_status & KBSCN_KBSCN_STATUS_REG_KBSCN_MES_IRQ_STATUS_Msk))
    {
        event |= KBSCN_EVENT_FIFO_MSG;
        r_kbscn_w_fifo_read(p_instance_ctrl,
                            args.p_fifo_buffer,
                            &args.msg_num,
                            p_instance_ctrl->p_cfg->fifo_buffer_length);
    }

    if (kb_status & (KBSCN_KBSCN_STATUS_REG_KBSCN_INACTIVE_IRQ_STATUS_Msk))
    {
        event |= KBSCN_EVENT_KEY_INACTIVITY;
    }

    if (kb_status & KBSCN_KBSCN_STATUS_REG_KBSCN_FIFO_OVERFL_Msk)
    {
        event |= KBSCN_EVENT_FIFO_OVF;
    }

    if (kb_status & KBSCN_KBSCN_STATUS_REG_KBSCN_FIFO_UNDERFL_Msk)
    {
        event |= KBSCN_EVENT_FIFO_UNF;
    }

    args.event = event;
    if (NULL != p_instance_ctrl->p_callback)
    {
        r_kbscn_w_call_callback(p_instance_ctrl, &args);
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/**
 * @} (end addtogroup KBSCN_W)
 */

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*********************************************************************************************************************//**
 * Initializes the KBSCN peripheral and applies base configuration.
 *
 * @param[in,out]  p_instance_ctrl             Pointer to KBSCN instance control block.
 * @param[in]      p_cfg                       Pointer to user configuration.
 *
 * @retval FSP_SUCCESS                         Initialization completed successfully.
 * @retval FSP_ERR_INVALID_ARGUMENT            Invalid matrix configuration was provided.
 **********************************************************************************************************************/
static fsp_err_t r_kbscn_w_init (kbscn_w_instance_ctrl_t * const p_instance_ctrl, kbscn_cfg_t const * const p_cfg)
{
    /* Enable the KBSCN clock before accessing any scanner configuration registers. */
    CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_KBSCN_ENABLE_Msk; /* atomic operation */

    p_instance_ctrl->p_cfg = p_cfg;
    const kbscn_w_extended_cfg_t * kbscn_extend_struct = p_cfg->p_extend;
    if (NULL != kbscn_extend_struct)
    {
        if (!kbscn_extend_struct->select_divn) /* Select clock divider */
        {
            CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_KBSCN_CLK_SEL_Msk;
        }
        else
        {
            CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_KBSCN_CLK_SEL_Msk;
        }

        uint32_t temp = KBSCN->KBSCN_CTRL_REG;
        temp |= kbscn_extend_struct->irq_mask &
                (KBSCN_KBSCN_CTRL_REG_KBSCN_IRQ_FIFO_MASK_Msk | KBSCN_KBSCN_CTRL_REG_KBSCN_IRQ_INACTIVE_MASK_Msk |
                 KBSCN_KBSCN_CTRL_REG_KBSCN_IRQ_MESSAGE_MASK_Msk);
        temp |= kbscn_extend_struct->clock_div & KBSCN_KBSCN_CTRL_REG_KBSCN_CLKDIV_Msk;
        KBSCN->KBSCN_CTRL_REG = temp;
    }

    uint32_t temp_val = KBSCN->KBSCN_CTRL_REG;

    /* Configure inactivity behavior from timeout only: 0 disables, non-zero enables and programs timeout. */
    if (KBSCN_W_INACT_TMO_ZERO != p_cfg->inactive_timeout)
    {
        FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_CTRL_REG, KBSCN_INACTIVE_EN, temp_val, 1U);
        FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_CTRL_REG, KBSCN_INACTIVE_TIME, temp_val, p_cfg->inactive_timeout);
    }
    else
    {
        FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_CTRL_REG, KBSCN_INACTIVE_EN, temp_val, 0U);
    }

    KBSCN->KBSCN_CTRL_REG = temp_val;

    /* Set Row Scanning time interval for active and sleep modes */
    KBSCN->KBSCN_CTRL2_REG_b.KBSCN_ROW_ACTIVE_TIME    = p_cfg->row_scan_active_time;
    KBSCN->KBSCN_CTRL2_REG_b.KBSCN_LP_ROW_ACTIVE_TIME = (uint8_t) p_cfg->sleep_row_scan_active_time;

    /* Set debounce time for key press/release actiivity */
    temp_val = KBSCN->KBSCN_DEBOUNCE_REG;
    FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_DEBOUNCE_REG, KBSCN_DEBOUNCE_PRESS_TIME, temp_val, p_cfg->debounce_press_time);
    FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_DEBOUNCE_REG, KBSCN_DEBOUNCE_RELEASE_TIME, temp_val,
                          p_cfg->debounce_release_time);
    FSP_REG_VAR_FIELD_SET(KBSCN, KBSCN_DEBOUNCE_REG, KBSCN_DEBOUNCE_TYPE, temp_val, p_cfg->debounce_type);
    KBSCN->KBSCN_DEBOUNCE_REG = temp_val;

    fsp_err_t err = r_kbscn_w_init_matrix(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err); /* If init fails skip irq enable */

    if (kbscn_extend_struct->irq_mask)
    {
        r_kbscn_w_enable_irq(p_instance_ctrl->p_cfg->kbscn_irq, p_instance_ctrl->p_cfg->kbscn_irq_prio,
                             p_instance_ctrl);
    }
    else
    {
        return FSP_ERR_INVALID_ARGUMENT; /* If Irq fails to enable, init has to run again */
    }

    /* Set callback and context pointers, if configured */
    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;

    return FSP_SUCCESS;
}

/*********************************************************************************************************************//**
 * Configures row/column matrix size and pin mapping registers.
 *
 * @param[in]  p_instance_ctrl                 Pointer to KBSCN instance control block.
 *
 * @retval FSP_SUCCESS                         Matrix was configured successfully.
 * @retval FSP_ERR_INVALID_ARGUMENT            Row/column count is outside supported range.
 **********************************************************************************************************************/
static fsp_err_t r_kbscn_w_init_matrix (kbscn_w_instance_ctrl_t * const p_instance_ctrl)
{
#if KBSCN_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(p_instance_ctrl->p_cfg->rows_num <= KBSCN_W_MAX_ROWS, FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(p_instance_ctrl->p_cfg->cols_num <= KBSCN_W_MAX_COLS, FSP_ERR_INVALID_ARGUMENT);
#endif
    KBSCN->KBSCN_MATRIX_SIZE_REG = ((uint32_t) p_instance_ctrl->p_cfg->rows_num - 1U) +
                                   (((uint32_t) p_instance_ctrl->p_cfg->cols_num - 1U) << 4U);

    static uint32_t * kbscn_cfg_base_addr = (uint32_t *) &(KBSCN->KBSCN_P0_00_MODE_REG);
    static uint8_t    row_pin_idx;
    static uint8_t    col_pin_idx;
    for (uint32_t rows = 0U; rows < p_instance_ctrl->p_cfg->rows_num; rows++)
    {
        row_pin_idx = CONV_PORT_PIN_TO_INDEX(p_instance_ctrl->p_cfg->rows[rows]);
        if (row_pin_idx == UNUSED_INDEX)
        {
            FSP_ASSERT(row_pin_idx == UNUSED_INDEX)
        }

        uint32_t * kbscn_cfg_reg = kbscn_cfg_base_addr + row_pin_idx;
        *kbscn_cfg_reg = (3U << 5U) + (uint32_t) rows;
    }

    for (uint32_t cols = 0U; cols < p_instance_ctrl->p_cfg->cols_num; cols++)
    {
        col_pin_idx = CONV_PORT_PIN_TO_INDEX(p_instance_ctrl->p_cfg->cols[cols]);
        if (col_pin_idx == UNUSED_INDEX)
        {
            FSP_ASSERT(col_pin_idx == UNUSED_INDEX)
        }

        uint32_t * kbscn_cfg_reg = kbscn_cfg_base_addr + col_pin_idx;
        *kbscn_cfg_reg = (1U << 6U) + (uint32_t) cols;
    }

    return FSP_SUCCESS;
}

/*********************************************************************************************************************
 * Configures and enables interrupt if it is a valid vector number.
 *
 * @param[in]  irq                     Interrupt number
 * @param[in]  priority                NVIC priority of the interrupt
 * @param[in]  p_context               The interrupt context is a pointer to data required in the ISR.
 **********************************************************************************************************************/
static void r_kbscn_w_enable_irq (IRQn_Type const irq, uint32_t priority, void * p_context)
{
    if (irq >= 0)
    {
        R_BSP_IrqCfgEnable(irq, priority, p_context);
    }
}

/*********************************************************************************************************************
 * Disables interrupt if it is a valid vector number.
 *
 * @param[in]  irq                     Interrupt number
 **********************************************************************************************************************/
static void r_kbscn_w_disable_irq (IRQn_Type irq)
{
    /* Disable interrupts. */
    if (irq >= 0)
    {
        R_BSP_IrqDisable(irq);
        R_FSP_IsrContextSet(irq, NULL);
    }
}

static uint32_t r_kbscn_w_clock_is_enabled (void)
{
    return CRG_COM->CLK_COM_REG_b.KBSCN_ENABLE;
}

/*********************************************************************************************************************//**
 * Invokes the user callback and safely handles callback argument storage.
 *
 * @param[in]      p_ctrl                      Pointer to KBSCN instance control block.
 * @param[in,out]  p_args                      Callback argument structure.
 **********************************************************************************************************************/
static void r_kbscn_w_call_callback (kbscn_w_instance_ctrl_t * p_ctrl, kbscn_callback_args_t * p_args)
{
    kbscn_callback_args_t args = {0};

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    kbscn_callback_args_t * p_args_memory = p_ctrl->p_callback_memory;
    p_args->p_context = p_ctrl->p_context;
    if (NULL == p_args_memory)
    {
        /* Use callback arguments on the stack for a secure callback. */
        p_args_memory = p_args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested interrupt. */
        args = *p_args_memory;

        *p_args_memory = *p_args;
    }

#if BSP_TZ_SECURE_BUILD
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        p_ctrl->p_callback(p_args_memory);
    }
    else
    {
        kbscn_w_prv_ns_callback p_callback = (kbscn_w_prv_ns_callback) p_ctrl->p_callback;
        p_callback(p_args_memory);
    }

#else
    p_ctrl->p_callback(p_args_memory);
#endif

    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

/*********************************************************************************************************************//**
 * Reads available FIFO entries into the provided message buffer.
 *
 * @param[in]   p_ctrl                         Pointer to KBSCN instance control block.
 * @param[out]  msg_rd_ptr                     Destination buffer for FIFO messages.
 * @param[out]  msg_num_read                   Number of messages copied to msg_rd_ptr.
 * @param[in]   capacity                       Maximum messages that can be written to msg_rd_ptr.
 **********************************************************************************************************************/
static void r_kbscn_w_fifo_read (kbscn_w_instance_ctrl_t * p_ctrl,
                                 kbscn_fifo_message_t    * msg_rd_ptr,
                                 uint8_t                 * msg_num_read,
                                 uint8_t                   capacity)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    uint32_t msg_raw;
    uint8_t  i = 0U;

    while (i < capacity)
    {
        msg_raw = KBSCN->KBSCN_MESSAGE_KEY_REG;

        /* FIFO drained: the sentinel is not a key event, so don't store it. */
        if (KBSCN_W_FIFO_LAST_ENTRY == msg_raw)
        {
            break;
        }

        msg_rd_ptr[i].column =
            (uint16_t) ((msg_raw & KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEYID_COLUMN_Msk) >>
                        KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEYID_COLUMN_Pos);
        msg_rd_ptr[i].row =
            (uint16_t) ((msg_raw & KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEYID_ROW_Msk) >>
                        KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEYID_ROW_Pos);
        msg_rd_ptr[i].key_state =
            (uint16_t) ((msg_raw & KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEY_STATE_Msk) >>
                        KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_KEY_STATE_Pos);
        msg_rd_ptr[i].last_entry =
            (uint16_t) ((msg_raw & KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_LAST_ENTRY_Msk) >>
                        KBSCN_KBSCN_MESSAGE_KEY_REG_KBSCN_LAST_ENTRY_Pos);
        i++;
    }

    *msg_num_read = i;
}
