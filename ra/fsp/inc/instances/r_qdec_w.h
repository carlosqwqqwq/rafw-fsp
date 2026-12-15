/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_QDEC_W_H
#define R_QDEC_W_H

/*******************************************************************************************************************//**
 * @addtogroup QDEC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "r_qdec_api.h"
#include "r_qdec_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** QDEC_W clock prescaler setting */
typedef enum e_qdec_clk_prescaler
{
    QUAD_REG_CLOCKDIV_PRESCALER_OFF = 0, ///< No prescaler
    QUAD_REG_CLOCKDIV_PRESCALER_ON  = 1  ///< QDEC clock is divided by 2
} qdec_clk_prescaler_t;

/** QDEC_W extended configuration */
typedef struct st_qdec_w_extended_cfg
{
    uint8_t              tLed;              ///< Time that the LED will be switched on
    bsp_io_port_pin_t    qdec_led_port_sel; ///< GPIO that is mapped on LED
    bool                 led_polarity;      ///< high:1 , low:0
    bool                 led_enable;        ///< LED output enable:1, disable:0
    qdec_clk_prescaler_t clk_prescaler;     ///< Selects whether the QDEC clock is divided by 2
} qdec_w_extended_cfg_t;

typedef struct st_qdec_w_ctrl
{
    uint32_t           open;                     ///< Whether or not driver is open.
    const qdec_cfg_t * p_cfg;                    ///< Pointer to the configuration block.

    QDEC_Type * p_reg;                           ///< Base register for this channel.

    void (* p_callback)(qdec_callback_args_t *); ///< Pointer to callback that is called when a quadrature event occurs.
    qdec_callback_args_t * p_callback_memory;    ///< Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.

    void const * p_context;                      ///< Pointer to context to be passed into callback function.
} qdec_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const qdec_api_t g_qdec_on_qdec_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_QDEC_W_Open(qdec_ctrl_t * const p_ctrl, qdec_cfg_t const * const p_cfg);
fsp_err_t R_QDEC_W_Close(qdec_ctrl_t * const p_ctrl);
fsp_err_t R_QDEC_W_Enable(qdec_ctrl_t * const p_ctrl);
fsp_err_t R_QDEC_W_Disable(qdec_ctrl_t * const p_ctrl);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_QDEC_W_H

/*******************************************************************************************************************//**
 * @} (end addtogroup QDEC_W)
 **********************************************************************************************************************/
