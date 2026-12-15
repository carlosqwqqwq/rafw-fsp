/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup KBSCN_W
 * @{
 **********************************************************************************************************************/

#ifndef R_KBSCN_W_H
#define R_KBSCN_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include <stdbool.h>
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

#include "r_kbscn_api.h"
#include "r_kbscn_w_cfg.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define KBSCN_W_FIFO_LAST_ENTRY    (0x7FF)
#define KBSCN_W_FIFO_MSG_BYTES     (2)

#define KBSCN_W_INACT_TMO_MAX      (0x7F)
#define KBSCN_W_INACT_TMO_ZERO     (0x00)

#define KBSCN_W_MAX_ROWS           (8)
#define KBSCN_W_MAX_COLS           (16)

#define UNUSED_INDEX               (41)

#define CONV_PORT_PIN_TO_INDEX(x)                \
    ((x) < 0x20 ? (x) :                          \
     (((x) >= 0x40 && (x) < 0x48) ? (x) - 0x20 : \
      (((x) >= 0x80 && (x) < 0x88) ? (x) - 0x80 + 0x28 : UNUSED_INDEX)))

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/* Clock divisors */
typedef enum e_kbscn_w_pclk_div_t
{
    KBSCN_W_PCLK_DIV1  = 0,
    KBSCN_W_PCLK_DIV4  = 1 << KBSCN_KBSCN_CTRL_REG_KBSCN_CLKDIV_Pos,
    KBSCN_W_PCLK_DIV16 = 2 << KBSCN_KBSCN_CTRL_REG_KBSCN_CLKDIV_Pos,
    KBSCN_W_PCLK_DIV64 = 3 << KBSCN_KBSCN_CTRL_REG_KBSCN_CLKDIV_Pos
} kbscn_w_pclk_div_t;

/* KBSCN_W interrupt masks */
typedef enum e_kbscn_w_irq_mask_t
{
    KBSCN_W_IRQ_MASK_MSG_INT   = 0x02,
    KBSCN_W_IRQ_MASK_INACT_INT = 0x04,
    KBSCN_W_IRQ_MASK_FIFO_INT  = 0x08,
} kbscn_w_irq_mask_t;

/** KBSCN_W private control block. DO NOT MODIFY. Initialization occurs when R_KBSCN_W_Open() is called. */
typedef struct st_kbscn_w_instance_ctrl
{
    uint32_t            open;                     // Whether or not channel is open
    const kbscn_cfg_t * p_cfg;                    // Pointer to initial configurations

    void (* p_callback)(kbscn_callback_args_t *); // Pointer to callback
    kbscn_callback_args_t * p_callback_memory;    // Pointer to optional callback argument memory
    void const            * p_context;            // Pointer to context to be passed into callback function
} kbscn_w_instance_ctrl_t;

/** KBSCN_W extension configures the KBSCN_W module parameters. */
typedef struct st_kbscn_w_extended_cfg
{
    kbscn_w_irq_mask_t irq_mask;       // < Interrupt mask
    kbscn_w_pclk_div_t clock_div;      // < Keyboard block clock divider
    bool              select_divn;     // < Select DIVN (true) or DIV1 (false)
} kbscn_w_extended_cfg_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const kbscn_api_t g_kbscn_on_kbscn_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_KBSCN_W_Open(kbscn_ctrl_t * const p_ctrl, const kbscn_cfg_t * p_cfg);
fsp_err_t R_KBSCN_W_Close(kbscn_ctrl_t * const p_ctrl);
fsp_err_t R_KBSCN_W_Enable(kbscn_ctrl_t * const p_ctrl);
fsp_err_t R_KBSCN_W_Disable(kbscn_ctrl_t * const p_ctrl);
fsp_err_t R_KBSCN_W_InactivityTimeoutSet(kbscn_ctrl_t * const p_ctrl, uint8_t const inactive_timeout);
fsp_err_t R_KBSCN_W_FifoReset(kbscn_ctrl_t * const p_ctrl);
fsp_err_t R_KBSCN_W_CallbackSet(kbscn_ctrl_t * const          p_api_ctrl,
                                void (                      * p_callback)(kbscn_callback_args_t *),
                                void const * const            p_context,
                                kbscn_callback_args_t * const p_callback_memory);

/*******************************************************************************************************************//**
 * @} (end addtogroup KBSCN_W)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_KBSCN_W_H
