/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_DAI_W_H
#define R_DAI_W_H

/*******************************************************************************************************************//**
 * @addtogroup DAI_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_dai_w_cfg.h"
#include "r_i2s_api.h"
#include "r_src_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** Maximum number of DAI TX/RX audio channels supported by the hardware. */
#define DAI_W_MAX_AUDIO_CHANNELS    (6U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** DAI frame format. */
typedef enum e_dai_w_format
{
    DAI_W_FORMAT_I2S = 0,              ///< I2S format
    DAI_W_FORMAT_LJF = 1,              ///< Left justified format
    DAI_W_FORMAT_RJF = 2,              ///< Right justified format
    DAI_W_FORMAT_DSP = 3,              ///< Digital signal processing format
} dai_w_format_t;

/** BCLK edge used to sample data input. Data output is driven on the opposite edge. */
typedef enum e_dai_w_bclk_edge
{
    DAI_W_BCLK_EDGE_RISING  = 0,       ///< Rising edge
    DAI_W_BCLK_EDGE_FALLING = 1,       ///< Falling edge
} dai_w_bclk_edge_t;

/** WCLK polarity setting. */
typedef enum e_dai_w_wclk_polarity
{
    DAI_W_WCLK_POLARITY_DEFAULT  = 0,  ///< Rising (LJF/RJF/DSP), Falling (I2S)
    DAI_W_WCLK_POLARITY_INVERTED = 1,  ///< Falling (LJF/RJF/DSP), Rising (I2S)
} dai_w_wclk_polarity_t;

/** Data output drive mode. */
typedef enum e_dai_w_data_out_mode
{
    DAI_W_DATA_OUT_ENABLED = 2,        ///< Data driven on all slots (single master)
    DAI_W_DATA_OUT_TDM     = 3,        ///< Data driven only during enabled slots (TDM)
} dai_w_data_out_mode_t;

/** DAI data output release timing in TDM mode. */
typedef enum e_dai_w_tdm_data_out_release
{
    DAI_W_TDM_DATA_OUT_RELEASE_NORMAL = 0, ///< Deassert data output enable at the end of the slot
    DAI_W_TDM_DATA_OUT_RELEASE_EARLY  = 1, ///< Deassert data output enable a half BCLK earlier than the end of the slot
} dai_w_tdm_data_out_release_t;

/** DAI block clock source. */
typedef enum e_dai_w_clock_source
{
    DAI_W_CLOCK_SOURCE_DIVN = 0,       ///< DIVN clock
    DAI_W_CLOCK_SOURCE_DIV1 = 1,       ///< DIV1 clock
} dai_w_clock_source_t;

/** DAI sample rate. */
typedef enum e_dai_w_sample_rate
{
    DAI_W_SAMPLE_RATE_8000_HZ   = 8000,   ///< 8 kHz sample rate
    DAI_W_SAMPLE_RATE_16000_HZ  = 16000,  ///< 16 kHz sample rate
    DAI_W_SAMPLE_RATE_24000_HZ  = 24000,  ///< 24 kHz sample rate
    DAI_W_SAMPLE_RATE_32000_HZ  = 32000,  ///< 32 kHz sample rate
    DAI_W_SAMPLE_RATE_48000_HZ  = 48000,  ///< 48 kHz sample rate
    DAI_W_SAMPLE_RATE_96000_HZ  = 96000,  ///< 96 kHz sample rate
    DAI_W_SAMPLE_RATE_192000_HZ = 192000, ///< 192 kHz sample rate
} dai_w_sample_rate_t;

/** DAI PCM FDIV value. */
typedef enum e_dai_w_pcm_fdiv
{
    DAI_W_PCM_FDIV_0     = 0x00000000U, ///< 0
    DAI_W_PCM_FDIV_1_2   = 0x00000002U, ///< 1/2   : 10
    DAI_W_PCM_FDIV_1_3   = 0x00000004U, ///< 1/3   : 100
    DAI_W_PCM_FDIV_2_3   = 0x00000006U, ///< 2/3   : 110
    DAI_W_PCM_FDIV_1_4   = 0x00000008U, ///< 1/4   : 1000
    DAI_W_PCM_FDIV_5_6   = 0x0000003EU, ///< 5/6   : 11.1110
    DAI_W_PCM_FDIV_5_8   = 0x000000DAU, ///< 5/8   : 1101.1010
    DAI_W_PCM_FDIV_5_12  = 0x00000A94U, ///< 5/12  : 1010.1001.0100
    DAI_W_PCM_FDIV_13_16 = 0x0000FBDEU, ///< 13/16 : 1111.1011.1101.1110
    DAI_W_PCM_FDIV_5_24  = 0x00884210U, ///< 5/24  : 1000.1000.0100.0010.0001.0000
    DAI_W_PCM_FDIV_29_32 = 0xFFDFFBFEU, ///< 29/32 : 1111.1111.1101.1111.1111.0111.1111.1110
} dai_w_pcm_fdiv_t;

/** DAI data source or destination selection. */
typedef enum e_dai_w_sel
{
    DAI_W_SEL_REGISTER = 0,            ///< Select register as the data source or destination
    DAI_W_SEL_SRC      = 1,            ///< Select SRC as the data source or destination
} dai_w_sel_t;

/** DMA state. */
typedef enum e_dai_w_dma_state
{
    DAI_W_DMA_STATE_1ST_BLOCK = 0,     ///< First half-block transfer complete
    DAI_W_DMA_STATE_2ND_BLOCK = 1,     ///< Second half-block transfer complete
} dai_w_dma_state_t;

/** Status of the request to SRC. */
typedef enum e_dai_w_request_status
{
    DAI_W_REQUEST_STATUS_INACTIVE        = 0, ///< Request is inactive
    DAI_W_REQUEST_STATUS_PENDING         = 1, ///< Request is pending
    DAI_W_REQUEST_STATUS_ACTIVE          = 2, ///< Request is active
    DAI_W_REQUEST_STATUS_RELEASE_PENDING = 3, ///< Request release is pending
} dai_w_request_status_t;

/** Request states for SRC. */
typedef struct st_dai_w_request_state
{
    volatile uint32_t * p_open;        ///< Pointer to the open request states for SRC
    volatile uint32_t * p_enable;      ///< Pointer to the enable request states for SRC
} dai_w_request_state_t;

/** DAI_W extended configuration. Referenced through i2s_cfg_t::p_extend. */
typedef struct st_dai_w_extended_cfg
{
    dai_w_format_t               format;              ///< Frame format
    dai_w_bclk_edge_t            bclk_polarity;       ///< BCLK edge used to sample data input
    dai_w_wclk_polarity_t        wclk_polarity;       ///< WCLK edge defining the start of the PCM frame
    dai_w_data_out_mode_t        data_out_mode;       ///< Data output drive mode
    dai_w_tdm_data_out_release_t tdm_data_out_timing; ///< Release the data output half a BCLK early in TDM mode

    uint8_t slot_count;                               ///< Total number of slots on the bus, 2 to 16

    /** Offset from the normal data format in BCLK cycles, 0 to @ref i2s_cfg_t::word_length */
    uint16_t data_format_offset;

    uint8_t channel_count;                     ///< Number of active audio channels, 2 to @ref DAI_W_MAX_AUDIO_CHANNELS
    uint8_t tx_slot[DAI_W_MAX_AUDIO_CHANNELS]; ///< Slot number (1 to 16) assigned to each transmit audio channel
    uint8_t rx_slot[DAI_W_MAX_AUDIO_CHANNELS]; ///< Slot number (1 to 16) assigned to each receive audio channel

    /** Number of frames transferred by the i2s_api_t::write, i2s_api_t::read and i2s_api_t::writeRead.
     *  This value is independent of the number of audio channels and corresponds to the number of sampling periods to
     *  be transferred. */
    uint32_t transfer_length;

    dai_w_sel_t          sel_tx;       ///< Transmit data source selection
    dai_w_sel_t          sel_rx;       ///< Receive data destination selection
    dai_w_clock_source_t clock_source; ///< DAI block clock source, master mode only
    dai_w_sample_rate_t  sample_rate;  ///< Audio sample rate

    dai_w_request_state_t * p_request; ///< Pointer to the request states to SRC

    /** To use DMA for TX link a Transfer instance here. Set to NULL if unused. */
    transfer_instance_t const * p_dma_tx[DAI_W_MAX_AUDIO_CHANNELS];

    /** To use DMA for RX link a Transfer instance here. Set to NULL if unused. */
    transfer_instance_t const * p_dma_rx[DAI_W_MAX_AUDIO_CHANNELS];

    /** To use SRC link a SRC instance here. Set to NULL if unused. */
    src_instance_t const * p_src;
} dai_w_extended_cfg_t;

/** DAI_W instance control block. DO NOT INITIALIZE. Initialization occurs when @ref i2s_api_t::open is called. */
typedef struct st_dai_w_instance_ctrl
{
    uint32_t          open;            ///< Indicates whether the open() API has been successfully called
    i2s_cfg_t const * p_cfg;           ///< Pointer to the configuration structure
    DAI_Type        * p_reg;           ///< Pointer to the DAI register base address
    i2s_state_t       state;           ///< Current driver state
    i2s_mute_t        mute;            ///< Whether transmit samples are muted
    bool              req_write;       ///< Indicates whether continuous transmission is active
    bool              req_read;        ///< Indicates whether continuous reception is active
    void            * p_tx_data;       ///< Buffer to transmit
    void            * p_rx_data;       ///< Buffer to receive
    dai_w_dma_state_t dma_state_tx;    ///< TX DMA state
    dai_w_dma_state_t dma_state_rx;    ///< RX DMA state
    bool              dma_req_tx[2];   ///< DMA request status for TX channels
    uint32_t          transfer_bytes;  ///< Number of bytes to transfer
    uint8_t           bit_shift;       ///< Bit shift value for data register input

    dai_w_request_state_t * p_request; ///< Pointer to the request states to SRC

    /** Pointer to callback and optional working memory */
    void (* p_callback)(i2s_callback_args_t *);
    i2s_callback_args_t * p_callback_memory;

    /** Pointer to context to be passed into callback function */
    void * p_context;
} dai_w_instance_ctrl_t;

/** DMA context for DAI. */
typedef struct st_dai_w_dma_context
{
    dai_w_instance_ctrl_t * p_ctrl;    ///< Pointer to the DAI_W instance control block
    dai_w_dma_state_t       dma_state; ///< DMA state for the request
} dai_w_dma_context_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const i2s_api_t g_i2s_on_dai_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_DAI_W_Open(i2s_ctrl_t * const p_api_ctrl, i2s_cfg_t const * const p_cfg);
fsp_err_t R_DAI_W_Stop(i2s_ctrl_t * const p_api_ctrl);
fsp_err_t R_DAI_W_Mute(i2s_ctrl_t * const p_api_ctrl, i2s_mute_t const mute_enable);
fsp_err_t R_DAI_W_Write(i2s_ctrl_t * const p_api_ctrl, void const * const p_src, uint32_t const bytes);
fsp_err_t R_DAI_W_Read(i2s_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes);
fsp_err_t R_DAI_W_WriteRead(i2s_ctrl_t * const p_api_ctrl,
                            void const * const p_src,
                            void * const       p_dest,
                            uint32_t const     bytes);
fsp_err_t R_DAI_W_StatusGet(i2s_ctrl_t * const p_api_ctrl, i2s_status_t * const p_status);
fsp_err_t R_DAI_W_Close(i2s_ctrl_t * const p_api_ctrl);
fsp_err_t R_DAI_W_CallbackSet(i2s_ctrl_t * const          p_api_ctrl,
                              void (                    * p_callback)(i2s_callback_args_t *),
                              void * const                p_context,
                              i2s_callback_args_t * const p_callback_memory);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end addtogroup DAI_W)
 **********************************************************************************************************************/
