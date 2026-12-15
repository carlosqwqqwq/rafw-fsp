/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include <stdbool.h>
#include "r_moa_w_matrix.h"
#include "bsp_api.h"

/***********************************************************************************************************************
 * Public Functions
 **********************************************************************************************************************/

moa_matrix_status_t moa_check_for_errors (uint32_t status_reg)
{
    if (FSP_REG_VAR_FIELD_GET(MOA, MOA_STATUS_REG, MOA_ALIGNMENT_ERROR, status_reg))
    {
        return MOA_MATH_ALIGNMENT_ERROR;
    }

    if (FSP_REG_VAR_FIELD_GET(MOA, MOA_STATUS_REG, MOA_MISMATCH_ERROR, status_reg))
    {
        return MOA_MATH_SIZE_MISMATCH;
    }

    if (FSP_REG_VAR_FIELD_GET(MOA, MOA_STATUS_REG, MOA_SIZE_ERROR, status_reg))
    {
        return MOA_MATH_LENGTH_ERROR;
    }

    if (FSP_REG_VAR_FIELD_GET(MOA, MOA_STATUS_REG, MOA_OPERATION_ERROR, status_reg))
    {
        return MOA_MATH_ARGUMENT_ERROR;
    }

    if (FSP_REG_VAR_FIELD_GET(MOA, MOA_STATUS_REG, MOA_BUS_ERROR, status_reg))
    {
        return MOA_MATH_BUS_ERROR;
    }

    return MOA_MATH_SUCCESS;
}

void moa_callback_set (moa_w_cb_ctrl_t * p_ctrl, uint8_t const ipl, IRQn_Type const irq)
{
    R_BSP_IrqCfg(irq, ipl, p_ctrl);
    R_BSP_IrqStatusClear(irq);
    R_BSP_IrqEnable(irq);
}

moa_matrix_status_t moa_mat (const moa_matrix_instance_f32_t * pSrcA,
                             const moa_matrix_instance_f32_t * pSrcB,
                             moa_matrix_instance_f32_t       * pDst,
                             bool                              is_fixA,
                             bool                              is_fixB,
                             moa_float32_t                     scalar_x,
                             moa_float32_t                     scalar_y,
                             moa_matrix_op_t                   op,
                             bool                              irq_driven)
{
    moa_matrix_status_t status;
    uint8_t             cmplx_flags;
    uint32_t            moa_reg_val;
    bool                op_has_two_i_mats = (op != MOA_MATRIX_OP_SCALAR_MUL) &&
                                            (op != MOA_MATRIX_OP_SCALAR_ADD) &&
                                            (op != MOA_MATRIX_OP_CLIP);

    if ((NULL == pSrcA) || (NULL == pDst) || (op_has_two_i_mats && (NULL == pSrcB)))
    {
        return MOA_MATH_ARGUMENT_ERROR;
    }

    bool check_dims = moa_check_i0_dims(pSrcA->numRows, pSrcA->numCols) ||
                      moa_check_o0_dims(pDst->numRows, pDst->numCols);
    if (op_has_two_i_mats)
    {
        check_dims = check_dims || moa_check_i1_dims(pSrcB->numRows, pSrcB->numCols);
    }

    if (check_dims)
    {
        status = MOA_MATH_LENGTH_ERROR;
    }
    else
    {
        // Enable MOA, configure operation and enable bus error detection
        moa_reg_val = 0;
        FSP_REG_VAR_FIELD_SET(MOA, MOA_CTRL_REG, MOA_OPS_MODE, moa_reg_val, op);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_CTRL_REG, MOA_BUS_ERROR_DETECT_EN, moa_reg_val, 1);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_CTRL_REG, MOA_CLR, moa_reg_val, 1);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_CTRL_REG, MOA_EN, moa_reg_val, 1);
        MOA->MOA_CTRL_REG = moa_reg_val;

        // Configure I0

        /* Setting bit 29 maps code-bus addresses to the data-bus aliases the MOA can access */
        MOA->MOA_I0_BADDR_REG_b.MOA_I0_BADDR = (uint32_t) pSrcA->pData | 0x20000000;
        moa_reg_val = 0;
        FSP_REG_VAR_FIELD_SET(MOA, MOA_I0_REG, MOA_I0_ROWS, moa_reg_val, (uint32_t) pSrcA->numRows);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_I0_REG, MOA_I0_COLS, moa_reg_val, (uint32_t) pSrcA->numCols);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_I0_REG, MOA_I0_COMPLEX, moa_reg_val, pSrcA->isCmplx);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_I0_REG, MOA_I0_FIXED16, moa_reg_val, is_fixA);
        MOA->MOA_I0_REG = moa_reg_val;
        if (op_has_two_i_mats)
        {
            // Configure I1
            MOA->MOA_I1_BADDR_REG_b.MOA_I1_BADDR = (uint32_t) pSrcB->pData | 0x20000000;
            moa_reg_val = 0;
            FSP_REG_VAR_FIELD_SET(MOA, MOA_I1_REG, MOA_I1_ROWS, moa_reg_val, (uint32_t) pSrcB->numRows);
            FSP_REG_VAR_FIELD_SET(MOA, MOA_I1_REG, MOA_I1_COLS, moa_reg_val, (uint32_t) pSrcB->numCols);
            FSP_REG_VAR_FIELD_SET(MOA, MOA_I1_REG, MOA_I1_COMPLEX, moa_reg_val, pSrcB->isCmplx);
            FSP_REG_VAR_FIELD_SET(MOA, MOA_I1_REG, MOA_I1_FIXED16, moa_reg_val, is_fixB);
            MOA->MOA_I1_REG = moa_reg_val;
        }
        else
        {
            MOA->MOA_SCALAR_REAL_REG = moa_bitcast_float2int(scalar_x);
            MOA->MOA_SCALAR_IMAG_REG = moa_bitcast_float2int(scalar_y);
        }

        if (op_has_two_i_mats)
        {
            cmplx_flags = (uint8_t) ((pSrcB->isCmplx << 1) | pSrcA->isCmplx);
        }
        else if (op == MOA_MATRIX_OP_CLIP)
        {
            cmplx_flags = false;
        }
        else
        {
            cmplx_flags = pSrcA->isCmplx;
        }

        pDst->isCmplx = (cmplx_flags ? true : false);

        // Configure O0
        MOA->MOA_O0_BADDR_REG_b.MOA_O0_BADDR = (uint32_t) pDst->pData | 0x20000000;
        moa_reg_val = 0;
        FSP_REG_VAR_FIELD_SET(MOA, MOA_O0_REG, MOA_O0_ROWS, moa_reg_val, (uint32_t) pDst->numRows);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_O0_REG, MOA_O0_COLS, moa_reg_val, (uint32_t) pDst->numCols);
        MOA->MOA_O0_REG = moa_reg_val;

        // Configure EVENT_EN_REG
        moa_reg_val = 0;
        FSP_REG_VAR_FIELD_SET(MOA, MOA_EVENT_EN_REG, MOA_IRQ_EN, moa_reg_val, irq_driven);
        FSP_REG_VAR_FIELD_SET(MOA, MOA_EVENT_EN_REG, MOA_BUS_ERROR_EN, moa_reg_val, irq_driven);
        MOA->MOA_EVENT_EN_REG = moa_reg_val;

        // Check valid config before start
        status = moa_check_for_errors(MOA->MOA_STATUS_REG);
        if (status != MOA_MATH_SUCCESS)
        {
            return status;
        }

        // Start the operation
        MOA->MOA_CTRL_REG_b.MOA_STR = 1;

        if (irq_driven)
        {
            return MOA_MATH_SUCCESS;
        }

        // Wait for the operation to complete or fail
        while (!(MOA->MOA_STATUS_REG & MOA_MOA_STATUS_REG_MOA_DONE_OR_ERRORS_Msk))
        {
        }

        status = moa_check_for_errors(MOA->MOA_STATUS_REG);
    }

    return status;
}
