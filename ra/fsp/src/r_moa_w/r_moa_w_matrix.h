/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*
 * Portions of this file (the moa_mat_init_f32()/moa_mat_init_q15() functions and the function parameter
 * documentation) are derived from the CMSIS-DSP library:
 *   https://github.com/ARM-software/CMSIS-DSP/blob/main/Include/dsp/matrix_functions.h
 *   https://github.com/ARM-software/CMSIS-DSP/blob/main/Source/MatrixFunctions/arm_mat_init_f32.c
 *   https://github.com/ARM-software/CMSIS-DSP/blob/main/Source/MatrixFunctions/arm_mat_init_q15.c
 *
 * Copyright (c) 2010-2021 Arm Limited or its affiliates. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Modifications by Renesas Electronics Corporation: functions renamed (arm_ -> moa_), initialization functions
 * made static inline with an added isCmplx parameter and changed to use the moa_matrix_instance_f32_t,
 * moa_matrix_instance_q15_t, moa_float32_t and moa_q15_t types, and the matrix operations are implemented on the
 * MOA hardware accelerator (the implementation is not derived from CMSIS-DSP).
 */

#ifndef R_MOA_W_MATRIX_H
#define R_MOA_W_MATRIX_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "bsp_api.h"
#include "r_moa_w.h"
#include "r_moa_w_matrix_types.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define MOA_MOA_STATUS_REG_MOA_DONE_OR_ERRORS_Msk    (MOA_MOA_STATUS_REG_MOA_DONE_Msk              \
                                                      | MOA_MOA_STATUS_REG_MOA_ALIGNMENT_ERROR_Msk \
                                                      | MOA_MOA_STATUS_REG_MOA_MISMATCH_ERROR_Msk  \
                                                      | MOA_MOA_STATUS_REG_MOA_SIZE_ERROR_Msk      \
                                                      | MOA_MOA_STATUS_REG_MOA_BUS_ERROR_Msk       \
                                                      | MOA_MOA_STATUS_REG_MOA_OPERATION_ERROR_Msk)

#define MOA_I0_ROWS_MAX                              (MOA_MOA_I0_REG_MOA_I0_ROWS_Msk >> MOA_MOA_I0_REG_MOA_I0_ROWS_Pos)
#define MOA_I0_COLS_MAX                              (MOA_MOA_I0_REG_MOA_I0_COLS_Msk >> MOA_MOA_I0_REG_MOA_I0_COLS_Pos)
#define MOA_I1_ROWS_MAX                              (MOA_MOA_I1_REG_MOA_I1_ROWS_Msk >> MOA_MOA_I1_REG_MOA_I1_ROWS_Pos)
#define MOA_I1_COLS_MAX                              (MOA_MOA_I1_REG_MOA_I1_COLS_Msk >> MOA_MOA_I1_REG_MOA_I1_COLS_Pos)
#define MOA_O0_ROWS_MAX                              (MOA_MOA_O0_REG_MOA_O0_ROWS_Msk >> MOA_MOA_O0_REG_MOA_O0_ROWS_Pos)
#define MOA_O0_COLS_MAX                              (MOA_MOA_O0_REG_MOA_O0_COLS_Msk >> MOA_MOA_O0_REG_MOA_O0_COLS_Pos)

/**********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

moa_matrix_status_t moa_check_for_errors(uint32_t status_reg);

__STATIC_INLINE uint32_t moa_bitcast_float2int (const moa_float32_t f)
{
    typedef union
    {
        moa_float32_t f_;
        uint32_t      i_;
    } float_bits;
    float_bits fb;
    fb.f_ = f;

    return fb.i_;
}

__STATIC_INLINE uint32_t moa_check_i0_dims (const uint16_t rows, const uint16_t cols)
{
    return (rows > MOA_I0_ROWS_MAX || cols > MOA_I0_COLS_MAX) ? 1U : 0U;
}

__STATIC_INLINE uint32_t moa_check_i1_dims (const uint16_t rows, const uint16_t cols)
{
    return (rows > MOA_I1_ROWS_MAX || cols > MOA_I1_COLS_MAX) ? 1U : 0U;
}

__STATIC_INLINE uint32_t moa_check_o0_dims (const uint16_t rows, const uint16_t cols)
{
    return (rows > MOA_O0_ROWS_MAX || cols > MOA_O0_COLS_MAX) ? 1U : 0U;
}

/**
 * @brief Configure the MOA IRQ and bind a low-level callback context.
 *
 * Used by unit tests and by the HAL module (see r_moa_w.c). Production code should call
 * @ref R_MOA_W_Open instead of using this helper directly.
 *
 * @param[in]  p_ctrl  pointer to control structure with callback and context data
 * @param[in]  ipl     NVIC priority of the IRQ to configure for the MOA event
 * @param[in]  irq     IRQ to configure for the MOA event
 */
void moa_callback_set(moa_w_cb_ctrl_t * p_ctrl, uint8_t const ipl, IRQn_Type const irq);

/**
 * @brief Matrix operation
 *
 * @note The data of all input and output matrices must be aligned to a 32-byte boundary, and their number of rows and
 *       columns must be multiples of 8.
 * @note A bus error (MOA_MATH_BUS_ERROR) remains latched in the MOA until the MOA is disabled by the caller
 *       (MOA_CTRL_REG.MOA_EN = 0). MOA_CLR and the re-enable performed at the start of each operation do not clear
 *       it, so all subsequent operations fail with MOA_MATH_BUS_ERROR until MOA_EN is cleared.
 *
 * @param[in]  pSrcA       points to the first input matrix structure (SRAM or NVM)
 * @param[in]  pSrcB        points to the second input matrix structure (SRAM)
 *                         (if applicable for selected operation)
 * @param[out] pDst        points to the output matrix structure (SRAM)
 * @param[in]  is_fixA     true if first input matrix data are in fixed-point format
 * @param[in]  is_fixB     true if second input matrix data (if any) are in fixed-point format
 * @param[in]  scalar_x    scalar input (if any) (real part or min - depending on operation)
 * @param[in]  scalar_y    scalar input (if any) (imaginary part or max - depending on operation)
 * @param[in]  op          type of operation (addition, multiplication etc.)
 * @param[in]  irq_driven  enable MOA IRQ for the selected operation. If true, the function starts
 *                         the operation (unless there are already errors in configuration) and
 *                         returns immediately. Then, the function specified using moa_callback_set()
 *                         is called as soon as the operation finishes or if an error occurs during
 *                         operation. Otherwise, the function blocks until the operation finishes or
 *                         an error occurs.
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
moa_matrix_status_t moa_mat(const moa_matrix_instance_f32_t * pSrcA,
                            const moa_matrix_instance_f32_t * pSrcB,
                            moa_matrix_instance_f32_t       * pDst,
                            bool                              is_fixA,
                            bool                              is_fixB,
                            moa_float32_t                     scalar_x,
                            moa_float32_t                     scalar_y,
                            moa_matrix_op_t                   op,
                            bool                              irq_driven);

// Matrix initialization functions

/**
 * @brief  Floating-point matrix initialization
 * @param[in,out] S         points to an instance of the floating-point matrix structure.
 * @param[in]     nRows     number of rows in the matrix (multiple of 8).
 * @param[in]     nColumns  number of columns in the matrix (multiple of 8).
 * @param[in]     pData     points to the matrix data array (32-byte aligned). If the matrix is
 * complex, then the data is assumed to be stored in an interleaved fashion
 * (real, imag, real, imag, ...).
 * @param[in]     isCmplx   indicates whether the matrix is complex or not
 */
__STATIC_INLINE void moa_mat_init_f32 (moa_matrix_instance_f32_t * S,
                                       uint16_t                    nRows,
                                       uint16_t                    nColumns,
                                       moa_float32_t             * pData,
                                       bool                        isCmplx)
{
    S->numRows = nRows;
    S->numCols = nColumns;
    S->pData   = pData;
    S->isCmplx = isCmplx;
}

/**
 * @brief  Fixed-point matrix initialization
 * @param[in,out] S         points to an instance of the fixed-point matrix structure.
 * @param[in]     nRows     number of rows in the matrix (multiple of 8).
 * @param[in]     nColumns  number of columns in the matrix (multiple of 8).
 * @param[in]     pData     points to the matrix data array (32-byte aligned). If the matrix is
 * complex, then the data is assumed to be stored in an interleaved fashion
 * (real, imag, real, imag, ...).
 * @param[in]     isCmplx   indicates whether the matrix is complex or not
 */
__STATIC_INLINE void moa_mat_init_q15 (moa_matrix_instance_q15_t * S,
                                       uint16_t                    nRows,
                                       uint16_t                    nColumns,
                                       moa_q15_t                 * pData,
                                       bool                        isCmplx)
{
    S->numRows = nRows;
    S->numCols = nColumns;
    S->pData   = pData;
    S->isCmplx = isCmplx;
}

// Floating-point functions (blocking)

/**
 * @brief Floating-point matrix addition (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_f32 (const moa_matrix_instance_f32_t * pSrcA,
                                                     const moa_matrix_instance_f32_t * pSrcB,
                                                     moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_ADD, false);
}

/**
 * @brief Floating-point matrix subtraction (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_f32 (const moa_matrix_instance_f32_t * pSrcA,
                                                     const moa_matrix_instance_f32_t * pSrcB,
                                                     moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_SUB, false);
}

/**
 * @brief Floating-point matrix multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_f32 (const moa_matrix_instance_f32_t * pSrcA,
                                                      const moa_matrix_instance_f32_t * pSrcB,
                                                      moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_MUL, false);
}

/**
 * @brief Floating-point matrix element-wise multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_f32 (const moa_matrix_instance_f32_t * pSrcA,
                                                           const moa_matrix_instance_f32_t * pSrcB,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_ELEM_MUL, false);
}

/**
 * @brief Floating-point matrix scaling (blocking)
 * @param[in]  pSrc        points to the input matrix
 * @param[in]  scale_real  scale factor - real part
 * @param[in]  scale_imag  scale factor - imaginary part
 * @param[out] pDst        points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_scale_f32 (const moa_matrix_instance_f32_t * pSrc,
                                                       moa_float32_t                     scale_real,
                                                       moa_float32_t                     scale_imag,
                                                       moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, scale_real, scale_imag, MOA_MATRIX_OP_SCALAR_MUL, false);
}

/**
 * @brief Floating-point matrix shift (blocking)
 * @note  Addition of a scalar value to each element is referred to as a matrix shift
 * @param[in]  pSrc        points to the input matrix
 * @param[in]  shift_real  shift factor - real part
 * @param[in]  shift_imag  shift factor - imaginary part
 * @param[out] pDst        points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_shift_f32 (const moa_matrix_instance_f32_t * pSrc,
                                                       moa_float32_t                     shift_real,
                                                       moa_float32_t                     shift_imag,
                                                       moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, shift_real, shift_imag, MOA_MATRIX_OP_SCALAR_ADD, false);
}

/**
 * @brief Floating-point matrix clip (blocking)
 * @param[in]  pSrc   points to the input matrix
 * @param[in]  min    minimum clip value
 * @param[in]  max    maximum clip value
 * @param[out] pDst   points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_clip_f32 (const moa_matrix_instance_f32_t * pSrc,
                                                      moa_float32_t                     min,
                                                      moa_float32_t                     max,
                                                      moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, min, max, MOA_MATRIX_OP_CLIP, false);
}

// Fixed-point functions (blocking)

/**
 * @brief Fixed-point matrix addition (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_q15 (const moa_matrix_instance_q15_t * pSrcA,
                                                     const moa_matrix_instance_q15_t * pSrcB,
                                                     moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_ADD,
                   false);
}

/**
 * @brief Fixed-point matrix subtraction (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_q15 (const moa_matrix_instance_q15_t * pSrcA,
                                                     const moa_matrix_instance_q15_t * pSrcB,
                                                     moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_SUB,
                   false);
}

/**
 * @brief Fixed-point matrix multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_q15 (const moa_matrix_instance_q15_t * pSrcA,
                                                      const moa_matrix_instance_q15_t * pSrcB,
                                                      moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_MUL,
                   false);
}

/**
 * @brief Fixed-point matrix element-wise multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_q15 (const moa_matrix_instance_q15_t * pSrcA,
                                                           const moa_matrix_instance_q15_t * pSrcB,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_ELEM_MUL,
                   false);
}

/**
 * @brief Fixed-point matrix scaling (blocking)
 * @param[in]  pSrc        points to the input matrix (q15)
 * @param[in]  scale_real  scale factor - real part
 * @param[in]  scale_imag  scale factor - imaginary part
 * @param[out] pDst        points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_scale_q15 (const moa_matrix_instance_q15_t * pSrc,
                                                       moa_float32_t                     scale_real,
                                                       moa_float32_t                     scale_imag,
                                                       moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc,
                   NULL,
                   pDst,
                   true,
                   false,
                   scale_real,
                   scale_imag,
                   MOA_MATRIX_OP_SCALAR_MUL,
                   false);
}

/**
 * @brief Fixed-point matrix shift (blocking)
 * @note  Addition of a scalar value to each element is referred to as a matrix shift
 * @param[in]  pSrc        points to the input matrix (q15)
 * @param[in]  shift_real  shift factor - real part
 * @param[in]  shift_imag  shift factor - imaginary part
 * @param[out] pDst        points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_shift_q15 (const moa_matrix_instance_q15_t * pSrc,
                                                       moa_float32_t                     shift_real,
                                                       moa_float32_t                     shift_imag,
                                                       moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc,
                   NULL,
                   pDst,
                   true,
                   false,
                   shift_real,
                   shift_imag,
                   MOA_MATRIX_OP_SCALAR_ADD,
                   false);
}

/**
 * @brief Fixed-point matrix clip (blocking)
 * @param[in]  pSrc   points to the input matrix (q15)
 * @param[in]  min    minimum clip value
 * @param[in]  max    maximum clip value
 * @param[out] pDst   points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_clip_q15 (const moa_matrix_instance_q15_t * pSrc,
                                                      moa_float32_t                     min,
                                                      moa_float32_t                     max,
                                                      moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc, NULL, pDst, true, false, min, max, MOA_MATRIX_OP_CLIP, false);
}

// Mixed floating-point and fixed-point functions (blocking)

/**
 * @brief Mixed floating-point and fixed-point matrix addition (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_f32_q15 (const moa_matrix_instance_f32_t * pSrcA,
                                                         const moa_matrix_instance_q15_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_ADD, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix addition (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_q15_f32 (const moa_matrix_instance_q15_t * pSrcA,
                                                         const moa_matrix_instance_f32_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_ADD, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix subtraction (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_f32_q15 (const moa_matrix_instance_f32_t * pSrcA,
                                                         const moa_matrix_instance_q15_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_SUB, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix subtraction (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_q15_f32 (const moa_matrix_instance_q15_t * pSrcA,
                                                         const moa_matrix_instance_f32_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_SUB, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_f32_q15 (const moa_matrix_instance_f32_t * pSrcA,
                                                          const moa_matrix_instance_q15_t * pSrcB,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_MUL, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_q15_f32 (const moa_matrix_instance_q15_t * pSrcA,
                                                          const moa_matrix_instance_f32_t * pSrcB,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_MUL, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix element-wise multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_f32_q15 (const moa_matrix_instance_f32_t * pSrcA,
                                                               const moa_matrix_instance_q15_t * pSrcB,
                                                               moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_ELEM_MUL, false);
}

/**
 * @brief Mixed floating-point and fixed-point matrix element-wise multiplication (blocking)
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_q15_f32 (const moa_matrix_instance_q15_t * pSrcA,
                                                               const moa_matrix_instance_f32_t * pSrcB,
                                                               moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_ELEM_MUL, false);
}

// Floating-point functions (IRQ-driven)

/**
 * @brief Floating-point matrix addition (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_f32_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                         const moa_matrix_instance_f32_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_ADD, true);
}

/**
 * @brief Floating-point matrix subtraction (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_f32_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                         const moa_matrix_instance_f32_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_SUB, true);
}

/**
 * @brief Floating-point matrix multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_f32_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                          const moa_matrix_instance_f32_t * pSrcB,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_MUL, true);
}

/**
 * @brief Floating-point matrix element-wise multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure
 * @param[in]  pSrcB  points to the second input matrix structure
 * @param[out] pDst   points to output matrix structure
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_f32_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                               const moa_matrix_instance_f32_t * pSrcB,
                                                               moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, pSrcB, pDst, false, false, 0, 0, MOA_MATRIX_OP_ELEM_MUL, true);
}

/**
 * @brief Floating-point matrix scaling (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrc        points to the input matrix
 * @param[in]  scale_real  scale factor - real part
 * @param[in]  scale_imag  scale factor - imaginary part
 * @param[out] pDst        points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_scale_f32_irq (const moa_matrix_instance_f32_t * pSrc,
                                                           moa_float32_t                     scale_real,
                                                           moa_float32_t                     scale_imag,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, scale_real, scale_imag, MOA_MATRIX_OP_SCALAR_MUL, true);
}

/**
 * @brief Floating-point matrix shift (IRQ-driven - see moa_callback_set())
 * @note  Addition of a scalar value to each element is referred to as a matrix shift
 * @param[in]  pSrc        points to the input matrix
 * @param[in]  shift_real  shift factor - real part
 * @param[in]  shift_imag  shift factor - imaginary part
 * @param[out] pDst        points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_shift_f32_irq (const moa_matrix_instance_f32_t * pSrc,
                                                           moa_float32_t                     shift_real,
                                                           moa_float32_t                     shift_imag,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, shift_real, shift_imag, MOA_MATRIX_OP_SCALAR_ADD, true);
}

/**
 * @brief Floating-point matrix clip (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrc   points to the input matrix
 * @param[in]  min    minimum clip value
 * @param[in]  max    maximum clip value
 * @param[out] pDst   points to the output matrix
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_clip_f32_irq (const moa_matrix_instance_f32_t * pSrc,
                                                          moa_float32_t                     min,
                                                          moa_float32_t                     max,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrc, NULL, pDst, false, false, min, max, MOA_MATRIX_OP_CLIP, true);
}

// Fixed-point functions (IRQ-driven)

/**
 * @brief Fixed-point matrix addition (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_q15_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                         const moa_matrix_instance_q15_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_ADD,
                   true);
}

/**
 * @brief Fixed-point matrix subtraction (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_q15_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                         const moa_matrix_instance_q15_t * pSrcB,
                                                         moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_SUB,
                   true);
}

/**
 * @brief Fixed-point matrix multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_q15_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                          const moa_matrix_instance_q15_t * pSrcB,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_MUL,
                   true);
}

/**
 * @brief Fixed-point matrix element-wise multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_q15_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                               const moa_matrix_instance_q15_t * pSrcB,
                                                               moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA,
                   (moa_matrix_instance_f32_t *) pSrcB,
                   pDst,
                   true,
                   true,
                   0,
                   0,
                   MOA_MATRIX_OP_ELEM_MUL,
                   true);
}

/**
 * @brief Fixed-point matrix scaling (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrc        points to the input matrix (q15)
 * @param[in]  scale_real  scale factor - real part
 * @param[in]  scale_imag  scale factor - imaginary part
 * @param[out] pDst        points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_scale_q15_irq (const moa_matrix_instance_q15_t * pSrc,
                                                           moa_float32_t                     scale_real,
                                                           moa_float32_t                     scale_imag,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc,
                   NULL,
                   pDst,
                   true,
                   false,
                   scale_real,
                   scale_imag,
                   MOA_MATRIX_OP_SCALAR_MUL,
                   true);
}

/**
 * @brief Fixed-point matrix shift (IRQ-driven - see moa_callback_set())
 * @note  Addition of a scalar value to each element is referred to as a matrix shift
 * @param[in]  pSrc        points to the input matrix (q15)
 * @param[in]  shift_real  shift factor - real part
 * @param[in]  shift_imag  shift factor - imaginary part
 * @param[out] pDst        points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_shift_q15_irq (const moa_matrix_instance_q15_t * pSrc,
                                                           moa_float32_t                     shift_real,
                                                           moa_float32_t                     shift_imag,
                                                           moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc,
                   NULL,
                   pDst,
                   true,
                   false,
                   shift_real,
                   shift_imag,
                   MOA_MATRIX_OP_SCALAR_ADD,
                   true);
}

/**
 * @brief Fixed-point matrix clip (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrc   points to the input matrix (q15)
 * @param[in]  min    minimum clip value
 * @param[in]  max    maximum clip value
 * @param[out] pDst   points to the output matrix (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_clip_q15_irq (const moa_matrix_instance_q15_t * pSrc,
                                                          moa_float32_t                     min,
                                                          moa_float32_t                     max,
                                                          moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrc, NULL, pDst, true, false, min, max, MOA_MATRIX_OP_CLIP, true);
}

// Mixed floating-point and fixed-point functions (IRQ-driven)

/**
 * @brief Mixed floating-point and fixed-point matrix addition (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_f32_q15_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                             const moa_matrix_instance_q15_t * pSrcB,
                                                             moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_ADD, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix addition (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_add_q15_f32_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                             const moa_matrix_instance_f32_t * pSrcB,
                                                             moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_ADD, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix subtraction (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_f32_q15_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                             const moa_matrix_instance_q15_t * pSrcB,
                                                             moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_SUB, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix subtraction (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_sub_q15_f32_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                             const moa_matrix_instance_f32_t * pSrcB,
                                                             moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_SUB, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_f32_q15_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                              const moa_matrix_instance_q15_t * pSrcB,
                                                              moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_MUL, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_mult_q15_f32_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                              const moa_matrix_instance_f32_t * pSrcB,
                                                              moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_MUL, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix element-wise multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (f32)
 * @param[in]  pSrcB  points to the second input matrix structure (q15)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_f32_q15_irq (const moa_matrix_instance_f32_t * pSrcA,
                                                                   const moa_matrix_instance_q15_t * pSrcB,
                                                                   moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat(pSrcA, (moa_matrix_instance_f32_t *) pSrcB, pDst, false, true, 0, 0, MOA_MATRIX_OP_ELEM_MUL, true);
}

/**
 * @brief Mixed floating-point and fixed-point matrix element-wise multiplication (IRQ-driven - see moa_callback_set())
 * @param[in]  pSrcA  points to the first input matrix structure (q15)
 * @param[in]  pSrcB  points to the second input matrix structure (f32)
 * @param[out] pDst   points to output matrix structure (f32)
 * @return     The function returns either MOA_MATH_SUCCESS or a failure indicator
 */
__STATIC_INLINE moa_matrix_status_t moa_mat_elem_mult_q15_f32_irq (const moa_matrix_instance_q15_t * pSrcA,
                                                                   const moa_matrix_instance_f32_t * pSrcB,
                                                                   moa_matrix_instance_f32_t       * pDst)
{
    return moa_mat((moa_matrix_instance_f32_t *) pSrcA, pSrcB, pDst, true, false, 0, 0, MOA_MATRIX_OP_ELEM_MUL, true);
}

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* R_MOA_W_MATRIX_H */
