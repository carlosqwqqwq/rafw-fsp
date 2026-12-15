/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_DMAC_W_B_H
#define R_DMAC_W_B_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_transfer_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/*******************************************************************************************************************//**
 * @addtogroup DMAC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** Max configurable number of transfers in TRANSFER_MODE_NORMAL. */
#define DMAC_W_B_MAX_NORMAL_TRANSFER_LENGTH    (0xFFFF)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Callback function parameter data. */
typedef transfer_callback_args_t dmac_callback_args_t;

/** Control block used by driver. DO NOT INITIALIZE - this structure will be initialized in @ref transfer_api_t::open. */
typedef struct st_dmac_w_b_instance_ctrl
{
    uint32_t               open;                 ///< Driver ID.
    transfer_cfg_t const * p_cfg;                ///< Pointer to transfer configuration structure.
    DMA_Type             * p_reg;                ///< Pointer to base register.
    void (* p_callback)(dmac_callback_args_t *); ///< Pointer to callback.
    dmac_callback_args_t * p_callback_memory;    ///< Pointer to optional callback argument memory.
    void                 * p_context;            ///< Pointer to context to be passed into callback function.
} dmac_w_b_instance_ctrl_t;

/** DMAC_W_B channel start mode. */
typedef enum e_dmac_w_b_start_mode
{
    DMAC_W_B_START_IMMEDIATELY           = 0, ///< DMAC channel starts immediately.
    DMAC_W_B_START_ON_PERIPHERAL_REQUEST = 1, ///< DMAC channel must be triggered by a peripheral DMA request.
    DMAC_W_B_START_ON_PULSE_TRIGGER      = 2, ///< DMAC channel starts by a pulse.
} dmac_w_b_start_mode_t;

/** DMA idle mode.
 *
 * In blocking mode the DMA performs a fast back-to-back
 * copy, disabling bus access for any bus master with lower priority.
 * In interrupting mode the DMAC inserts a wait cycle after each
 * store allowing other bus masters to perform a
 * burst read. */
typedef enum e_dmac_w_b_idle_mode
{
    DMAC_W_B_IDLE_BLOCKING_MODE     = 0, ///< Blocking mode.
    DMAC_W_B_IDLE_INTERRUPTING_MODE = 1, ///< Interrupting mode.
} dmac_w_b_idle_mode_t;

/** DMAC_W_B init mode. */
typedef enum e_dmac_w_b_init_mode
{
    DMAC_W_B_INIT_AX_BX_AY_BY = 0,     ///< DMA performs copy A1 to B1, A2 to B2.
    DMAC_W_B_INIT_AX_BX_BY    = 1,     ///< DMA performs copy A1 to B1, B2.
} dmac_w_b_init_mode_t;

#if BSP_FEATURE_DMAC_HAS_SOFTWARE_TRIGGER

/** DMAC_W_B software trigger states. */
typedef enum e_dmac_w_b_state_t_state
{
    DMAC_W_B_SW_START_STATE_IDLE  = 0, ///< DMAC_W_B software trigger is idle
    DMAC_W_B_SW_START_IN_PROGRESS = 1, ///< DMAC_W_B software trigger in progress
} dmac_w_b_state_t;

/** DMAC_W_B software trigger status. */
typedef struct st_dmac_w_b_status
{
    dmac_w_b_state_t state;            ///< Current state
} dmac_w_b_status_t;
#endif

/** DMAC_W_B transfer configuration extension. This extension is required. */
typedef struct st_dmac_w_b_extended_cfg
{
    uint8_t               channel;        ///< Channel number, does not apply to all HAL drivers.
    IRQn_Type             irq;            ///< DMAC interrupt number.
    uint8_t               ipl;            ///< DMAC interrupt priority.
    dmac_w_b_start_mode_t start_mode;     ///< Start DMA immediately or have it triggered by peripheral.
    dmac_w_b_idle_mode_t  idle_mode;      ///< Idle mode: blocking or interrupting.
    dmac_w_b_init_mode_t  init_mode;      ///< Copy mode: block copy or mem init.
    uint8_t               channel_prio;   ///< DMAC channel priority.
    bsp_dmac_trig_t       periph_trigger; ///< Trigger source, if DMAC starts on a peripheral request.

    /** Number of transfers before IRQ generation. Set to 0 to fire IRQ after transfer ends. */
    uint16_t irq_num_of_trans;

    /** Callback for transfer end interrupt. */
    void (* p_callback)(dmac_callback_args_t * p_cb_data);
    dmac_callback_args_t * p_callback_memory;

    /** Placeholder for user data.Passed to the user p_callback in ::dmac_callback_args_t. */
    void * p_context;
} dmac_w_b_extended_cfg_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const transfer_api_t g_transfer_on_dmac_w_b;

/** @endcond */

/***********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
fsp_err_t R_DMAC_W_B_Open(transfer_ctrl_t * const p_api_ctrl, transfer_cfg_t const * const p_cfg);
fsp_err_t R_DMAC_W_B_Reconfigure(transfer_ctrl_t * const p_api_ctrl, transfer_info_t * p_info);
fsp_err_t R_DMAC_W_B_Reset(transfer_ctrl_t * const p_api_ctrl,
                           void const * volatile   p_src,
                           void * volatile         p_dest,
                           uint16_t const          num_transfers);
fsp_err_t R_DMAC_W_B_SoftwareStart(transfer_ctrl_t * const p_api_ctrl, transfer_start_mode_t mode);
fsp_err_t R_DMAC_W_B_SoftwareStop(transfer_ctrl_t * const p_api_ctrl);
fsp_err_t R_DMAC_W_B_Enable(transfer_ctrl_t * const p_api_ctrl);
fsp_err_t R_DMAC_W_B_Disable(transfer_ctrl_t * const p_api_ctrl);
fsp_err_t R_DMAC_W_B_InfoGet(transfer_ctrl_t * const p_api_ctrl, transfer_properties_t * const p_info);
fsp_err_t R_DMAC_W_B_Reload(transfer_ctrl_t * const p_api_ctrl,
                            void const            * p_src,
                            void                  * p_dest,
                            uint32_t const          num_transfers);
fsp_err_t R_DMAC_W_B_CallbackSet(transfer_ctrl_t * const      p_api_ctrl,
                                 void (                     * p_callback)(dmac_callback_args_t *),
                                 void * const                 p_context,
                                 dmac_callback_args_t * const p_callback_memory);
fsp_err_t R_DMAC_W_B_Close(transfer_ctrl_t * const p_api_ctrl);
fsp_err_t R_DMAC_W_B_Freeze(bool freeze);

/*******************************************************************************************************************//**
 * @} (end defgroup DMAC_W_B)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* R_DMAC_W_B_H */
