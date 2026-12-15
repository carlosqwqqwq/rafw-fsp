/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @ingroup RENESAS_DSP_INTERFACES
 * @defgroup MOA_API Matrix Operations Accelerator Interface
 * @brief Interface for the Matrix Operations Accelerator (MOA).
 *
 * @section MOA_API_SUMMARY Summary
 * The MOA interface provides common APIs for HAL drivers that program the Matrix Operations Accelerator peripheral.
 * The MOA interface supports the following features:
 * - Blocking and IRQ-driven matrix operations (add, subtract, multiply, element-wise multiply,
 *   scalar add/shift, scalar multiply/scale, clip).
 * - Floating-point (f32), fixed-point Q1.15 (q15), and mixed-format operands.
 * - Callback notification on operation completion or hardware error.
 *
 * @{
 **********************************************************************************************************************/

#ifndef R_MOA_API_H
#define R_MOA_API_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** 32-bit floating-point type used by MOA matrix descriptors. */
typedef float moa_float32_t;

/** 16-bit fixed-point type in Q1.15 format used by MOA matrix descriptors. */
typedef int16_t moa_q15_t;

/** Format of a matrix operand. */
typedef enum e_moa_format
{
    MOA_FORMAT_F32 = 0,                ///< 32-bit floating-point matrix
    MOA_FORMAT_Q15 = 1,                ///< 16-bit fixed-point matrix in Q1.15 format
} moa_format_t;

#ifndef BSP_OVERRIDE_MOA_OPERATION_T

/** Matrix operation selector. Values match the peripheral's MOA_OPS_MODE encoding. */
typedef enum e_moa_operation
{
    MOA_OPERATION_ADD        = 1,      ///< Matrix add:                       dst = srcA + srcB
    MOA_OPERATION_SUB        = 2,      ///< Matrix subtract:                  dst = srcA - srcB
    MOA_OPERATION_MULT       = 3,      ///< Matrix multiply:                  dst = srcA * srcB
    MOA_OPERATION_ELEM_MULT  = 4,      ///< Element-wise multiply:            dst[i,j] = srcA[i,j] * srcB[i,j]
    MOA_OPERATION_SCALAR_ADD = 5,      ///< Add scalar (shift):               dst = srcA + (scalar_x, scalar_y)
    MOA_OPERATION_SCALAR_MUL = 6,      ///< Multiply by scalar (scale):       dst = srcA * (scalar_x, scalar_y)
    MOA_OPERATION_CLIP       = 7,      ///< Clip to [min, max]:               dst = clip(srcA, scalar_x, scalar_y)
} moa_operation_t;

#endif

#ifndef BSP_OVERRIDE_MOA_EVENT_T

/** MOA callback event codes. */
typedef enum e_moa_event
{
    MOA_EVENT_COMPLETE        = 0,     ///< Operation completed successfully
    MOA_EVENT_ERR_ALIGNMENT   = 1,     ///< Input buffer alignment error
    MOA_EVENT_ERR_MISMATCH    = 2,     ///< Input matrix size mismatch for the selected operation
    MOA_EVENT_ERR_SIZE        = 3,     ///< Input matrix size exceeds hardware limits
    MOA_EVENT_ERR_OPERATION   = 4,     ///< Invalid operation configuration
    MOA_EVENT_ERR_BUS         = 5,     ///< Bus error while accessing operand memory
} moa_event_t;

#endif

#ifndef BSP_OVERRIDE_MOA_MATRIX_SRC_T

/** Input matrix descriptor. The data is accessed through the member of @ref moa_matrix_src_t::data selected by
 *  @ref moa_matrix_src_t::format. */
typedef struct st_moa_matrix_src
{
    uint16_t     num_rows;             ///< Number of rows
    uint16_t     num_cols;             ///< Number of columns
    moa_format_t format;               ///< Format of the matrix data
    union
    {
        moa_float32_t const * p_f32;   ///< Pointer to f32 data, used when format is MOA_FORMAT_F32
        moa_q15_t const     * p_q15;   ///< Pointer to Q1.15 data, used when format is MOA_FORMAT_Q15
    }    data;                         ///< Matrix data (real, or interleaved real/imag for complex)
    bool is_complex;                   ///< true if the matrix is complex
} moa_matrix_src_t;

#endif

#ifndef BSP_OVERRIDE_MOA_MATRIX_DST_T

/** Destination matrix descriptor. The MOA always writes f32 data. */
typedef struct st_moa_matrix_dst
{
    uint16_t        num_rows;          ///< Number of rows
    uint16_t        num_cols;          ///< Number of columns
    moa_float32_t * p_data;            ///< Pointer to f32 data (real, or interleaved real/imag for complex)
    bool            is_complex;        ///< Set by the driver: true if the result is complex
} moa_matrix_dst_t;

#endif

#ifndef BSP_OVERRIDE_MOA_OPERATION_REQUEST_T

/** Matrix operation request. */
typedef struct st_moa_operation_request
{
    moa_operation_t          operation; ///< Operation selector
    moa_matrix_src_t const * p_src_a;   ///< First input matrix (never NULL)
    moa_matrix_src_t const * p_src_b;   ///< Second input matrix - ignored (may be NULL) for scalar/clip ops
    moa_matrix_dst_t       * p_dst;     ///< Destination matrix
    moa_float32_t            scalar_x;  ///< Scalar (real, or clip min) - used only for scalar/clip ops
    moa_float32_t            scalar_y;  ///< Scalar (imaginary, or clip max) - used only for scalar/clip ops
    bool                     blocking;  ///< true: wait for completion; false: return immediately, notify via callback
} moa_operation_request_t;

#endif

/** MOA callback parameter definition. */
typedef struct st_moa_callback_args
{
    moa_event_t event;                 ///< Event that triggered the callback
    void      * p_context;             ///< User-provided context set via @ref moa_api_t::open
} moa_callback_args_t;

/** MOA configuration. */
typedef struct st_moa_cfg
{
    IRQn_Type    irq;                                       ///< MOA operation-end IRQ number (BSP_IRQ_DISABLED if IRQ not used)
    uint8_t      ipl;                                       ///< MOA IRQ priority
    void      (* p_callback)(moa_callback_args_t * p_args); ///< User callback; NULL if unused
    void       * p_context;                                 ///< Context passed back through moa_callback_args_t::p_context
    void const * p_extend;                                  ///< MOA hardware dependent configuration (may be NULL)
} moa_cfg_t;

/** MOA control block. Allocate an instance-specific control block to pass into the MOA API calls. */
typedef void moa_ctrl_t;

/** Shared interface definition for the MOA. */
typedef struct st_moa_api
{
    /** Open the MOA driver. Configures the IRQ (if @ref moa_cfg_t::irq is valid) and binds the caller-provided
     *  control block for use by subsequent API calls.
     *
     * @param[in,out] p_ctrl  Pointer to the caller-allocated control block. Populated by this function.
     * @param[in]     p_cfg   Pointer to the MOA configuration structure.
     */
    fsp_err_t (* open)(moa_ctrl_t * const p_ctrl, moa_cfg_t const * const p_cfg);

    /** Close the MOA driver. Disables the MOA IRQ.
     *
     * @param[in] p_ctrl  Pointer to a previously opened MOA control block.
     */
    fsp_err_t (* close)(moa_ctrl_t * const p_ctrl);

    /** Execute a matrix operation on the MOA. Blocking or IRQ-driven based on
     *  @ref moa_operation_request_t::blocking.
     *
     * @param[in] p_ctrl     Pointer to a previously opened MOA control block.
     * @param[in] p_request  Operation description.
     */
    fsp_err_t (* matrixOp)(moa_ctrl_t * const p_ctrl, moa_operation_request_t const * const p_request);

    /** Update the user callback and context pointers at runtime.
     *
     * @param[in] p_ctrl             Pointer to a previously opened MOA control block.
     * @param[in] p_callback         New callback function pointer (NULL to disable notifications).
     * @param[in] p_context          New context pointer passed back to the callback.
     * @param[in] p_callback_memory  Memory for the callback arguments. Required (in non-secure memory) when
     *                               p_callback is a non-secure function called from a secure project; may be NULL
     *                               otherwise.
     */
    fsp_err_t (* callbackSet)(moa_ctrl_t * const          p_ctrl,
                              void (*                     p_callback)(moa_callback_args_t *),
                              void * const                p_context,
                              moa_callback_args_t * const p_callback_memory);
} moa_api_t;

/** MOA instance. Bundles the interface, config, and control block for use with dependent modules. */
typedef struct st_moa_instance
{
    moa_ctrl_t      * p_ctrl;          ///< Pointer to the control block for this instance
    moa_cfg_t const * p_cfg;           ///< Pointer to the configuration for this instance
    moa_api_t const * p_api;           ///< Pointer to the API structure for this instance
} moa_instance_t;

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

/*******************************************************************************************************************//**
 * @} (end defgroup MOA_API)
 **********************************************************************************************************************/

#endif                                 /* R_MOA_API_H */
