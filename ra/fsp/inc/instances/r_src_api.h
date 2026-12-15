/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @ingroup RENESAS_AUDIO_INTERFACES
 * @defgroup SRC_API SRC Interface
 * @brief Interface for Sample Rate Converter.
 *
 * @section SRC_API_SUMMARY Summary
 * @brief The Sample Rate Converter (SRC) interface provides APIs and definitions.
 *
 * @{
 **********************************************************************************************************************/

#ifndef R_SRC_API_H
#define R_SRC_API_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

/* Register definitions, common services and error codes. */
#include "bsp_api.h"
#include "r_transfer_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#ifndef BSP_OVERRIDE_SRC_SAMPLE_RATE_T

/** Sample Rate */
typedef enum e_src_sample_rate
{
    SRC_SAMPLE_RATE_8000_HZ   = 8000,   ///< 8000 Hz
    SRC_SAMPLE_RATE_11025_HZ  = 11025,  ///< 11025 Hz
    SRC_SAMPLE_RATE_16000_HZ  = 16000,  ///< 16000 Hz
    SRC_SAMPLE_RATE_22050_HZ  = 22050,  ///< 22050 Hz
    SRC_SAMPLE_RATE_32000_HZ  = 32000,  ///< 32000 Hz
    SRC_SAMPLE_RATE_44100_HZ  = 44100,  ///< 44100 Hz
    SRC_SAMPLE_RATE_48000_HZ  = 48000,  ///< 48000 Hz
    SRC_SAMPLE_RATE_96000_HZ  = 96000,  ///< 96000 Hz
    SRC_SAMPLE_RATE_192000_HZ = 192000, ///< 192000 Hz
} src_sample_rate_t;

#endif

#ifndef BSP_OVERRIDE_SRC_PCM_WIDTH_T

/** Audio PCM width */
typedef enum e_src_pcm_width
{
    SRC_PCM_WIDTH_8_BITS  = 8,         ///< Using 8-bit PCM
    SRC_PCM_WIDTH_16_BITS = 16,        ///< Using 16-bit PCM
    SRC_PCM_WIDTH_18_BITS = 18,        ///< Using 18-bit PCM
    SRC_PCM_WIDTH_20_BITS = 20,        ///< Using 20-bit PCM
    SRC_PCM_WIDTH_22_BITS = 22,        ///< Using 22-bit PCM
    SRC_PCM_WIDTH_24_BITS = 24,        ///< Using 24-bit PCM
    SRC_PCM_WIDTH_32_BITS = 32,        ///< Using 32-bit PCM
} src_pcm_width_t;

#endif

/** Events that can trigger a callback function */
typedef enum e_src_event
{
    SRC_EVENT_TRANSFER_REQUEST_IN,     ///< Input transfer request.
    SRC_EVENT_TRANSFER_REQUEST_OUT,    ///< Output transfer request.
    SRC_EVENT_ERR_OVERFLOW_IN,         ///< Input overflow error.
    SRC_EVENT_ERR_OVERFLOW_OUT,        ///< Output overflow error.
    SRC_EVENT_ERR_UNDERFLOW_IN,        ///< Input underflow error.
    SRC_EVENT_ERR_UNDERFLOW_OUT,       ///< Output underflow error.
} src_event_t;

/** Acquisition status. */
typedef enum e_src_state
{
    SRC_STATUS_NOT_READY = 0,          ///< Acquisition not ready.
    SRC_STATUS_READY     = 1,          ///< Acquisition ready.
} src_state_t;

/** Error status. */
typedef enum e_src_error
{
    SRC_ERROR_NONE     = 0,            ///< No error.
    SRC_ERROR_OCCURRED = 1,            ///< Error occurred.
} src_error_t;

/** SRC information returned by infoGet. */
typedef struct st_src_info
{
    src_state_t state_in;              ///< Input acquisition state.
    src_state_t state_out;             ///< Output acquisition state.
    src_error_t overflow_in;           ///< Input overflow state.
    src_error_t overflow_out;          ///< Output overflow state.
    src_error_t underflow_in;          ///< Input underflow state.
    src_error_t underflow_out;         ///< Output underflow state.
    uint32_t    sample_rate_in;        ///< Input sample rate.
    uint32_t    sample_rate_out;       ///< Output sample rate.
} src_info_t;

/** Callback function parameter data */
typedef struct st_src_callback_args
{
    uint8_t     channel;               ///< Device channel number.
    src_event_t event;                 ///< The event can be used to identify what caused the callback.

    /** Placeholder for user data.  Set in @ref src_api_t::open function in @ref src_cfg_t. */
    void * p_context;
} src_callback_args_t;

/** SRC generic configuration. */
typedef struct st_src_cfg
{
    uint8_t           channel;         ///< Hardware SRC instance number to be used
    src_sample_rate_t sample_rate_in;  ///< Input sample rate.
    src_sample_rate_t sample_rate_out; ///< Output sample rate.
    src_pcm_width_t   pcm_width_in;    ///< Audio PCM data width for input.
    src_pcm_width_t   pcm_width_out;   ///< Audio PCM data width for output.

    /** To use DTC/DMAC for input link a Transfer instance here.  Set to NULL if unused. */
    transfer_instance_t const * p_transfer_in1;
    transfer_instance_t const * p_transfer_in2;

    /** To use DTC/DMAC for output link a Transfer instance here.  Set to NULL if unused. */
    transfer_instance_t const * p_transfer_out1;
    transfer_instance_t const * p_transfer_out2;

    /** Callback provided when an SRC ISR occurs.  Set to NULL for no CPU interrupt. */
    void (* p_callback)(src_callback_args_t * p_args);

    /** Placeholder for user data.  Passed to the user callback in @ref src_callback_args_t. */
    void       * p_context;
    void const * p_extend;             ///< Extension parameter for hardware specific settings.
    uint8_t      ini_ipl;              ///< Input transfer request interrupt priority
    uint8_t      outi_ipl;             ///< Output transfer request interrupt priority
    IRQn_Type    ini_irq;              ///< Input transfer request IRQ number
    IRQn_Type    outi_irq;             ///< Output transfer request IRQ number
} src_cfg_t;

/** SRC control block.  Allocate an instance specific control block to pass into the SRC API calls.
 */
typedef void src_ctrl_t;

/** SRC functions implemented at the HAL layer will follow this API. */
typedef struct st_src_api
{
    /** Initial configuration.
     *
     * @param[in,out] p_ctrl   Pointer to control block. Must be declared by user. Elements set here.
     * @param[in]     p_cfg    Pointer to configuration structure. All elements of this structure must be set by user.
     */
    fsp_err_t (* open)(src_ctrl_t * const p_ctrl, src_cfg_t const * const p_cfg);

    /** Write data to the SRC input.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     * @param[in]   p_src      Buffer of PCM samples.  Must be 4 byte aligned.
     * @param[in]   bytes      Number of bytes in the buffer.  Recommended requesting a multiple of 8 bytes.  If not
     *                         a multiple of 8, padding 0s will be added to transmission to make it a multiple of 8.
     */
    fsp_err_t (* write)(src_ctrl_t * const p_ctrl, void const * const p_src, uint32_t const bytes);

    /** Read data from the SRC output.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     * @param[in]   p_dest     Buffer to store PCM samples.  Must be 4 byte aligned.
     * @param[in]   bytes      Number of bytes in the buffer.  Recommended requesting a multiple of 8 bytes.  If not
     *                         a multiple of 8, receive will stop at the multiple of 8 below requested bytes.
     */
    fsp_err_t (* read)(src_ctrl_t * const p_ctrl, void * const p_dest, uint32_t const bytes);

    /** Enable the SRC.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     */
    fsp_err_t (* enable)(src_ctrl_t * const p_ctrl);

    /** Disable the SRC.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     */
    fsp_err_t (* disable)(src_ctrl_t * const p_ctrl);

    /** Get current information and store it in provided pointer p_info.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     * @param[in]   p_info     Pointer to SRC information structure
     */
    fsp_err_t (* infoGet)(src_ctrl_t * const p_ctrl, src_info_t * const p_info);

    /** Allows driver to be reconfigured and may reduce power consumption.
     *
     * @param[in]   p_ctrl     Control block set in @ref src_api_t::open call for this instance.
     */
    fsp_err_t (* close)(src_ctrl_t * const p_ctrl);

    /** Specify callback function and optional context pointer and callback memory pointer.
     *
     * @param[in]   p_ctrl                Pointer to the SRC control block.
     * @param[in]   p_callback            Callback function
     * @param[in]   p_context             Pointer to send to callback function
     * @param[in]   p_callback_memory     Pointer to volatile memory where callback structure can be allocated.
     *                                    Callback arguments allocated here are only valid during the callback.
     */
    fsp_err_t (* callbackSet)(src_ctrl_t * const p_ctrl, void (* p_callback)(src_callback_args_t *),
                              void * const p_context, src_callback_args_t * const p_callback_memory);
} src_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_src_instance
{
    src_ctrl_t      * p_ctrl;          ///< Pointer to the control structure for this instance
    src_cfg_t const * p_cfg;           ///< Pointer to the configuration structure for this instance
    src_api_t const * p_api;           ///< Pointer to the API structure for this instance
} src_instance_t;

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end defgroup SRC_API)
 **********************************************************************************************************************/
