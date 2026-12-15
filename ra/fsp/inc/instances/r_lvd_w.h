/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup LVD_W
 * @{
 **********************************************************************************************************************/

#ifndef R_LVD_W_H
#define R_LVD_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_lvd_w_cfg.h"
#include "r_lvd_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** r_lvd_w instance control block. DO NOT INITIALIZE.
 *  Initialization occurs when @ref lvd_api_t::open is called. */
typedef struct st_lvd_w_instance_ctrl
{
    uint32_t          open;            ///< Indicates whether the open() API has been successfully called.
    lvd_cfg_t const * p_cfg;           ///< Pointer to the configuration structure.

    void (* p_callback)(lvd_callback_args_t *);

    lvd_callback_args_t * p_callback_memory;
    void                * p_context;
} lvd_w_instance_ctrl_t;

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const lvd_api_t g_lvd_on_lvd_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_LVD_W_Open(lvd_ctrl_t * const p_api_ctrl, lvd_cfg_t const * const p_cfg);
fsp_err_t R_LVD_W_Close(lvd_ctrl_t * const p_api_ctrl);
fsp_err_t R_LVD_W_StatusGet(lvd_ctrl_t * const p_api_ctrl, lvd_status_t * p_lvd_status);
fsp_err_t R_LVD_W_StatusClear(lvd_ctrl_t * const p_api_ctrl);
fsp_err_t R_LVD_W_CallbackSet(lvd_ctrl_t * const          p_api_ctrl,
                              void (                    * p_callback)(lvd_callback_args_t *),
                              void * const                p_context,
                              lvd_callback_args_t * const p_callback_memory);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end addtogroup LVD_W)
 **********************************************************************************************************************/
