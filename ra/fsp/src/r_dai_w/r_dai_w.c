/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_dai_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* "DAIW" in ASCII, used to determine if the driver is open. */
#define DAI_W_PRV_OPEN                (0x44414957U)

/* Maximum and minimum PCM divider value. */
#define DAI_W_PRV_PCM_DIV_MAX         (500U)
#define DAI_W_PRV_PCM_DIV_MIN         (2U)

/* Coefficient values for DAI_W configuration. */
#define DAI_W_PRV_COEFF_1             (1U)
#define DAI_W_PRV_COEFF_2             (2U)
#define DAI_W_PRV_COEFF_3             (3U)
#define DAI_W_PRV_COEFF_4             (4U)
#define DAI_W_PRV_COEFF_6             (6U)
#define DAI_W_PRV_COEFF_8             (8U)
#define DAI_W_PRV_COEFF_12            (12U)
#define DAI_W_PRV_COEFF_16            (16U)
#define DAI_W_PRV_COEFF_24            (24U)
#define DAI_W_PRV_COEFF_32            (32U)
#define DAI_W_PRV_COEFF_48            (48U)
#define DAI_W_PRV_COEFF_64            (64U)
#define DAI_W_PRV_COEFF_96            (96U)
#define DAI_W_PRV_COEFF_128           (128U)

/* Number of bits held by DAI_OFFSET_LSB_REG.OFFSET_LSB. */
#define DAI_W_PRV_OFFSET_LSB_BITS     (8U)

/* Value written to DAI_TXn_CH_REG / DAI_RXn_CH_REG to disable a channel. */
#define DAI_W_PRV_CHANNEL_DISABLED    (0U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * dai_w_prv_ns_callback)(i2s_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile dai_w_prv_ns_callback)(i2s_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/

static fsp_err_t r_dai_w_clock_config(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_hw_config(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_channel_map_config(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_stop_transfer(dai_w_instance_ctrl_t * const p_ctrl);
static fsp_err_t r_dai_w_start_transfer(dai_w_instance_ctrl_t * const p_ctrl,
                                        void const * const            p_src,
                                        void * const                  p_dest,
                                        uint32_t const                bytes);
static fsp_err_t r_dai_w_write_data(dai_w_instance_ctrl_t * const p_ctrl, void const * const p_src,
                                    uint32_t const bytes);
static void r_dai_w_call_callback(dai_w_instance_ctrl_t * const p_ctrl, i2s_event_t event);

#if DAI_W_CFG_DMA_ENABLE
static fsp_err_t r_dai_w_dma_config(dai_w_instance_ctrl_t * const p_ctrl);
static fsp_err_t r_dai_w_enable_dma(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_disable_dma(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_clear_dma_buffer(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_close_dma(dai_w_instance_ctrl_t * const p_ctrl);

#endif

#if DAI_W_CFG_SRC_ENABLE
static fsp_err_t r_dai_w_src_config(dai_w_instance_ctrl_t * const p_ctrl);
static fsp_err_t r_dai_w_write_src(dai_w_instance_ctrl_t * const p_ctrl, void const * const p_src,
                                   uint32_t const bytes);
static fsp_err_t r_dai_w_enable_src(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_disable_src(dai_w_instance_ctrl_t * const p_ctrl);
static void      r_dai_w_close_src(dai_w_instance_ctrl_t * const p_ctrl);

#endif

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/

#if DAI_W_CFG_DMA_ENABLE
void dai_w_tx_dmac_callback(transfer_callback_args_t * p_args);
void dai_w_rx_dmac_callback(transfer_callback_args_t * p_args);

#endif

#if DAI_W_CFG_SRC_ENABLE
void dai_w_src_callback(src_callback_args_t * p_args);

#endif

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** DAI_W implementation of the I2S interface. */
const i2s_api_t g_i2s_on_dai_w =
{
    .open        = R_DAI_W_Open,
    .stop        = R_DAI_W_Stop,
    .mute        = R_DAI_W_Mute,
    .write       = R_DAI_W_Write,
    .read        = R_DAI_W_Read,
    .writeRead   = R_DAI_W_WriteRead,
    .statusGet   = R_DAI_W_StatusGet,
    .close       = R_DAI_W_Close,
    .callbackSet = R_DAI_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup DAI_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initializes the DAI peripheral and applies the user configuration. Implements @ref i2s_api_t::open.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Open
 *
 * @retval FSP_SUCCESS            The DAI was opened successfully.
 * @retval FSP_ERR_ASSERTION      The pointer to p_api_ctrl, p_cfg or p_cfg->p_extend is null.
 * @retval FSP_ERR_ALREADY_OPEN   The control block has already been opened.
 * @retval FSP_ERR_INVALID_MODE   The PCM divider is out of the valid range or the clock source is invalid.
 * @return See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes.
 *         This function calls: @ref transfer_api_t::open @ref src_api_t::open
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Open (i2s_ctrl_t * const p_api_ctrl, i2s_cfg_t const * const p_cfg)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    dai_w_extended_cfg_t const * p_extend = (dai_w_extended_cfg_t const *) p_cfg->p_extend;

    p_ctrl->p_cfg          = p_cfg;
    p_ctrl->p_reg          = DAI;
    p_ctrl->state          = I2S_STATE_STOPPED;
    p_ctrl->mute           = I2S_MUTE_OFF;
    p_ctrl->req_write      = false;
    p_ctrl->req_read       = false;
    p_ctrl->p_tx_data      = NULL;
    p_ctrl->p_rx_data      = NULL;
    p_ctrl->transfer_bytes = ((I2S_PCM_WIDTH_16_BITS == p_cfg->pcm_width) ? sizeof(int16_t) : sizeof(int32_t)) *
                             p_extend->channel_count * p_extend->transfer_length;
    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_callback_memory = NULL;
    p_ctrl->p_context         = p_cfg->p_context;

    switch (p_cfg->pcm_width)
    {
        case I2S_PCM_WIDTH_16_BITS:
        {
            p_ctrl->bit_shift = 16U;
            break;
        }

        case I2S_PCM_WIDTH_20_BITS:
        {
            p_ctrl->bit_shift = 12U;
            break;
        }

        case I2S_PCM_WIDTH_24_BITS:
        {
            p_ctrl->bit_shift = 8U;
            break;
        }

        case I2S_PCM_WIDTH_32_BITS:
        default:
        {
            p_ctrl->bit_shift = 0U;
            break;
        }
    }

    /* Configure the audio clock before touching the DAI itself. */
    fsp_err_t err = r_dai_w_clock_config(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

#if DAI_W_CFG_DMA_ENABLE
    p_ctrl->dma_state_tx = DAI_W_DMA_STATE_2ND_BLOCK;
    p_ctrl->dma_state_rx = DAI_W_DMA_STATE_2ND_BLOCK;

    p_ctrl->dma_req_tx[DAI_W_DMA_STATE_1ST_BLOCK] = false;
    p_ctrl->dma_req_tx[DAI_W_DMA_STATE_2ND_BLOCK] = false;

    /* Configure DMA. */
    err = r_dai_w_dma_config(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

#if DAI_W_CFG_SRC_ENABLE
    dai_w_request_state_t * p_request = p_extend->p_request;

    p_ctrl->p_request = p_request;
    if (NULL != p_request)
    {
        if ((NULL != p_request->p_open) && (NULL != p_request->p_enable))
        {
            *p_request->p_open   = DAI_W_REQUEST_STATUS_INACTIVE;
            *p_request->p_enable = DAI_W_REQUEST_STATUS_INACTIVE;
        }
    }

    /* Configure SRC. */
    err = r_dai_w_src_config(p_ctrl);
    if (err != FSP_SUCCESS)
    {
 #if DAI_W_CFG_DMA_ENABLE
        r_dai_w_close_dma(p_ctrl);
 #endif
        FSP_RETURN(err);
    }

#else
    p_ctrl->p_request = NULL;
#endif

    /* All DAI control signals must be set up while the DAI is disabled. */
    r_dai_w_hw_config(p_ctrl);
    r_dai_w_channel_map_config(p_ctrl);

    p_ctrl->open = DAI_W_PRV_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops any transfer in progress. Implements @ref i2s_api_t::stop.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Stop
 *
 * @retval FSP_SUCCESS         Communication was stopped.
 * @retval FSP_ERR_ASSERTION   The pointer to p_api_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN    The control block has not been opened.
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Stop (i2s_ctrl_t * const p_api_ctrl)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    r_dai_w_stop_transfer(p_ctrl);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enables or disables mute. While mute is enabled zeroes are written to the DAI transmit registers instead of the
 * user data, so the frame timing and the transmit buffer consumption are unaffected. Implements @ref i2s_api_t::mute.
 *
 * @note When the SRC is used for DAI transmission and the PDM is routed to the SRC input, the mute function is not
 *       available.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Mute
 *
 * @retval FSP_SUCCESS           Mute state was updated.
 * @retval FSP_ERR_ASSERTION     The pointer to p_api_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN      The control block has not been opened.
 * @retval FSP_ERR_INVALID_MODE  The mute function is not available with the current configuration.
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Mute (i2s_ctrl_t * const p_api_ctrl, i2s_mute_t const mute_enable)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    FSP_ERROR_RETURN((DAI_W_SEL_REGISTER == p_extend->sel_tx) || (NULL == p_ctrl->p_request), FSP_ERR_INVALID_MODE);

    p_ctrl->mute = mute_enable;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Starts a transmit only transfer. Each frame contains one sample per active transmit channel. The sample width is set
 * by i2s_cfg_t::pcm_width (16, 20, 24 or 32 bits). Implements @ref i2s_api_t::write.
 *
 * @note The expected type of p_src is (int16_t *) when i2s_cfg_t::pcm_width is configured as I2S_PCM_WIDTH_16_BITS;
 *       otherwise, (int32_t *) is expected.
 * @note Samples in p_src are interleaved by sample across the 2 to 6 active transmit channels specified by
 *       dai_w_extended_cfg_t::channel_count. For N active channels, the order is channel 1 sample 1, channel 2
 *       sample 1, ..., channel N sample 1, followed by channel 1 sample 2, channel 2 sample 2, ..., and so on.
 * @note Calling this API starts continuous transmission, which continues until R_DAI_W_Stop is called. To supply
 *       subsequent data, call R_DAI_W_Write from the I2S_EVENT_TX_EMPTY callback. The driver uses two transmit
 *       buffers, so I2S_EVENT_TX_EMPTY indicates that one buffer's transfer has completed; it does not mean that
 *       both buffers are empty. A transfer started by R_DAI_W_Write is complete when the second I2S_EVENT_TX_EMPTY
 *       callback occurs after R_DAI_W_Write has been called.
 * @note When the first R_DAI_W_Write call starts a transfer while the DAI is stopped, keep the data referenced by
 *       p_src valid until the I2S_EVENT_TX_EMPTY callback is invoked. For subsequent calls made after transmission has
 *       started, the data referenced by p_src is copied before the API returns and can be reused after return.
 * @note The bytes argument must be set to dai_w_extended_cfg_t::channel_count x dai_w_extended_cfg_t::transfer_length
 *       x data width. The data width is 2 when the i2s_cfg_t::pcm_width is 16 bits, and 4 otherwise.
 * @note When the SRC is used for DAI transmission and the DAI operates in slave mode, the Write API must be called
 *       after the external clock is supplied.
 * @note When the SRC is used for DAI transmission and the PDM is routed to the SRC input, the p_src and bytes arguments
 *       are ignored and can be set to any values.
 * @note When the SRC is used for DAI transmission and the PDM is routed to the SRC input, the SRC is enabled and data
 *       transfer begins after both the DAI and PDM have started their transfers.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Write
 *
 * @retval FSP_SUCCESS            The transfer was started.
 * @retval FSP_ERR_ASSERTION      The pointer to p_api_ctrl or p_src is null.
 * @retval FSP_ERR_NOT_OPEN       The control block has not been opened.
 * @retval FSP_ERR_INVALID_SIZE   bytes is not equal to dai_w_extended_cfg_t::transfer_length x the frame size
 *                                (dai_w_extended_cfg_t::channel_count x the sample size, which is 2 bytes for
 *                                I2S_PCM_WIDTH_16_BITS and 4 bytes for the other PCM widths).
 * @retval FSP_ERR_INVALID_MODE   The required DMA has not been instantiated.
 * @return See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes.
 *         This function calls: @ref transfer_api_t::enable
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Write (i2s_ctrl_t * const p_api_ctrl, void const * const p_src, uint32_t const bytes)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Skip the p_src and bytes parameter checks if the PDM input data is output directly to DAI. */
    if ((DAI_W_SEL_REGISTER == p_extend->sel_tx) || (NULL == p_ctrl->p_request))
    {
#if DAI_W_CFG_PARAM_CHECKING_ENABLE
        FSP_ASSERT(NULL != p_src);
#endif

        /* Perform the byte size check regardless of whether parameter checking is enabled or disabled. */
        FSP_ERROR_RETURN(p_ctrl->transfer_bytes == bytes, FSP_ERR_INVALID_SIZE);
    }

    fsp_err_t err = r_dai_w_start_transfer(p_ctrl, p_src, NULL, bytes);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Starts a receive only transfer. Each frame contains one sample per active receive channel. The sample width is set
 * by i2s_cfg_t::pcm_width (16, 20, 24 or 32 bits). Implements @ref i2s_api_t::read.
 *
 * @note The expected type of p_dest is (int16_t *) when i2s_cfg_t::pcm_width is configured as I2S_PCM_WIDTH_16_BITS;
 *       otherwise, (int32_t *) is expected.
 * @note Samples in p_dest are interleaved by sample across the 2 to 6 active receive channels specified by
 *       dai_w_extended_cfg_t::channel_count. For N active channels, the order is channel 1 sample 1, channel 2
 *       sample 1, ..., channel N sample 1, followed by channel 1 sample 2, channel 2 sample 2, ..., and so on.
 * @note Calling this API starts continuous reception, which continues until R_DAI_W_Stop is called. Received data is
 *       copied to p_dest before the I2S_EVENT_RX_FULL callback is invoked. Call R_DAI_W_Read again from this callback
 *       to read subsequent data.
 * @note The bytes argument must be set to dai_w_extended_cfg_t::channel_count x dai_w_extended_cfg_t::transfer_length
 *       x data width. The data width is 2 when the i2s_cfg_t::pcm_width is 16 bits, and 4 otherwise.
 * @note When the SRC is used for DAI reception and the DAI operates in slave mode, the Read API must be called after
 *       the external clock is supplied.
 * @note When the SRC is used for DAI reception and the PDM is routed to the SRC output, the p_dest and bytes arguments
 *       are ignored and can be set to any values.
 * @note When the SRC is used for DAI reception and the PDM is routed to the SRC output, the SRC is enabled and data
 *       transfer begins after both the DAI and PDM have started their transfers.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Read
 *
 * @retval FSP_SUCCESS            The transfer was started.
 * @retval FSP_ERR_ASSERTION      The pointer to p_api_ctrl or p_dest is null.
 * @retval FSP_ERR_NOT_OPEN       The control block has not been opened.
 * @retval FSP_ERR_INVALID_SIZE   bytes is not equal to dai_w_extended_cfg_t::transfer_length x the frame size
 *                                (dai_w_extended_cfg_t::channel_count x the sample size, which is 2 bytes for
 *                                I2S_PCM_WIDTH_16_BITS and 4 bytes for the other PCM widths).
 * @retval FSP_ERR_INVALID_MODE   The required DMA has not been instantiated.
 * @return See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes.
 *         This function calls: @ref transfer_api_t::enable
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Read (i2s_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Skip the p_dest and bytes parameter checks if the DAI input data is output directly to PDM. */
    if ((DAI_W_SEL_REGISTER == p_extend->sel_rx) || (NULL == p_ctrl->p_request))
    {
#if DAI_W_CFG_PARAM_CHECKING_ENABLE
        FSP_ASSERT(NULL != p_dest);
#endif

        /* Perform the byte size check regardless of whether parameter checking is enabled or disabled. */
        FSP_ERROR_RETURN(p_ctrl->transfer_bytes == bytes, FSP_ERR_INVALID_SIZE);
    }

    fsp_err_t err = r_dai_w_start_transfer(p_ctrl, NULL, p_dest, bytes);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Starts a simultaneous transmit and receive transfer. The same number of bytes is transmitted and received.
 * Implements @ref i2s_api_t::writeRead.
 *
 * @note Refer to the notes for R_DAI_W_Write and R_DAI_W_Read.
 * @note This API can only be called to start a transfer while the DAI is stopped. For subsequent data,
 *       call R_DAI_W_Write from the I2S_EVENT_TX_EMPTY callback and R_DAI_W_Read from the I2S_EVENT_RX_FULL callback.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_WriteRead
 *
 * @retval FSP_SUCCESS            The transfer was started.
 * @retval FSP_ERR_ASSERTION      The pointer to p_api_ctrl, p_src, or p_dest is null.
 * @retval FSP_ERR_NOT_OPEN       The control block has not been opened.
 * @retval FSP_ERR_INVALID_STATE  The interface is not in the stopped state.
 * @retval FSP_ERR_INVALID_SIZE   bytes is not equal to dai_w_extended_cfg_t::transfer_length x the frame size
 *                                (dai_w_extended_cfg_t::channel_count x the sample size, which is 2 bytes for
 *                                I2S_PCM_WIDTH_16_BITS and 4 bytes for the other PCM widths).
 * @retval FSP_ERR_INVALID_MODE   The required DMA has not been instantiated.
 * @return See @ref RENESAS_ERROR_CODES or functions called by this function for other possible return codes.
 *         This function calls: @ref transfer_api_t::enable
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_WriteRead (i2s_ctrl_t * const p_api_ctrl,
                             void const * const p_src,
                             void * const       p_dest,
                             uint32_t const     bytes)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);

    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Skip the p_src parameter check if the PDM input data is output directly to DAI. */
    if ((DAI_W_SEL_REGISTER == p_extend->sel_tx) || (NULL == p_ctrl->p_request))
    {
        FSP_ASSERT(NULL != p_src);
    }

    /* Skip the p_dest parameter check if the DAI input data is output directly to PDM. */
    if ((DAI_W_SEL_REGISTER == p_extend->sel_rx) || (NULL == p_ctrl->p_request))
    {
        FSP_ASSERT(NULL != p_dest);
    }
#endif

    /* Perform the byte size check regardless of whether parameter checking is enabled or disabled. */
    FSP_ERROR_RETURN(p_ctrl->transfer_bytes == bytes, FSP_ERR_INVALID_SIZE);

    FSP_ERROR_RETURN(I2S_STATE_STOPPED == p_ctrl->state, FSP_ERR_INVALID_STATE);

    fsp_err_t err = r_dai_w_start_transfer(p_ctrl, p_src, p_dest, bytes);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Returns the current driver state. Implements @ref i2s_api_t::statusGet.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_StatusGet
 *
 * @retval FSP_SUCCESS         The status was written to p_status.
 * @retval FSP_ERR_ASSERTION   The pointer to p_api_ctrl or p_status is null.
 * @retval FSP_ERR_NOT_OPEN    The control block has not been opened.
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_StatusGet (i2s_ctrl_t * const p_api_ctrl, i2s_status_t * const p_status)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_status->state = p_ctrl->state;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops the DAI, disables the audio clock. Implements @ref i2s_api_t::close.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_Close
 *
 * @retval FSP_SUCCESS         The driver was closed.
 * @retval FSP_ERR_ASSERTION   The pointer to p_api_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN    The control block has not been opened.
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_Close (i2s_ctrl_t * const p_api_ctrl)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    r_dai_w_stop_transfer(p_ctrl);

#if DAI_W_CFG_DMA_ENABLE
    r_dai_w_close_dma(p_ctrl);
#endif

#if DAI_W_CFG_SRC_ENABLE
    r_dai_w_close_src(p_ctrl);
#endif

    p_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the user callback, the context and the optional callback argument memory.
 * Implements @ref i2s_api_t::callbackSet.
 *
 * Example:
 * @snippet r_dai_w_example.c R_DAI_W_CallbackSet
 *
 * @retval FSP_SUCCESS                  The callback was updated.
 * @retval FSP_ERR_ASSERTION            The pointer to p_api_ctrl or p_callback is null.
 * @retval FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure but p_callback_memory is not in non-secure memory.
 **********************************************************************************************************************/
fsp_err_t R_DAI_W_CallbackSet (i2s_ctrl_t * const          p_api_ctrl,
                               void (                    * p_callback)(i2s_callback_args_t *),
                               void * const                p_context,
                               i2s_callback_args_t * const p_callback_memory)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_api_ctrl;

#if DAI_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(DAI_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    i2s_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(i2s_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup DAI_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configures the PCM clock generator in the audio unit. The clock is only generated in master mode.
 *
 * @param[in] p_ctrl   Pointer to the control block.
 *
 * @retval FSP_SUCCESS             The clock was configured successfully.
 * @retval FSP_ERR_INVALID_MODE    The PCM divider is out of the valid range or the clock source is invalid.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_clock_config (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    APU->APU_PCM_CLK_REG_b.PCM_CLK_EN = 0U;

    uint32_t clock;

    if (I2S_MODE_MASTER == p_ctrl->p_cfg->operating_mode)
    {
        dai_w_clock_source_t clock_source = p_extend->clock_source;

        if (DAI_W_CLOCK_SOURCE_DIVN == clock_source)
        {
            clock = BSP_DIVN_FREQ_HZ;
        }
        else
        {
            switch (CRG_TOP->CLK_CTRL_REG_b.SYS_CLK_SEL)
            {
                case CRG_TOP_CLK_CTRL_REG_SYS_CLK_SEL_SEL_XTAL32M:
                {
                    clock = R_BSP_SourceClockHzGet(FSP_PRIV_CLOCK_XTALM);
                    break;
                }

                case CRG_TOP_CLK_CTRL_REG_SYS_CLK_SEL_SEL_XTAL64M:
                {
                    clock = R_BSP_SourceClockHzGet(FSP_PRIV_CLOCK_XTALM_DBLR);
                    break;
                }

                case CRG_TOP_CLK_CTRL_REG_SYS_CLK_SEL_SEL_PLL:
                {
                    clock = R_BSP_SourceClockHzGet(FSP_PRIV_CLOCK_PLL);
                    break;
                }

                default:
                {
                    FSP_RETURN(FSP_ERR_INVALID_MODE);
                    break;
                }
            }
        }

        uint32_t coeff = (BSP_PLL_FREQ_HZ / clock) * (1U << p_ctrl->p_cfg->word_length) *
                         (p_extend->sample_rate / DAI_W_SAMPLE_RATE_8000_HZ);

        uint16_t pcm_div = (uint16_t) (DAI_W_PRV_PCM_DIV_MAX / coeff);
        FSP_ERROR_RETURN((DAI_W_PRV_PCM_DIV_MIN <= pcm_div), FSP_ERR_INVALID_MODE);

        uint32_t pcm_fdiv;
        switch (coeff)
        {
            case DAI_W_PRV_COEFF_1:
            case DAI_W_PRV_COEFF_2:
            case DAI_W_PRV_COEFF_4:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_0;
                break;
            }

            case DAI_W_PRV_COEFF_3:
            case DAI_W_PRV_COEFF_12:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_2_3;
                break;
            }

            case DAI_W_PRV_COEFF_6:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_1_3;
                break;
            }

            case DAI_W_PRV_COEFF_8:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_1_2;
                break;
            }

            case DAI_W_PRV_COEFF_16:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_1_4;
                break;
            }

            case DAI_W_PRV_COEFF_24:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_5_6;
                break;
            }

            case DAI_W_PRV_COEFF_32:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_5_8;
                break;
            }

            case DAI_W_PRV_COEFF_48:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_5_12;
                break;
            }

            case DAI_W_PRV_COEFF_64:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_13_16;
                break;
            }

            case DAI_W_PRV_COEFF_96:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_5_24;
                break;
            }

            case DAI_W_PRV_COEFF_128:
            {
                pcm_fdiv = DAI_W_PCM_FDIV_29_32;
                break;
            }

            default:
            {
                FSP_RETURN(FSP_ERR_INVALID_MODE);
                break;
            }
        }

        APU->APU_PCM_DIV_REG  = pcm_div & APU_APU_PCM_DIV_REG_PCM_DIV_Msk;
        APU->APU_PCM_FDIV_REG = pcm_fdiv;

        APU->APU_PCM_CLK_REG_b.PCM_SRC_SEL = clock_source;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Applies the frame configuration to the DAI. The DAI must be disabled while this function runs.
 *
 * @param[in] p_ctrl      Pointer to the control block.
 **********************************************************************************************************************/
static void r_dai_w_hw_config (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* All DAI related control signals must be set up while the DAI is disabled. */
    p_ctrl->p_reg->DAI_ENABLE_REG = 0U;

    p_ctrl->p_reg->DAI_MODE_REG     = p_ctrl->p_cfg->operating_mode;
    p_ctrl->p_reg->DAI_SLOT_CNT_REG = ((uint32_t) p_extend->slot_count << DAI_DAI_SLOT_CNT_REG_SLOT_CNT_Pos) &
                                      DAI_DAI_SLOT_CNT_REG_SLOT_CNT_Msk;
    p_ctrl->p_reg->DAI_CONFIG_REG = ((uint32_t) p_extend->format << DAI_DAI_CONFIG_REG_FORMAT_Pos) |
                                    ((uint32_t) p_ctrl->p_cfg->word_length << DAI_DAI_CONFIG_REG_FRAME_LEN_Pos);
    p_ctrl->p_reg->DAI_W_LEN_REG         = p_ctrl->p_cfg->pcm_width;
    p_ctrl->p_reg->DAI_DATA_OUT_CTRL_REG =
        ((uint32_t) p_extend->bclk_polarity << DAI_DAI_DATA_OUT_CTRL_REG_BCLK_POL_Pos) |
        ((uint32_t) p_extend->wclk_polarity << DAI_DAI_DATA_OUT_CTRL_REG_WCLK_POL_Pos) |
        ((uint32_t) p_extend->data_out_mode << DAI_DAI_DATA_OUT_CTRL_REG_DATA_OUT_EN_Pos) |
        ((uint32_t) p_extend->tdm_data_out_timing << DAI_DAI_DATA_OUT_CTRL_REG_TDM_EARLY_RLS_Pos);

    p_ctrl->p_reg->DAI_OFFSET_MSB_REG_b.OFFSET_MSB =
        (p_extend->data_format_offset >> DAI_W_PRV_OFFSET_LSB_BITS) & DAI_DAI_OFFSET_MSB_REG_OFFSET_MSB_Msk;
    p_ctrl->p_reg->DAI_OFFSET_LSB_REG_b.OFFSET_LSB =
        p_extend->data_format_offset & DAI_DAI_OFFSET_LSB_REG_OFFSET_LSB_Msk;
}

/*******************************************************************************************************************//**
 * Maps the enabled transmit and receive channels onto bus slots and selects the transmit data source.
 *
 * @param[in] p_ctrl  Pointer to the control block.
 **********************************************************************************************************************/
static void r_dai_w_channel_map_config (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    volatile uint32_t * p_tx_ch[DAI_W_MAX_AUDIO_CHANNELS] =
    {
        &p_ctrl->p_reg->DAI_TX1_CH_REG,
        &p_ctrl->p_reg->DAI_TX2_CH_REG,
        &p_ctrl->p_reg->DAI_TX3_CH_REG,
        &p_ctrl->p_reg->DAI_TX4_CH_REG,
        &p_ctrl->p_reg->DAI_TX5_CH_REG,
        &p_ctrl->p_reg->DAI_TX6_CH_REG,
    };

    volatile uint32_t * p_rx_ch[DAI_W_MAX_AUDIO_CHANNELS] =
    {
        &p_ctrl->p_reg->DAI_RX1_CH_REG,
        &p_ctrl->p_reg->DAI_RX2_CH_REG,
        &p_ctrl->p_reg->DAI_RX3_CH_REG,
        &p_ctrl->p_reg->DAI_RX4_CH_REG,
        &p_ctrl->p_reg->DAI_RX5_CH_REG,
        &p_ctrl->p_reg->DAI_RX6_CH_REG,
    };

    for (uint32_t i = 0U; i < DAI_W_MAX_AUDIO_CHANNELS; i++)
    {
        *p_tx_ch[i] = (i < p_extend->channel_count) ? p_extend->tx_slot[i] : DAI_W_PRV_CHANNEL_DISABLED;
        *p_rx_ch[i] = (i < p_extend->channel_count) ? p_extend->rx_slot[i] : DAI_W_PRV_CHANNEL_DISABLED;
    }

    p_ctrl->p_reg->DAI_TX_MUX_REG = (DAI_W_SEL_SRC == p_extend->sel_tx) ?
                                    DAI_DAI_TX_MUX_REG_DAI_TX1_SEL_Msk | DAI_DAI_TX_MUX_REG_DAI_TX2_SEL_Msk : 0U;
}

/*******************************************************************************************************************//**
 * Stops any transfer in progress and the linked DMA transfers.
 *
 * @param[in] p_ctrl  Pointer to the control block.
 **********************************************************************************************************************/
static void r_dai_w_stop_transfer (dai_w_instance_ctrl_t * const p_ctrl)
{
    /* Disable the clock. */
    APU->APU_PCM_CLK_REG_b.PCM_CLK_EN = 0U;

    /* Disable DAI. */
    p_ctrl->p_reg->DAI_ENABLE_REG = 0U;

#if DAI_W_CFG_DMA_ENABLE
    r_dai_w_disable_dma(p_ctrl);

    p_ctrl->dma_state_tx = DAI_W_DMA_STATE_2ND_BLOCK;
    p_ctrl->dma_state_rx = DAI_W_DMA_STATE_2ND_BLOCK;

    p_ctrl->dma_req_tx[DAI_W_DMA_STATE_1ST_BLOCK] = false;
    p_ctrl->dma_req_tx[DAI_W_DMA_STATE_2ND_BLOCK] = false;
#endif

#if DAI_W_CFG_SRC_ENABLE
    r_dai_w_disable_src(p_ctrl);
#endif

    p_ctrl->state     = I2S_STATE_STOPPED;
    p_ctrl->p_tx_data = NULL;
    p_ctrl->p_rx_data = NULL;
    p_ctrl->req_write = false;
    p_ctrl->req_read  = false;
}

/*******************************************************************************************************************//**
 * Common entry point for R_DAI_W_Write(), R_DAI_W_Read() and R_DAI_W_WriteRead().
 *
 * @param[in] p_ctrl  Pointer to the control block.
 * @param[in] p_src   Transmit buffer, NULL for receive only transfers.
 * @param[in] p_dest  Receive buffer, NULL for transmit only transfers.
 * @param[in] bytes   Number of bytes in each buffer.
 *
 * @retval FSP_SUCCESS            The transfer was started.
 * @retval FSP_ERR_INVALID_SIZE   bytes is not equal to dai_w_extended_cfg_t::transfer_length x the frame size
 *                                (dai_w_extended_cfg_t::channel_count x the sample size, which is 2 bytes for
 *                                I2S_PCM_WIDTH_16_BITS and 4 bytes for the other PCM widths).
 * @retval FSP_ERR_INVALID_MODE   The required DMA has not been instantiated.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::enable, @ref src_api_t::enable and @ref src_api_t::write.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_start_transfer (dai_w_instance_ctrl_t * const p_ctrl,
                                         void const * const            p_src,
                                         void * const                  p_dest,
                                         uint32_t const                bytes)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    fsp_err_t              err;

#if DAI_W_CFG_DMA_ENABLE
    uint32_t channel_count = p_extend->channel_count;
#endif

#if DAI_W_CFG_DMA_ENABLE

    /* If the DAI is stopped, clear the DMA buffers if necessary. */
    if (I2S_STATE_STOPPED == p_ctrl->state)
    {
        /* Clear the DMA buffers if the I2S is stopped. */
        if (DAI_W_SEL_REGISTER == p_extend->sel_tx)
        {
            r_dai_w_clear_dma_buffer(p_ctrl);
        }
    }
#endif

    if (NULL != p_src)
    {
#if DAI_W_CFG_SRC_ENABLE

        /* Verify that the SRC instance is properly configured if it is selected for transmission. */
        if (DAI_W_SEL_SRC == p_extend->sel_tx)
        {
            FSP_ERROR_RETURN(NULL != p_extend->p_src, FSP_ERR_INVALID_MODE);
        }
#endif

#if DAI_W_CFG_DMA_ENABLE

        /* Verify that the DMA TX instances are properly configured if the TX path is selected. */
        if (DAI_W_SEL_REGISTER == p_extend->sel_tx)
        {
            for (uint32_t channel = 0U; channel < channel_count; channel++)
            {
                FSP_ERROR_RETURN(NULL != p_extend->p_dma_tx[channel], FSP_ERR_INVALID_MODE);
            }
        }
#endif
    }

    if (NULL != p_dest)
    {
#if DAI_W_CFG_SRC_ENABLE

        /* Verify that the SRC instance is properly configured if it is selected for reception. */
        if (DAI_W_SEL_SRC == p_extend->sel_rx)
        {
            FSP_ERROR_RETURN(NULL != p_extend->p_src, FSP_ERR_INVALID_MODE);
        }
#endif

#if DAI_W_CFG_DMA_ENABLE

        /* Verify that the DMA RX instances are properly configured if the RX path is selected. */
        if (DAI_W_SEL_REGISTER == p_extend->sel_rx)
        {
            for (uint32_t channel = 0U; channel < channel_count; channel++)
            {
                FSP_ERROR_RETURN(NULL != p_extend->p_dma_rx[channel], FSP_ERR_INVALID_MODE);
            }
        }
#endif
    }

    if (NULL != p_src)
    {
        if (I2S_STATE_STOPPED == p_ctrl->state)
        {
            p_ctrl->p_tx_data = (void *) p_src;
        }
        else
        {
            /* Write data to the DAI interface immediately if it is not stopped. */
            err = r_dai_w_write_data(p_ctrl, p_src, bytes);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
        }

        p_ctrl->req_write = true;
    }

    /* Prepare the destination buffer for reception. */
    if (NULL != p_dest)
    {
        p_ctrl->req_read  = true;
        p_ctrl->p_rx_data = p_dest;
    }

    /* If the DAI interface is currently stopped, enable the DMA, SRC and DAI. */
    if (I2S_STATE_STOPPED == p_ctrl->state)
    {
        if (I2S_MODE_MASTER == p_ctrl->p_cfg->operating_mode)
        {
            APU->APU_PCM_CLK_REG_b.PCM_CLK_EN = 1U;
        }

#if DAI_W_CFG_DMA_ENABLE
        err = r_dai_w_enable_dma(p_ctrl);
        if (FSP_SUCCESS != err)
        {
            APU->APU_PCM_CLK_REG_b.PCM_CLK_EN = 0U;

            p_ctrl->p_tx_data = NULL;
            p_ctrl->p_rx_data = NULL;
            p_ctrl->req_write = false;
            p_ctrl->req_read  = false;
            FSP_RETURN(err);
        }
#endif

        p_ctrl->p_reg->DAI_ENABLE_REG = 1U;

#if DAI_W_CFG_SRC_ENABLE
        dai_w_request_state_t * p_request = p_ctrl->p_request;
        if (NULL != p_request)
        {
            *p_request->p_enable = DAI_W_REQUEST_STATUS_PENDING;
        }

        err = r_dai_w_enable_src(p_ctrl);
        if (FSP_SUCCESS != err)
        {
            if (NULL != p_request)
            {
                *p_request->p_enable = DAI_W_REQUEST_STATUS_INACTIVE;
            }

            p_ctrl->p_reg->DAI_ENABLE_REG = 0U;

 #if DAI_W_CFG_DMA_ENABLE
            r_dai_w_disable_dma(p_ctrl);
 #endif

            APU->APU_PCM_CLK_REG_b.PCM_CLK_EN = 0U;

            p_ctrl->p_tx_data = NULL;
            p_ctrl->p_rx_data = NULL;
            p_ctrl->req_write = false;
            p_ctrl->req_read  = false;

            FSP_RETURN(err);
        }

        if (NULL != p_request)
        {
            *p_request->p_enable = DAI_W_REQUEST_STATUS_ACTIVE;
        }
#endif

        p_ctrl->state = I2S_STATE_IN_USE;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Write data to the DAI interface.
 *
 * @param[in] p_ctrl  Pointer to the control block.
 * @param[in] p_src   Transmit buffer.
 * @param[in] bytes   Number of bytes in each buffer.
 *
 * @retval FSP_SUCCESS            The data was successfully written.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::write.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_write_data (dai_w_instance_ctrl_t * const p_ctrl,
                                     void const * const            p_src,
                                     uint32_t const                bytes)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

#if DAI_W_CFG_SRC_ENABLE

    /* Write data to the SRC if it is selected for transmission. */
    if ((DAI_W_SEL_SRC == p_extend->sel_tx) && (I2S_MUTE_OFF == p_ctrl->mute))
    {
        fsp_err_t err = r_dai_w_write_src(p_ctrl, p_src, bytes);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

#else
    FSP_PARAMETER_NOT_USED(bytes);
#endif

#if DAI_W_CFG_DMA_ENABLE
    uint32_t transfer_length = p_extend->transfer_length;
    uint32_t channel_count   = p_extend->channel_count;

    /* Prepare the DMA source buffer for transmission. The DMA TX buffers are not used when the transmit data is
     * taken from the SRC, so they are not required in that case. */
    if (DAI_W_SEL_REGISTER == p_extend->sel_tx)
    {
        uint32_t offset    = (DAI_W_DMA_STATE_1ST_BLOCK == p_ctrl->dma_state_tx) ? 0U : transfer_length;
        uint8_t  bit_shift = p_ctrl->bit_shift;

        for (uint32_t channel = 0U; channel < channel_count; channel++)
        {
            transfer_instance_t const * p_dma = p_extend->p_dma_tx[channel];

            uint32_t * p_src_dma = ((uint32_t *) (p_dma->p_cfg->p_info->p_src)) + offset;

            if (NULL != p_src_dma)
            {
                if (I2S_MUTE_OFF == p_ctrl->mute)
                {
                    if (I2S_PCM_WIDTH_16_BITS == p_ctrl->p_cfg->pcm_width)
                    {
                        uint16_t * p_src_api = ((uint16_t *) p_src) + channel;
                        for (uint32_t i = 0U; i < transfer_length; i++)
                        {
                            *p_src_dma++ = ((uint32_t) *p_src_api) << bit_shift;
                            p_src_api   += channel_count;
                        }
                    }
                    else
                    {
                        uint32_t * p_src_api = ((uint32_t *) p_src) + channel;
                        for (uint32_t i = 0U; i < transfer_length; i++)
                        {
                            *p_src_dma++ = *p_src_api << bit_shift;
                            p_src_api   += channel_count;
                        }
                    }
                }
                else
                {
                    memset(p_src_dma, 0U, transfer_length * sizeof(uint32_t));
                }
            }
        }
    }
    p_ctrl->dma_req_tx[p_ctrl->dma_state_tx] = true;
#endif

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Calls the user callback.
 *
 * @param[in] p_ctrl  Pointer to the control block.
 * @param[in] event   Event code to report.
 **********************************************************************************************************************/
static void r_dai_w_call_callback (dai_w_instance_ctrl_t * const p_ctrl, i2s_event_t event)
{
    i2s_callback_args_t args;

    /* Store callback arguments in memory provided by user if available. This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    i2s_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        /* Store on stack */
        p_args = &args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested interrupt. */
        args = *p_args;
    }

    p_args->event     = event;
    p_args->p_context = p_ctrl->p_context;

#if BSP_TZ_SECURE_BUILD

    /* p_callback can point to a secure function or a non-secure function. */
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* If p_callback is secure, then the project does not need to change security state. */
        p_ctrl->p_callback(p_args);
    }
    else
    {
        /* If p_callback is non-secure, then the project must change security state in order to call the callback. */
        dai_w_prv_ns_callback p_callback = (dai_w_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args);
    }

#else

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the
     * callback. */
    p_ctrl->p_callback(p_args);
#endif
    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

#if DAI_W_CFG_DMA_ENABLE

/*******************************************************************************************************************//**
 * Configure the given DMA instances for transmitting and receiving data.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 *
 * @retval FSP_SUCCESS  The given DMA instances were configured successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::open.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_dma_config (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* DMA instances. */
    const transfer_instance_t * p_dmas[DAI_W_MAX_AUDIO_CHANNELS * 2U] =
    {
        p_extend->p_dma_tx[0],
        p_extend->p_dma_tx[1],
        p_extend->p_dma_tx[2],
        p_extend->p_dma_tx[3],
        p_extend->p_dma_tx[4],
        p_extend->p_dma_tx[5],
        p_extend->p_dma_rx[0],
        p_extend->p_dma_rx[1],
        p_extend->p_dma_rx[2],
        p_extend->p_dma_rx[3],
        p_extend->p_dma_rx[4],
        p_extend->p_dma_rx[5],
    };

    /* DAI TX data register addresses. */
    void * p_tx_data_reg_addrs[DAI_W_MAX_AUDIO_CHANNELS] =
    {
        (void *) &(p_ctrl->p_reg->DAI_TX1_REG),
        (void *) &(p_ctrl->p_reg->DAI_TX2_REG),
        (void *) &(p_ctrl->p_reg->DAI_TX3_REG),
        (void *) &(p_ctrl->p_reg->DAI_TX4_REG),
        (void *) &(p_ctrl->p_reg->DAI_TX5_REG),
        (void *) &(p_ctrl->p_reg->DAI_TX6_REG)
    };

    /* DAI RX data register addresses. */
    void * p_rx_data_reg_addrs[DAI_W_MAX_AUDIO_CHANNELS] =
    {
        (void *) &(p_ctrl->p_reg->DAI_RX1_REG),
        (void *) &(p_ctrl->p_reg->DAI_RX2_REG),
        (void *) &(p_ctrl->p_reg->DAI_RX3_REG),
        (void *) &(p_ctrl->p_reg->DAI_RX4_REG),
        (void *) &(p_ctrl->p_reg->DAI_RX5_REG),
        (void *) &(p_ctrl->p_reg->DAI_RX6_REG)
    };

    /* Open all DMAs. */
    for (uint32_t i = 0U; i < DAI_W_MAX_AUDIO_CHANNELS * 2U; i++)
    {
        if (NULL != p_dmas[i])
        {
            /* Set destination/source register address. */
            if (i < DAI_W_MAX_AUDIO_CHANNELS)
            {
                /* TX DMAs: set p_dest. */
                p_dmas[i]->p_cfg->p_info->p_dest = p_tx_data_reg_addrs[i];
            }
            else
            {
                /* RX DMAs: set p_src. */
                p_dmas[i]->p_cfg->p_info->p_src = p_rx_data_reg_addrs[i - DAI_W_MAX_AUDIO_CHANNELS];
            }

            fsp_err_t err = p_dmas[i]->p_api->open(p_dmas[i]->p_ctrl, p_dmas[i]->p_cfg);
            if (FSP_SUCCESS != err)
            {
                /* Close already opened DMAs. */
                for (uint32_t j = 0U; j < i; j++)
                {
                    if (NULL != p_dmas[j])
                    {
                        (void) p_dmas[j]->p_api->close(p_dmas[j]->p_ctrl);
                    }
                }

                FSP_RETURN(err);
            }
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the given DMA instances for transmitting and receiving data.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 *
 * @retval FSP_SUCCESS  The given DMA instances were enabled successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::enable.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_enable_dma (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* DMA instances. */
    const transfer_instance_t * p_dmas[DAI_W_MAX_AUDIO_CHANNELS * 2U] =
    {
        p_extend->p_dma_tx[0],
        p_extend->p_dma_tx[1],
        p_extend->p_dma_tx[2],
        p_extend->p_dma_tx[3],
        p_extend->p_dma_tx[4],
        p_extend->p_dma_tx[5],
        p_extend->p_dma_rx[0],
        p_extend->p_dma_rx[1],
        p_extend->p_dma_rx[2],
        p_extend->p_dma_rx[3],
        p_extend->p_dma_rx[4],
        p_extend->p_dma_rx[5],
    };

    /* Enable all DMA instances. */
    for (uint32_t i = 0U; i < DAI_W_MAX_AUDIO_CHANNELS * 2U; i++)
    {
        if (NULL != p_dmas[i])
        {
            fsp_err_t err = p_dmas[i]->p_api->enable(p_dmas[i]->p_ctrl);
            if (FSP_SUCCESS != err)
            {
                /* Disable already enabled DMAs. */
                for (uint32_t j = 0U; j < i; j++)
                {
                    if (NULL != p_dmas[j])
                    {
                        (void) p_dmas[j]->p_api->disable(p_dmas[j]->p_ctrl);
                    }
                }

                FSP_RETURN(err);
            }
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable the given DMA instances for transmitting and receiving data.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 **********************************************************************************************************************/
static void r_dai_w_disable_dma (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Disable all DMA instances. */
    for (uint32_t i = 0U; i < DAI_W_MAX_AUDIO_CHANNELS; i++)
    {
        transfer_instance_t const * p_dma_tx = p_extend->p_dma_tx[i];
        if (NULL != p_dma_tx)
        {
            (void) p_dma_tx->p_api->disable(p_dma_tx->p_ctrl);
        }

        transfer_instance_t const * p_dma_rx = p_extend->p_dma_rx[i];
        if (NULL != p_dma_rx)
        {
            (void) p_dma_rx->p_api->disable(p_dma_rx->p_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * Clear the DMA buffers for transmitting data.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 **********************************************************************************************************************/
static void r_dai_w_clear_dma_buffer (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    uint32_t channel_count = p_extend->channel_count;
    uint32_t buf_size      = p_extend->transfer_length * sizeof(int32_t) * 2U;

    /* Clear all DMA buffers. */
    for (uint32_t i = 0U; i < channel_count; i++)
    {
        transfer_instance_t const * p_dma_tx = p_extend->p_dma_tx[i];

        if (NULL != p_dma_tx)
        {
            /* Clear TX buffer. */
            int32_t * p_src = (int32_t *) (p_dma_tx->p_cfg->p_info->p_src);
            memset(p_src, 0, buf_size);
        }
    }
}

/*******************************************************************************************************************//**
 * Close the given DMA instances for transmitting and receiving data.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 **********************************************************************************************************************/
static void r_dai_w_close_dma (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Close all DMA instances. */
    for (uint32_t i = 0U; i < (DAI_W_MAX_AUDIO_CHANNELS); i++)
    {
        if (NULL != p_extend->p_dma_tx[i])
        {
            (void) p_extend->p_dma_tx[i]->p_api->close(p_extend->p_dma_tx[i]->p_ctrl);
        }

        if (NULL != p_extend->p_dma_rx[i])
        {
            (void) p_extend->p_dma_rx[i]->p_api->close(p_extend->p_dma_rx[i]->p_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * Callback that must be called after a TX DMA transfer completes.
 *
 * @param[in] p_args  Pointer to transfer callback parameters.
 **********************************************************************************************************************/
void dai_w_tx_dmac_callback (transfer_callback_args_t * p_args)
{
    dai_w_dma_context_t const * p_dma_context = (dai_w_dma_context_t const *) p_args->p_context;
    dai_w_instance_ctrl_t     * p_ctrl        = p_dma_context->p_ctrl;

    p_ctrl->dma_state_tx = p_dma_context->dma_state;

    if ((I2S_STATE_IN_USE == p_ctrl->state) && (p_ctrl->req_write))
    {
        if (NULL == p_ctrl->p_tx_data)
        {
            bool dma_req_prev = p_ctrl->dma_req_tx[p_ctrl->dma_state_tx];

            p_ctrl->dma_req_tx[p_ctrl->dma_state_tx] = false;

            /* Call the Write API from this callback to write the next data. */
            r_dai_w_call_callback(p_ctrl, I2S_EVENT_TX_EMPTY);

            /* Clear any remaining buffer data when there is no write request to prevent old data from being transferred. */
            if ((true == dma_req_prev) && (false == p_ctrl->dma_req_tx[p_ctrl->dma_state_tx]))
            {
                dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

                uint32_t transfer_length = p_extend->transfer_length;
                uint32_t offset          = (DAI_W_DMA_STATE_1ST_BLOCK == p_ctrl->dma_state_tx) ? 0U : transfer_length;

                for (uint32_t channel = 0U; channel < p_extend->channel_count; channel++)
                {
                    transfer_instance_t const * p_dma = p_extend->p_dma_tx[channel];

                    if (NULL != p_dma)
                    {
                        int32_t * p_src_dma = (int32_t *) (p_dma->p_cfg->p_info->p_src);

                        memset(&p_src_dma[offset], 0, transfer_length * sizeof(int32_t));
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            /* Write the 1st data block using the provided TX buffer. */
            (void) r_dai_w_write_data(p_ctrl, p_ctrl->p_tx_data, p_ctrl->transfer_bytes);
            p_ctrl->p_tx_data = NULL;
        }
    }
}

/*******************************************************************************************************************//**
 * Callback that must be called after a RX DMA transfer completes.
 *
 * @param[in] p_args  Pointer to transfer callback parameters.
 **********************************************************************************************************************/
void dai_w_rx_dmac_callback (transfer_callback_args_t * p_args)
{
    dai_w_dma_context_t const * p_dma_context = (dai_w_dma_context_t const *) p_args->p_context;
    dai_w_instance_ctrl_t     * p_ctrl        = p_dma_context->p_ctrl;

    p_ctrl->dma_state_rx = p_dma_context->dma_state;

    if ((I2S_STATE_IN_USE == p_ctrl->state) && (p_ctrl->req_read))
    {
        /* Copy the received data to the buffer provided to the Read API. */
        if (NULL != p_ctrl->p_rx_data)
        {
            dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

            uint32_t transfer_length = p_extend->transfer_length;
            uint32_t channel_count   = p_extend->channel_count;
            uint32_t offset          = (DAI_W_DMA_STATE_1ST_BLOCK == p_ctrl->dma_state_rx) ? 0U : transfer_length;
            uint8_t  bit_shift       = p_ctrl->bit_shift;

            for (uint32_t channel = 0U; channel < channel_count; channel++)
            {
                transfer_instance_t const * p_dma = p_extend->p_dma_rx[channel];

                if (NULL != p_dma)
                {
                    int32_t * p_dest_dma = ((int32_t *) (p_dma->p_cfg->p_info->p_dest)) + offset;

                    if (I2S_PCM_WIDTH_16_BITS == p_ctrl->p_cfg->pcm_width)
                    {
                        int16_t * p_rx_data = ((int16_t *) p_ctrl->p_rx_data) + channel;
                        for (uint32_t i = 0U; i < transfer_length; i++)
                        {
                            *p_rx_data = (int16_t) (*p_dest_dma++ >> bit_shift);
                            p_rx_data += channel_count;
                        }
                    }
                    else
                    {
                        int32_t * p_rx_data = (int32_t *) p_ctrl->p_rx_data + channel;
                        for (uint32_t i = 0U; i < transfer_length; i++)
                        {
                            *p_rx_data = *p_dest_dma++ >> bit_shift;
                            p_rx_data += channel_count;
                        }
                    }
                }
                else
                {
                    break;
                }
            }

            p_ctrl->p_rx_data = NULL;
        }

        /* Call the Read API from this callback to read the next data. */
        r_dai_w_call_callback(p_ctrl, I2S_EVENT_RX_FULL);
    }
}

#endif

#if DAI_W_CFG_SRC_ENABLE

/*******************************************************************************************************************//**
 * Configure the given SRC instance.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 *
 * @retval FSP_SUCCESS  The given SRC instances were configured successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::open.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_src_config (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src    = (const src_instance_t *) p_extend->p_src;

    if (NULL != p_src)
    {
        dai_w_request_state_t * p_request = p_ctrl->p_request;
        if (NULL != p_request)
        {
            *p_request->p_open = DAI_W_REQUEST_STATUS_PENDING;
        }

        fsp_err_t err = p_src->p_api->open(p_src->p_ctrl, p_src->p_cfg);
        if (FSP_SUCCESS != err)
        {
            if (NULL != p_request)
            {
                *p_request->p_open = DAI_W_REQUEST_STATUS_INACTIVE;
            }

            FSP_RETURN(err);
        }

        if (NULL != p_request)
        {
            *p_request->p_open = DAI_W_REQUEST_STATUS_ACTIVE;
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Write data to the given SRC instance.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 * @param[in] p_src   Pointer to SRC instance data to write.
 * @param[in] bytes   Number of bytes to write to the SRC instance.
 *
 * @retval FSP_SUCCESS           The given SRC instance was written to successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::write.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_write_src (dai_w_instance_ctrl_t * const p_ctrl, void const * const p_src,
                                    uint32_t const bytes)
{
    dai_w_extended_cfg_t * p_extend       = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src_instance = (const src_instance_t *) p_extend->p_src;

    if (NULL != p_src_instance)
    {
        fsp_err_t err = p_src_instance->p_api->write(p_src_instance->p_ctrl, p_src, bytes);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the given SRC instance.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 *
 * @retval FSP_SUCCESS  The given SRC instance was enabled successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::enable.
 **********************************************************************************************************************/
static fsp_err_t r_dai_w_enable_src (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src    = (const src_instance_t *) p_extend->p_src;

    if (NULL != p_src)
    {
        fsp_err_t err = p_src->p_api->enable(p_src->p_ctrl);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable the given SRC instance.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 **********************************************************************************************************************/
static void r_dai_w_disable_src (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src    = (const src_instance_t *) p_extend->p_src;

    if (NULL != p_src)
    {
        dai_w_request_state_t * p_request = p_ctrl->p_request;
        if (NULL != p_request)
        {
            *p_request->p_enable = DAI_W_REQUEST_STATUS_RELEASE_PENDING;
        }

        (void) p_src->p_api->disable(p_src->p_ctrl);

        if (NULL != p_request)
        {
            *p_request->p_enable = DAI_W_REQUEST_STATUS_INACTIVE;
        }
    }
}

/*******************************************************************************************************************//**
 * Close the given SRC instance.
 *
 * @param[in] p_ctrl  Pointer to DAI instance control block.
 **********************************************************************************************************************/
static void r_dai_w_close_src (dai_w_instance_ctrl_t * const p_ctrl)
{
    dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src    = (const src_instance_t *) p_extend->p_src;

    if (NULL != p_src)
    {
        dai_w_request_state_t * p_request = p_ctrl->p_request;
        if (NULL != p_request)
        {
            *p_request->p_open = DAI_W_REQUEST_STATUS_RELEASE_PENDING;
        }

        (void) p_src->p_api->close(p_src->p_ctrl);

        if (NULL != p_request)
        {
            *p_request->p_open = DAI_W_REQUEST_STATUS_INACTIVE;
        }
    }
}

/*******************************************************************************************************************//**
 * Callback that must be called after an SRC transfer completes.
 *
 * @param[in] p_args  Pointer to SRC callback parameters.
 **********************************************************************************************************************/
void dai_w_src_callback (src_callback_args_t * p_args)
{
    dai_w_instance_ctrl_t * p_ctrl = (dai_w_instance_ctrl_t *) p_args->p_context;

    /* SRC data input/output processing. */
    if (SRC_EVENT_TRANSFER_REQUEST_IN == p_args->event)
    {
        if (NULL == p_ctrl->p_tx_data)
        {
            if ((I2S_STATE_IN_USE == p_ctrl->state) && (p_ctrl->req_write))
            {
                /* Call the Write API from this callback to write the next data. */
                r_dai_w_call_callback(p_ctrl, I2S_EVENT_TX_EMPTY);
            }
        }
        else
        {
            /* Write the 1st data block using the provided TX buffer. */
            (void) r_dai_w_write_data(p_ctrl, p_ctrl->p_tx_data, p_ctrl->transfer_bytes);
            p_ctrl->p_tx_data = NULL;
        }
    }
    else if (SRC_EVENT_TRANSFER_REQUEST_OUT == p_args->event)
    {
        if ((I2S_STATE_IN_USE == p_ctrl->state) && (p_ctrl->req_read))
        {
            if (NULL != p_ctrl->p_rx_data)
            {
                dai_w_extended_cfg_t * p_extend = (dai_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
                const src_instance_t * p_src    = (const src_instance_t *) p_extend->p_src;

                if (NULL != p_src)
                {
                    (void) p_src->p_api->read(p_src->p_ctrl, p_ctrl->p_rx_data, p_ctrl->transfer_bytes);
                    p_ctrl->p_rx_data = NULL;
                }
            }

            /* Call the Read API from this callback to read the next data. */
            r_dai_w_call_callback(p_ctrl, I2S_EVENT_RX_FULL);
        }
    }
    else
    {
        /* Do nothing for other SRC events. */
    }
}

#endif
