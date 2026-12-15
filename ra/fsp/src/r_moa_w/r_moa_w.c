/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_moa_w.h"
#include "r_moa_w_matrix.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "MOA " in ASCII. Used to determine whether the control block is open. */
#define MOA_W_OPEN                (0x4D4F4120U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * moa_prv_ns_callback)(moa_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile moa_prv_ns_callback)(moa_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static moa_event_t r_moa_event_from_status_reg(uint32_t status_reg);
static void        r_moa_isr(uint32_t status_reg, void const * p_context);
static fsp_err_t   r_moa_translate_status(moa_matrix_status_t status);
static uintptr_t   r_moa_matrix_data_address(moa_matrix_src_t const * p_matrix);
static void        r_moa_input_instance_init(moa_matrix_src_t const * p_matrix, moa_matrix_instance_f32_t * p_instance);

void moa_w_int_isr(void);

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_moa_input_param_check(moa_matrix_src_t const * p_matrix);
static fsp_err_t r_moa_matrix_param_check(uint16_t num_rows, uint16_t num_cols, uintptr_t data_address);

#endif

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** MOA HAL API implementation. */
const moa_api_t g_moa_on_moa_w =
{
    .open        = R_MOA_W_Open,
    .close       = R_MOA_W_Close,
    .matrixOp    = R_MOA_W_MatrixOp,
    .callbackSet = R_MOA_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup MOA_W
 * @{
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Open the MOA driver. Resets the MOA, binds the caller-supplied control block to the MOA IRQ and enables the
 * interrupt.
 *
 * @param[in,out] p_api_ctrl  Pointer to a caller-allocated @ref moa_w_instance_ctrl_t.
 * @param[in]     p_cfg       Pointer to the MOA configuration.
 *
 * @retval FSP_SUCCESS               MOA opened successfully.
 * @retval FSP_ERR_ASSERTION         A required pointer is NULL.
 * @retval FSP_ERR_ALREADY_OPEN      The control block is already open.
 * @retval FSP_ERR_IRQ_BSP_DISABLED  The configured IRQ is invalid.
 **********************************************************************************************************************/
fsp_err_t R_MOA_W_Open (moa_ctrl_t * const p_api_ctrl, moa_cfg_t const * const p_cfg)
{
    moa_w_instance_ctrl_t * p_ctrl = (moa_w_instance_ctrl_t *) p_api_ctrl;

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ERROR_RETURN(MOA_W_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ERROR_RETURN(p_cfg->irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);
#endif

    p_ctrl->p_cfg             = p_cfg;
    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_context         = p_cfg->p_context;
    p_ctrl->p_callback_memory = NULL;

    p_ctrl->irq_ctx.p_callback = r_moa_isr;
    p_ctrl->irq_ctx.p_context  = p_ctrl;

    /* Disable the MOA to clear a possible stale bus error. Done before enabling the IRQ
     * because the MOA IRQ is level-triggered. */
    MOA->MOA_CTRL_REG_b.MOA_EN  = 0U;

    R_BSP_IrqCfgEnable(p_cfg->irq, p_cfg->ipl, &p_ctrl->irq_ctx);

    p_ctrl->open = MOA_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Close the MOA driver. Disables the MOA IRQ, disables the MOA (which also clears any latched bus error) and marks
 * the control block as closed.
 *
 * @param[in] p_api_ctrl  Pointer to a previously opened control block.
 *
 * @retval FSP_SUCCESS       MOA closed successfully.
 * @retval FSP_ERR_ASSERTION p_api_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN  The control block has not been opened.
 **********************************************************************************************************************/
fsp_err_t R_MOA_W_Close (moa_ctrl_t * const p_api_ctrl)
{
    moa_w_instance_ctrl_t * p_ctrl = (moa_w_instance_ctrl_t *) p_api_ctrl;

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(MOA_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);
    MOA->MOA_CTRL_REG_b.MOA_EN  = 0U;

    p_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Execute a matrix operation on the MOA. Blocking or IRQ-driven based on @ref moa_operation_request_t::blocking.
 *
 * @note The data of all input and output matrices must be aligned to a 32-byte boundary (@ref MOA_W_DATA_ALIGNMENT),
 *       and their number of rows and columns must be multiples of 8 (@ref MOA_W_DIMENSION_MULTIPLE).
 * @note A bus error (@ref MOA_EVENT_ERR_BUS) remains latched in the MOA until the MOA is disabled
 *       (MOA_CTRL_REG.MOA_EN = 0). Until then, subsequent operations fail with FSP_ERR_ABORTED. To recover,
 *       call @ref R_MOA_W_Close and then @ref R_MOA_W_Open, both of which disable the MOA.
 *
 * @param[in] p_api_ctrl  Pointer to a previously opened control block.
 * @param[in] p_request   Description of the operation to execute.
 *
 * @retval FSP_SUCCESS               Operation started (IRQ-driven) or completed (blocking).
 * @retval FSP_ERR_ASSERTION         A required pointer is NULL.
 * @retval FSP_ERR_NOT_OPEN          The control block has not been opened.
 * @retval FSP_ERR_INVALID_ARGUMENT  One or more arguments are inconsistent with the requested operation, or the format
 *                                   of an input matrix is invalid.
 * @retval FSP_ERR_INVALID_ALIGNMENT The data of an input or output matrix is not aligned to a 32-byte boundary.
 * @retval FSP_ERR_INVALID_SIZE      The number of rows or columns of a matrix is not a multiple of 8, or matrix
 *                                   dimensions exceed hardware limits.
 * @retval FSP_ERR_ABORTED           The hardware reported an error (size mismatch, bus error, etc.).
 **********************************************************************************************************************/
fsp_err_t R_MOA_W_MatrixOp (moa_ctrl_t * const p_api_ctrl, moa_operation_request_t const * const p_request)
{
    moa_w_instance_ctrl_t * p_ctrl = (moa_w_instance_ctrl_t *) p_api_ctrl;

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_request);
    FSP_ERROR_RETURN(MOA_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_request->p_src_a);
    FSP_ASSERT(NULL != p_request->p_dst);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    bool two_inputs = (MOA_OPERATION_SCALAR_ADD != p_request->operation) &&
                      (MOA_OPERATION_SCALAR_MUL != p_request->operation) &&
                      (MOA_OPERATION_CLIP != p_request->operation);

    /* Also checked without parameter checking, so that a missing p_src_b is never dereferenced. */
    FSP_ERROR_RETURN(!two_inputs || (NULL != p_request->p_src_b), FSP_ERR_INVALID_ARGUMENT);

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
    fsp_err_t err = r_moa_input_param_check(p_request->p_src_a);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    if (two_inputs)
    {
        err = r_moa_input_param_check(p_request->p_src_b);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    err = r_moa_matrix_param_check(p_request->p_dst->num_rows,
                                   p_request->p_dst->num_cols,
                                   (uintptr_t) p_request->p_dst->p_data);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    moa_matrix_instance_f32_t src_a;
    moa_matrix_instance_f32_t src_b;
    r_moa_input_instance_init(p_request->p_src_a, &src_a);
    if (two_inputs)
    {
        r_moa_input_instance_init(p_request->p_src_b, &src_b);
    }

    moa_matrix_dst_t * const  p_dst = p_request->p_dst;
    moa_matrix_instance_f32_t dst   =
    {
        .numRows = p_dst->num_rows,
        .numCols = p_dst->num_cols,
        .pData   = p_dst->p_data,
        .isCmplx = false,
    };

    /* The MOA derives whether the result is complex from the input matrices; the result of clip is always real.
     * Report it before the operation starts, as the callback of an IRQ-driven operation may run before moa_mat()
     * returns. */
    p_dst->is_complex = (MOA_OPERATION_CLIP != p_request->operation) &&
                        (src_a.isCmplx || (two_inputs && src_b.isCmplx));

    moa_matrix_status_t status = moa_mat(&src_a,
                                         two_inputs ? &src_b : NULL,
                                         &dst,
                                         MOA_FORMAT_Q15 == p_request->p_src_a->format,
                                         two_inputs && (MOA_FORMAT_Q15 == p_request->p_src_b->format),
                                         p_request->scalar_x,
                                         p_request->scalar_y,
                                         (moa_matrix_op_t) p_request->operation,
                                         !p_request->blocking);

    return r_moa_translate_status(status);
}

/*******************************************************************************************************************//**
 * Replace the user callback and context pointers at runtime, and optionally provide memory for the callback arguments.
 *
 * @param[in] p_api_ctrl         Pointer to a previously opened control block.
 * @param[in] p_callback         New callback function pointer, or NULL to disable notifications.
 * @param[in] p_context          New context pointer passed back to the callback.
 * @param[in] p_callback_memory  Memory for the callback arguments. Required (in non-secure memory) when p_callback is
 *                               a non-secure function called from a secure project; may be NULL otherwise.
 *
 * @retval FSP_SUCCESS                 Callback updated.
 * @retval FSP_ERR_ASSERTION           p_api_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN            The control block has not been opened.
 * @retval FSP_ERR_INVALID_POINTER     p_callback is non-secure and p_context is secure or invalid.
 * @retval FSP_ERR_NO_CALLBACK_MEMORY  p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_MOA_W_CallbackSet (moa_ctrl_t * const          p_api_ctrl,
                             void (*                     p_callback)(moa_callback_args_t *),
                             void * const                p_context,
                             moa_callback_args_t * const p_callback_memory)
{
    moa_w_instance_ctrl_t * p_ctrl = (moa_w_instance_ctrl_t *) p_api_ctrl;

#if MOA_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(MOA_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if (!callback_is_secure && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE),
                         FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    moa_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(moa_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/** @} (end addtogroup MOA_W) */

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/** Map an FSP-internal `moa_matrix_status_t` to a public FSP error code. */
static fsp_err_t r_moa_translate_status (moa_matrix_status_t status)
{
    switch (status)
    {
        case MOA_MATH_SUCCESS:
            return FSP_SUCCESS;
        case MOA_MATH_ARGUMENT_ERROR:
            return FSP_ERR_INVALID_ARGUMENT;
        case MOA_MATH_LENGTH_ERROR:
            return FSP_ERR_INVALID_SIZE;
        case MOA_MATH_ALIGNMENT_ERROR:
            return FSP_ERR_INVALID_ALIGNMENT;
        case MOA_MATH_SIZE_MISMATCH:
        case MOA_MATH_BUS_ERROR:
            return FSP_ERR_ABORTED;
        default:
            return FSP_ERR_INTERNAL;
    }
}

/** Decode the raw MOA_STATUS_REG into a HAL callback event by translating the shared status decoder. */
static moa_event_t r_moa_event_from_status_reg (uint32_t status_reg)
{
    switch (moa_check_for_errors(status_reg))
    {
        case MOA_MATH_ALIGNMENT_ERROR:
            return MOA_EVENT_ERR_ALIGNMENT;
        case MOA_MATH_SIZE_MISMATCH:
            return MOA_EVENT_ERR_MISMATCH;
        case MOA_MATH_LENGTH_ERROR:
            return MOA_EVENT_ERR_SIZE;
        case MOA_MATH_ARGUMENT_ERROR:
            return MOA_EVENT_ERR_OPERATION;
        case MOA_MATH_BUS_ERROR:
            return MOA_EVENT_ERR_BUS;
        default:
            return MOA_EVENT_COMPLETE;
    }
}

/** HAL IRQ handler: builds @ref moa_callback_args_t and invokes the user callback, which may be non-secure. */
static void r_moa_isr (uint32_t status_reg, void const * p_context)
{
    moa_w_instance_ctrl_t * p_ctrl = (moa_w_instance_ctrl_t *) p_context;
    if (NULL == p_ctrl->p_callback)
    {
        return;
    }

    moa_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    moa_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        p_args = &args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested interrupt. */
        args = *p_args;
    }

    p_args->event     = r_moa_event_from_status_reg(status_reg);
    p_args->p_context = p_ctrl->p_context;

#if BSP_TZ_SECURE_BUILD
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        p_ctrl->p_callback(p_args);
    }
    else
    {
        moa_prv_ns_callback p_callback = (moa_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args);
    }

#else
    p_ctrl->p_callback(p_args);
#endif

    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

/** Return the address of the matrix data, read through the member of the data union selected by the format. */
static uintptr_t r_moa_matrix_data_address (moa_matrix_src_t const * p_matrix)
{
    return (MOA_FORMAT_Q15 == p_matrix->format) ? (uintptr_t) p_matrix->data.p_q15 :
           (uintptr_t) p_matrix->data.p_f32;
}

/** Build the descriptor used by moa_mat() from an input matrix descriptor. */
static void r_moa_input_instance_init (moa_matrix_src_t const * p_matrix, moa_matrix_instance_f32_t * p_instance)
{
    p_instance->numRows = p_matrix->num_rows;
    p_instance->numCols = p_matrix->num_cols;

    /* The descriptor type of moa_mat() has a non-const data pointer, but moa_mat() only programs the address of input
     * data into the MOA, which only reads it. The data format is passed to moa_mat() separately. */
    p_instance->pData   = (moa_float32_t *) r_moa_matrix_data_address(p_matrix);
    p_instance->isCmplx = p_matrix->is_complex;
}

#if MOA_W_CFG_PARAM_CHECKING_ENABLE

/** Check that an input matrix has a valid format and meets the MOA alignment and dimension requirements. */
static fsp_err_t r_moa_input_param_check (moa_matrix_src_t const * p_matrix)
{
    FSP_ERROR_RETURN((MOA_FORMAT_F32 == p_matrix->format) || (MOA_FORMAT_Q15 == p_matrix->format),
                     FSP_ERR_INVALID_ARGUMENT);

    return r_moa_matrix_param_check(p_matrix->num_rows, p_matrix->num_cols, r_moa_matrix_data_address(p_matrix));
}

/** Check that a matrix meets the MOA alignment and dimension requirements. */
static fsp_err_t r_moa_matrix_param_check (uint16_t num_rows, uint16_t num_cols, uintptr_t data_address)
{
    FSP_ERROR_RETURN(0U == (data_address % MOA_W_DATA_ALIGNMENT), FSP_ERR_INVALID_ALIGNMENT);
    FSP_ERROR_RETURN((0U == (num_rows % MOA_W_DIMENSION_MULTIPLE)) && (0U == (num_cols % MOA_W_DIMENSION_MULTIPLE)),
                     FSP_ERR_INVALID_SIZE);

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * MOA interrupt service routine. Dispatches to the handler bound in the @ref moa_w_cb_ctrl_t registered as the IRQ
 * context: the HAL handler for @ref R_MOA_W_Open users, or a raw handler bound with moa_callback_set().
 **********************************************************************************************************************/
void moa_w_int_isr (void)
{
    FSP_CONTEXT_SAVE;

    IRQn_Type             irq        = R_FSP_CurrentIrqGet();
    moa_w_cb_ctrl_t const * p_cb_ctrl  = (moa_w_cb_ctrl_t const *) R_FSP_IsrContextGet(irq);
    uint32_t              status_reg = MOA->MOA_STATUS_REG;

    /* Clear before the callback so that an operation started from the callback is not cancelled by MOA_CLR. */
    MOA->MOA_CTRL_REG_b.MOA_CLR = 1U;
    R_BSP_IrqStatusClear(irq); /* Must run *after* MOA_CLR because the MOA IRQ is level-triggered. */

    if ((NULL != p_cb_ctrl) && (NULL != p_cb_ctrl->p_callback))
    {
        p_cb_ctrl->p_callback(status_reg, p_cb_ctrl->p_context);
    }

    FSP_CONTEXT_RESTORE;
}
