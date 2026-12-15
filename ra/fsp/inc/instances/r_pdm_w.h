/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup PDM_W
 * @{
 **********************************************************************************************************************/

#ifndef R_PDM_W_H
#define R_PDM_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pdm_api.h"
#include "r_src_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** PDM interface operating mode. */
typedef enum e_pdm_w_mode
{
    PDM_W_MODE_SLAVE  = 0,             ///< PDM Clock is input.
    PDM_W_MODE_MASTER = 1,             ///< PDM Clock is output.
} pdm_w_mode_t;

/** PDM output clock divider. */
typedef enum e_pdm_w_clock_div
{
    PDM_W_CLOCK_DIV_32 = 0,            ///< Divided by 32
    PDM_W_CLOCK_DIV_2  = 2,            ///< Divided by 2
    PDM_W_CLOCK_DIV_4  = 4,            ///< Divided by 4
    PDM_W_CLOCK_DIV_6  = 6,            ///< Divided by 6
    PDM_W_CLOCK_DIV_8  = 8,            ///< Divided by 8
    PDM_W_CLOCK_DIV_10 = 10,           ///< Divided by 10
    PDM_W_CLOCK_DIV_12 = 12,           ///< Divided by 12
    PDM_W_CLOCK_DIV_14 = 14,           ///< Divided by 14
    PDM_W_CLOCK_DIV_16 = 16,           ///< Divided by 16
    PDM_W_CLOCK_DIV_18 = 18,           ///< Divided by 18
    PDM_W_CLOCK_DIV_20 = 20,           ///< Divided by 20
    PDM_W_CLOCK_DIV_22 = 22,           ///< Divided by 22
    PDM_W_CLOCK_DIV_24 = 24,           ///< Divided by 24
    PDM_W_CLOCK_DIV_26 = 26,           ///< Divided by 26
    PDM_W_CLOCK_DIV_28 = 28,           ///< Divided by 28
    PDM_W_CLOCK_DIV_30 = 30,           ///< Divided by 30
} pdm_w_clock_div_t;

/** PDM clock phase shift for sampling or holding PDM data in master mode. */
typedef enum e_pdm_w_phase
{
    PDM_W_PHASE_DIV_0 = 0,             ///< Sampled at PDM output clock.
    PDM_W_PHASE_DIV_2 = 1,             ///< Sampled at PDM output clock delayed by half a cycle.
} pdm_w_phase_t;

/** PDM Data input delay. */
typedef enum e_pdm_w_input_delay
{
    PDM_W_INPUT_DELAY_0_NS  = 0,       ///< No PDM input delay.
    PDM_W_INPUT_DELAY_6_NS  = 1,       ///< 6 ns PDM input delay.
    PDM_W_INPUT_DELAY_12_NS = 2,       ///< 12 ns PDM input delay.
    PDM_W_INPUT_DELAY_18_NS = 3,       ///< 18 ns PDM input delay.
} pdm_w_input_delay_t;

/** Status of the request to SRC. */
typedef enum e_pdm_w_request_status
{
    PDM_W_REQUEST_STATUS_INACTIVE        = 0, ///< Request is inactive.
    PDM_W_REQUEST_STATUS_PENDING         = 1, ///< Request is pending.
    PDM_W_REQUEST_STATUS_ACTIVE          = 2, ///< Request is active.
    PDM_W_REQUEST_STATUS_RELEASE_PENDING = 3, ///< Request release is pending.
} pdm_w_request_status_t;

/** Request states for SRC. */
typedef struct st_pdm_w_request_state
{
    volatile uint32_t * p_open;        ///< Pointer to the open request states for SRC.
    volatile uint32_t * p_enable;      ///< Pointer to the enable request states for SRC.
} pdm_w_request_state_t;

/** Channel instance control block. DO NOT INITIALIZE. Initialization occurs when @ref pdm_api_t::open is called. */
typedef struct st_pdm_w_instance_ctrl
{
    uint32_t          open;                       ///< Whether or not this control block is initialized.
    pdm_cfg_t const * p_cfg;                      ///< Initial configurations.
    void            * p_buffer;                   ///< Buffer pointer used to read or write data.
    void            * p_buffer_current;           ///< Current buffer pointer used to read or write data.
    void            * p_buffer_end;               ///< End of the buffer pointer.
    uint32_t          number_of_data_to_callback; ///< Number of data to callback.
    uint32_t          data_count;                 ///< Number of data received or transmitted.
    uint32_t          transfer_bytes;             ///< Number of bytes transferred per SRC Read/Write API call for the left and right channels.
    bool              started;                    ///< PDM start/stop state.

    pdm_w_request_state_t * p_request;            ///< Pointer to the request states to SRC.

    /* Pointer to callback and optional working memory */
    void (* p_callback)(pdm_callback_args_t *);
    pdm_callback_args_t * p_callback_memory;

    /* Pointer to context to be passed into callback function */
    void * p_context;
} pdm_w_instance_ctrl_t;

/** PDM_W configuration carried through @ref pdm_cfg_t::p_extend. */
typedef struct st_pdm_w_extended_cfg
{
    pdm_w_mode_t            mode;            ///< Master/slave operating mode.
    pdm_w_clock_div_t       clk_div;         ///< PDM clock divider.
    pdm_w_phase_t           clk_phase;       ///< PDM clock phase shift for sampling or holding PDM data in master mode.
    pdm_w_input_delay_t     data_in_delay;   ///< PDM data input delay.
    uint32_t                transfer_length; ///< Number of samples transferred per SRC Read/Write API call for the left and right channels.
    pdm_w_request_state_t * p_request;       ///< Pointer to the request states to SRC.
    void const            * p_src_instance;  ///< SRC instance used by the PDM path.
} pdm_w_extended_cfg_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
extern const pdm_api_t g_pdm_on_pdm_w;

/** @endcond */

/**********************************************************************************************************************
 * Function Prototypes
 **********************************************************************************************************************/

fsp_err_t R_PDM_W_Open(pdm_ctrl_t * const p_api_ctrl, pdm_cfg_t const * const p_cfg);
fsp_err_t R_PDM_W_Start(pdm_ctrl_t * const p_api_ctrl,
                        void * const       p_buffer,
                        size_t const       buffer_size,
                        uint32_t const     number_of_data_to_callback);
fsp_err_t R_PDM_W_Stop(pdm_ctrl_t * const p_api_ctrl);
fsp_err_t R_PDM_W_SoundDetectionEnable(pdm_ctrl_t * const            p_api_ctrl,
                                       pdm_sound_detection_setting_t sound_detection_setting);
fsp_err_t R_PDM_W_SoundDetectionDisable(pdm_ctrl_t * const p_api_ctrl);
fsp_err_t R_PDM_W_Read(pdm_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes);
fsp_err_t R_PDM_W_StatusGet(pdm_ctrl_t * const p_api_ctrl, pdm_status_t * const p_status);
fsp_err_t R_PDM_W_Close(pdm_ctrl_t * const p_api_ctrl);
fsp_err_t R_PDM_W_CallbackSet(pdm_ctrl_t * const          p_api_ctrl,
                              void (                    * p_callback)(pdm_callback_args_t *),
                              void * const                p_context,
                              pdm_callback_args_t * const p_callback_memory);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_PDM_W_H

/*******************************************************************************************************************//**
 * @} (end defgroup PDM_W)
 **********************************************************************************************************************/
