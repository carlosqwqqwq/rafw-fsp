/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_CGC_W_H
#define R_CGC_W_H

/*******************************************************************************************************************//**
 * @addtogroup CGC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_cgc_w_cfg.h"
#include "r_cgc_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** CGC private control block. DO NOT MODIFY. Initialization occurs when R_CGC_W_Open() is called. */
typedef struct st_cgc_w_instance_ctrl
{
    uint32_t open;

    /** Placeholder for user data.  Passed to the user callback in ::cgc_w_osc_ok_callback_args_t. */
    void       * p_context;
    void const * p_extend;
} cgc_w_instance_ctrl_t;

/** Events that can trigger a callback function */
typedef enum e_cgc_w_osc_ok_event
{
    CGC_W_EVENT_XTALM_OK  = 0,         ///< XtalM Settle OK interrupt event
    CGC_W_EVENT_PLLSYS_OK = 1,         ///< PLLSYS Lock OK interrupt event
} cgc_w_osc_ok_event_t;

/** Callback function parameter data */
typedef struct st_cgc_w_osc_ok_callback_args
{
    cgc_w_osc_ok_event_t event;        ///< The event can be used to identify what caused the callback
    void               * p_context;    ///< Placeholder for user data
} cgc_w_osc_ok_callback_args_t;

typedef struct st_cgc_w_extended_cfg
{
    IRQn_Type xtalm_ok_irq;                                     ///< XtalM Settle IRQ number
    uint8_t   xtalm_ok_ipl;                                     ///< XtalM Settle interrupt priority
    IRQn_Type pllsys_ok_irq;                                    ///< PLLSYS Lock IRQ number
    uint8_t   pllsys_ok_ipl;                                    ///< PLLSYS Lock interrupt priority
    void (* p_callback)(cgc_w_osc_ok_callback_args_t * p_args); ///< Pointer to callback that is called when a cgc_w_osc_ok_event_t occurs.
} cgc_w_extended_cfg_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const cgc_api_t g_cgc_on_cgc_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_Open(cgc_ctrl_t * const p_ctrl, cgc_cfg_t const * const p_cfg);
fsp_err_t R_CGC_W_ClocksCfg(cgc_ctrl_t * const p_ctrl, cgc_clocks_cfg_t const * const p_clock_cfg);
fsp_err_t R_CGC_W_ClockStart(cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source,
                             cgc_pll_cfg_t const * const p_pll_cfg);
fsp_err_t R_CGC_W_ClockStop(cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source);
fsp_err_t R_CGC_W_ClockCheck(cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source);
fsp_err_t R_CGC_W_SystemClockSet(cgc_ctrl_t * const              p_ctrl,
                                 cgc_clock_t                     clock_source,
                                 cgc_divider_cfg_t const * const p_divider_cfg);
fsp_err_t R_CGC_W_SystemClockGet(cgc_ctrl_t * const        p_ctrl,
                                 cgc_clock_t * const       p_clock_source,
                                 cgc_divider_cfg_t * const p_divider_cfg);
fsp_err_t R_CGC_W_OscStopDetectEnable(cgc_ctrl_t * const p_ctrl);
fsp_err_t R_CGC_W_OscStopDetectDisable(cgc_ctrl_t * const p_ctrl);
fsp_err_t R_CGC_W_OscStopStatusClear(cgc_ctrl_t * const p_ctrl);
fsp_err_t R_CGC_W_CallbackSet(cgc_ctrl_t * const          p_api_ctrl,
                              void (                    * p_callback)(cgc_callback_args_t *),
                              void * const                p_context,
                              cgc_callback_args_t * const p_callback_memory);
fsp_err_t R_CGC_W_Close(cgc_ctrl_t * const p_ctrl);

/*******************************************************************************************************************//**
 * @} (end defgroup CGC_W)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

/* R_CGC_W_H */
#endif                                 // R_CGC_H
