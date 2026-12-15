/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup SRC_W
 * @{
 **********************************************************************************************************************/

#ifndef R_SRC_W_H
#define R_SRC_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_src_api.h"
#include "r_src_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define SRC_W_CHANNEL_OFFSET    (1U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Input source. */
typedef enum e_src_w_sel_in
{
    SRC_W_SEL_IN_REG = 0x00,           ///< SRC input mux from SRC_IN registers.
    SRC_W_SEL_IN_DAI = 0x05,           ///< SRC input mux from DAI.
    SRC_W_SEL_IN_PDM = 0x10,           ///< SRC input mux from PDM.
} src_w_sel_in_t;

/** Output destination. */
typedef enum e_src_w_sel_out
{
    SRC_W_SEL_OUT_REG            = 0,  ///< SRC output to SRC_OUT registers.
    SRC_W_SEL_OUT_PDM_RIGHT      = 1,  ///< SRC output to PDM right channel.
    SRC_W_SEL_OUT_PDM_LEFT       = 2,  ///< SRC output to PDM left channel.
    SRC_W_SEL_OUT_PDM_LEFT_RIGHT = 3,  ///< SRC output to PDM left and right channels.
    SRC_W_SEL_OUT_DAI            = 4,  ///< SRC output to DAI.
} src_w_sel_out_t;

/** Conversion mode. */
typedef enum e_src_w_mode
{
    SRC_W_MODE_MANUAL = 0,             ///< Manual mode.
    SRC_W_MODE_AUTO   = 1,             ///< Automatic mode.
} src_w_mode_t;

/** Bypass filter setting. */
typedef enum e_src_w_filter_bypass
{
    SRC_W_FILTER_NORMAL = 0,           ///< Do not bypass filter.
    SRC_W_FILTER_BYPASS = 1,           ///< Bypass filter.
} src_w_filter_bypass_t;

/** Dithering setting. */
typedef enum e_src_w_dithering
{
    SRC_W_DITHERING_ENABLE  = 0,       ///< Dithering on.
    SRC_W_DITHERING_DISABLE = 1,       ///< Dithering off.
} src_w_dithering_t;

/** Programmable gain in the PCM downsampler. */
typedef enum e_src_w_pcm_gain
{
    SRC_W_PCM_GAIN_0DB      = 0,       ///< 0 dB gain.
    SRC_W_PCM_GAIN_PLUS3DB  = 1,       ///< 3 dB gain.
    SRC_W_PCM_GAIN_MINUS3DB = 3,       ///< -3 dB gain.
} src_w_pcm_gain_t;

/** Filter coefficient set. */
typedef enum e_src_w_coeff_set
{
    SRC_W_COEFF_SET_1 = 0,             ///< Wide band coefficient set (16-48 kHz).
    SRC_W_COEFF_SET_2 = 1,             ///< Narrow band coefficient set (8-16 kHz).
} src_w_coeff_set_t;

/** PDM clock mode. */
typedef enum e_src_w_pdm_clock_mode
{
    SRC_W_PDM_CLOCK_NORMAL = 0,        ///< Normal PDM clock.
    SRC_W_PDM_CLOCK_INVERT = 1,        ///< Invert PDM clock.
} src_w_pdm_clock_mode_t;

/** IIR filter setting. */
typedef enum e_src_w_iir_filter_setting
{
    SRC_W_IIR_FILTER_SETTING_48000_HZ  = 0, ///< Up to 48000 Hz sample rate.
    SRC_W_IIR_FILTER_SETTING_96000_HZ  = 1, ///< 96000 Hz sample rate.
    SRC_W_IIR_FILTER_SETTING_192000_HZ = 3, ///< 192000 Hz sample rate.
} src_w_iir_filter_setting_t;

/** Transfer state. */
typedef enum e_src_w_transfer_state
{
    SRC_W_TRANSFER_1ST_BLOCK,          ///< First half-block transfer complete.
    SRC_W_TRANSFER_2ND_BLOCK,          ///< Second half-block transfer complete.
} src_w_transfer_state_t;

/** Error type. */
typedef enum e_src_w_error
{
    SRC_W_ERROR_IN,                    ///< Input overflow/underflow error.
    SRC_W_ERROR_OUT,                   ///< Output overflow/underflow error.
} src_w_error_t;

/** Request source. */
typedef enum e_src_w_request_source
{
    SRC_W_REQUEST_SOURCE_DAI = 0,      ///< Request from DAI.
    SRC_W_REQUEST_SOURCE_PDM = 1,      ///< Request from PDM.
} src_w_request_source_t;

/** Status of a request from DAI or PDM. */
typedef enum e_src_w_request_status
{
    SRC_W_REQUEST_STATUS_INACTIVE        = 0, ///< Request is inactive.
    SRC_W_REQUEST_STATUS_PENDING         = 1, ///< Request is pending.
    SRC_W_REQUEST_STATUS_ACTIVE          = 2, ///< Request is active.
    SRC_W_REQUEST_STATUS_RELEASE_PENDING = 3, ///< Request release is pending.
} src_w_request_status_t;

/** Request states for DAI and PDM. */
typedef struct st_src_w_request_state
{
    volatile uint32_t open[2];         ///< Open request states for DAI and PDM.
    volatile uint32_t enable[2];       ///< Enable request states for DAI and PDM.
} src_w_request_state_t;

/** Extended SRC interface configuration */
typedef struct st_src_w_extended_cfg
{
    src_w_sel_in_t         sel_in;              ///< Input source.
    src_w_sel_out_t        sel_out;             ///< Output destination.
    src_w_mode_t           mode_in;             ///< Input conversion mode.
    src_w_mode_t           mode_out;            ///< Output conversion mode.
    src_w_filter_bypass_t  bypass_filter;       ///< Bypass input upsampling and output downsampling filter.
    src_w_dithering_t      dithering;           ///< Dithering setting.
    src_w_pcm_gain_t       pcm_gain;            ///< Programmable gain in the PCM downsampler.
    src_w_coeff_set_t      coeff_set;           ///< Filter coefficient set.
    src_w_pdm_clock_mode_t pdm_clock_mode_in;   ///< PDM clock mode for input.
    src_w_pdm_clock_mode_t pdm_clock_mode_out;  ///< PDM clock mode for output.
    uint32_t               transfer_length_in;  ///< Number of samples written by the write API.
    uint32_t               transfer_length_out; ///< Number of samples read by the read API.

    src_w_request_state_t const * p_request;    ///< Pointers to the open request states from DAI and PDM.
} src_w_extended_cfg_t;

/** Channel control block. DO NOT INITIALIZE.  Initialization occurs when @ref src_api_t::open is called. */
typedef struct st_src_w_instance_ctrl
{
    uint32_t               open;               ///< Whether or not this control block is initialized.
    src_cfg_t const      * p_cfg;              ///< Initial configurations.
    SRC_IF_Type          * p_reg;              ///< Pointer to SRC register base address.
    bool                   enabled;            ///< SRC enable state.
    src_w_transfer_state_t state_in;           ///< Input transfer state.
    src_w_transfer_state_t state_out;          ///< Output transfer state.
    bool                   dma_req_in[2];      ///< DMA request status for input blocks.
    uint32_t               transfer_bytes_in;  ///< Number of bytes to input transfer
    uint32_t               transfer_bytes_out; ///< Number of bytes to output transfer

    src_w_request_state_t const * p_request;   ///< Pointers to the open request states from DAI and PDM.

    /* Pointer to callback and optional working memory */
    void (* p_callback)(src_callback_args_t *);
    src_callback_args_t * p_callback_memory;

    /* Pointer to context to be passed into callback function */
    void * p_context;
} src_w_instance_ctrl_t;

/** DMA callback context for SRC. */
typedef struct st_src_w_dma_context
{
    src_w_instance_ctrl_t * p_ctrl;    ///< Pointer to the SRC instance control block.
    src_w_transfer_state_t  dma_state; ///< Completed DMA buffer half.
} src_w_dma_context_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
extern const src_api_t g_src_on_src_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_SRC_W_Open(src_ctrl_t * const p_api_ctrl, src_cfg_t const * const p_cfg);
fsp_err_t R_SRC_W_Write(src_ctrl_t * const p_api_ctrl, void const * const p_src, uint32_t const bytes);
fsp_err_t R_SRC_W_Read(src_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes);
fsp_err_t R_SRC_W_Enable(src_ctrl_t * const p_api_ctrl);
fsp_err_t R_SRC_W_Disable(src_ctrl_t * const p_api_ctrl);
fsp_err_t R_SRC_W_InfoGet(src_ctrl_t * const p_api_ctrl, src_info_t * const p_info);
fsp_err_t R_SRC_W_Close(src_ctrl_t * const p_api_ctrl);
fsp_err_t R_SRC_W_CallbackSet(src_ctrl_t * const          p_api_ctrl,
                              void (                    * p_callback)(src_callback_args_t *),
                              void * const                p_context,
                              src_callback_args_t * const p_callback_memory);
fsp_err_t R_SRC_W_ErrorClear(src_ctrl_t * const p_api_ctrl, src_w_error_t error);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_SRC_W_H

/*******************************************************************************************************************//**
 * @} (end defgroup SRC_W)
 **********************************************************************************************************************/
