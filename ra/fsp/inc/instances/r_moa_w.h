/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_MOA_W_H
#define R_MOA_W_H

/*******************************************************************************************************************//**
 * @addtogroup MOA_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_moa_w_cfg.h"
#include "r_moa_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** Required alignment, in bytes, of the data of every input and output matrix (e.g. use
 *  BSP_ALIGN_VARIABLE(MOA_W_DATA_ALIGNMENT) on the data arrays). */
#define MOA_W_DATA_ALIGNMENT        (32U)

/** The number of rows and columns of every input and output matrix must be a multiple of this value. */
#define MOA_W_DIMENSION_MULTIPLE    (8U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** MOA IRQ context, registered with the BSP as the MOA IRQ context. The HAL binds it to its own handler in
 *  @ref R_MOA_W_Open; the low-level helper moa_callback_set() lets tests bind a raw handler instead. */
typedef struct st_moa_w_cb_ctrl
{
    void       (* p_callback)(uint32_t moa_status_reg, void const * p_context); ///< Called from moa_w_int_isr()
    void const * p_context;                                                     ///< Context passed to p_callback
} moa_w_cb_ctrl_t;

/** MOA extended configuration. Reserved for future hardware-specific fields. */
typedef struct st_moa_w_extended_cfg
{
    uint8_t reserved;                  ///< Reserved for future use
} moa_w_extended_cfg_t;

/** MOA instance control block. */
typedef struct st_moa_w_instance_ctrl
{
    moa_cfg_t const     * p_cfg;                                   ///< Pointer to configuration
    uint32_t              open;                                    ///< Open marker (MOA_W_OPEN when the driver is initialized)
    void               (* p_callback)(moa_callback_args_t *); ///< HAL-level user callback
    moa_callback_args_t * p_callback_memory;                       ///< Optional scratch args (non-secure callback support)
    void                * p_context;                               ///< HAL-level user context
    moa_w_cb_ctrl_t         irq_ctx;                                 ///< Bridge to the low-level IRQ handler
} moa_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** MOA HAL API structure - pass this via @ref moa_instance_t::p_api. */
extern const moa_api_t g_moa_on_moa_w;

/** @endcond */

/**********************************************************************************************************************
 * Public function prototypes
 **********************************************************************************************************************/

fsp_err_t R_MOA_W_Open(moa_ctrl_t * const p_api_ctrl, moa_cfg_t const * const p_cfg);
fsp_err_t R_MOA_W_Close(moa_ctrl_t * const p_api_ctrl);
fsp_err_t R_MOA_W_MatrixOp(moa_ctrl_t * const p_api_ctrl, moa_operation_request_t const * const p_request);
fsp_err_t R_MOA_W_CallbackSet(moa_ctrl_t * const          p_api_ctrl,
                            void (*                     p_callback)(moa_callback_args_t *),
                            void * const                p_context,
                            moa_callback_args_t * const p_callback_memory);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

/*******************************************************************************************************************//**
 * @} (end addtogroup MOA_W)
 **********************************************************************************************************************/

#endif                                 /* R_MOA_W_H */
