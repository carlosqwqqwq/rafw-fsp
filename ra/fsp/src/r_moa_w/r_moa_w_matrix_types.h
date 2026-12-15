/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*
 * Portions of this file (moa_matrix_status_t, moa_matrix_instance_f32_t, moa_matrix_instance_q15_t and their
 * documentation) are derived from the CMSIS-DSP library:
 *   https://github.com/ARM-software/CMSIS-DSP/blob/main/Include/arm_math_types.h
 *   https://github.com/ARM-software/CMSIS-DSP/blob/main/Include/dsp/matrix_functions.h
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
 * Modifications by Renesas Electronics Corporation: types and enumerators renamed (arm_ -> moa_, ARM_ -> MOA_,
 * arm_status -> moa_matrix_status_t, _t suffix added to type names), unused status codes removed, MOA_MATH_BUS_ERROR
 * and MOA_MATH_ALIGNMENT_ERROR status codes added, isCmplx member added to the matrix instance structures, and
 * moa_float32_t/moa_q15_t data types used.
 */

#ifndef R_MOA_W_MATRIX_TYPES_H
#define R_MOA_W_MATRIX_TYPES_H

/***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "bsp_api.h"
#include "r_moa_api.h"

FSP_HEADER

/***********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************/

/**
 * @brief Error status returned by some functions in the library.
 */
typedef enum e_moa_matrix_status
{
    MOA_MATH_SUCCESS         = 0,      /**< No error */
    MOA_MATH_ARGUMENT_ERROR  = -1,     /**< One or more arguments are incorrect */
    MOA_MATH_LENGTH_ERROR    = -2,     /**< Length of data buffer is incorrect */
    MOA_MATH_SIZE_MISMATCH   = -3,     /**< Size of matrices is not compatible with the operation */
    MOA_MATH_TEST_FAILURE    = -6,     /**< Test Failed */
    MOA_MATH_BUS_ERROR       = -8,     /**< Bus error */
    MOA_MATH_ALIGNMENT_ERROR = -9,     /**< Alignment error */
} moa_matrix_status_t;

/**
 * @brief MOA Operations
 */
typedef enum e_moa_matrix_op
{
    MOA_MATRIX_OP_RESERVED   = 0,
    MOA_MATRIX_OP_ADD        = 1,
    MOA_MATRIX_OP_SUB        = 2,
    MOA_MATRIX_OP_MUL        = 3,
    MOA_MATRIX_OP_ELEM_MUL   = 4,
    MOA_MATRIX_OP_SCALAR_ADD = 5,
    MOA_MATRIX_OP_SCALAR_MUL = 6,
    MOA_MATRIX_OP_CLIP       = 7,
} moa_matrix_op_t;

/**
 * @brief Instance structure for the floating-point matrix structure.
 */
typedef struct st_moa_matrix_instance_f32
{
    uint16_t        numRows;           /**< number of rows of the matrix.     */
    uint16_t        numCols;           /**< number of columns of the matrix.  */
    moa_float32_t * pData;             /**< points to the data of the matrix. */
    bool            isCmplx;           /**< indicates whether the data is complex. */
} moa_matrix_instance_f32_t;

/**
 * @brief Instance structure for the Q15 matrix structure.
 */
typedef struct st_moa_matrix_instance_q15
{
    uint16_t    numRows;               /**< number of rows of the matrix.     */
    uint16_t    numCols;               /**< number of columns of the matrix.  */
    moa_q15_t * pData;                 /**< points to the data of the matrix. */
    bool        isCmplx;               /**< indicates whether the data is complex. */
} moa_matrix_instance_q15_t;

FSP_FOOTER

#endif                                 /* R_MOA_W_MATRIX_TYPES_H */
