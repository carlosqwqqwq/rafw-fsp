/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_src_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* "SRCW" in ASCII, used to determine if the driver is open. */
#define SRC_W_PRV_OPEN                      (0x53524357U)

/* SRC data bit width. */
#define SRC_W_DATA_BIT_WIDTH                (32U)

/* Number of audio channels. */
#define SRC_W_NUM_AUDIO_CHANNELS            (2U)

/* Coefficient for calculating the sample rate setting (SRC_IN/OUT_FS_REG). */
#define SRC_W_SRC_CLK_FREQ_HZ               (32768ULL)
#define SRC_W_SAMPLE_RATE_NUM_COEF          (33554432ULL)
#define SRC_W_SAMPLE_RATE_DEN_COEF          (25ULL)
#define SRC_W_PDM_RATE_MULTIPLE_FACTOR      (64ULL)

/* PDM sample rate threshold for determining the IIR filter setting. */
#define SRC_W_PDM_RATE_THRESHOLD_LOW_HZ     (1500000U)
#define SRC_W_PDM_RATE_THRESHOLD_HIGH_HZ    (3000000U)

/* Timeout for enable completion. */
#define SRC_W_DELAY_MILLISECONDS            (1U)
#define SRC_W_TIMEOUT                       (30U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * src_w_prv_ns_callback)(src_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile src_w_prv_ns_callback)(src_callback_args_t * p_args);
#endif

/** Direction type. */
typedef enum e_src_w_direction
{
    SRC_W_DIRECTION_INPUT  = 0,
    SRC_W_DIRECTION_OUTPUT = 1,
} src_w_direction_t;

/** Sample type. */
typedef enum e_src_w_sample_type
{
    SRC_W_SAMPLE_TYPE_AUDIO = 0,
    SRC_W_SAMPLE_TYPE_PDM   = 1,
} src_w_sample_type_t;

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/

static void      r_src_w_hw_config(src_w_instance_ctrl_t * p_ctrl);
static fsp_err_t r_src_w_wait_until_enabled(src_w_instance_ctrl_t * p_ctrl);

static fsp_err_t r_src_w_enable_channel(src_w_instance_ctrl_t * p_ctrl);
static void      r_src_w_disable_channel(src_w_instance_ctrl_t * p_ctrl);
static uint32_t  r_src_w_calculate_sample_rate_setting(uint32_t rate_hz);
static uint32_t  r_src_w_calculate_sample_rate_freq(src_w_instance_ctrl_t * p_ctrl,
                                                    src_w_direction_t       direction);
static src_w_iir_filter_setting_t r_src_w_get_iir_filter_setting(uint32_t rate_hz, src_w_sample_type_t sample_type);

#if SRC_W_CFG_DMA_ENABLE
static fsp_err_t r_src_w_transfer_config(src_w_instance_ctrl_t * p_ctrl);
static fsp_err_t r_src_w_enable_transfer(src_w_instance_ctrl_t * p_ctrl);
static void      r_src_w_disable_transfer(src_w_instance_ctrl_t * p_ctrl);
static void      r_src_w_close_transfer(src_w_instance_ctrl_t * p_ctrl);
static void      r_src_w_clear_transfer_buffer(src_w_instance_ctrl_t * p_ctrl);
static void      r_src_w_call_callback(src_w_instance_ctrl_t * p_ctrl, src_event_t event);

#endif

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/

#if SRC_W_CFG_DMA_ENABLE
void src_w_in_dmac_callback(transfer_callback_args_t * p_args);
void src_w_out_dmac_callback(transfer_callback_args_t * p_args);

#endif

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** SRC implementation of SRC_W interface. */
const src_api_t g_src_on_src_w =
{
    .open        = R_SRC_W_Open,
    .write       = R_SRC_W_Write,
    .read        = R_SRC_W_Read,
    .enable      = R_SRC_W_Enable,
    .disable     = R_SRC_W_Disable,
    .infoGet     = R_SRC_W_InfoGet,
    .close       = R_SRC_W_Close,
    .callbackSet = R_SRC_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup SRC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Open the SRC channel. Implements @ref src_api_t::open.
 *
 * This function sets the configurations specified in src_cfg_t. It also opens transfer instances if they are provided.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Open
 *
 * @retval FSP_SUCCESS                     Channel initialized successfully.
 * @retval FSP_ERR_ASSERTION               The pointer to p_api_ctrl or p_cfg is null.
 * @retval FSP_ERR_ALREADY_OPEN            The control block has already been opened.
 * @retval FSP_ERR_IP_CHANNEL_NOT_PRESENT  Channel number is not available on this MCU.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Open (src_ctrl_t * const p_api_ctrl, src_cfg_t const * const p_cfg)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(BSP_FEATURE_SRC_MAX_CHANNEL > p_cfg->channel, FSP_ERR_IP_CHANNEL_NOT_PRESENT);
#endif

    src_w_extended_cfg_t const  * p_extend  = (src_w_extended_cfg_t const *) p_cfg->p_extend;
    src_w_request_state_t const * p_request = p_extend->p_request;

    FSP_CRITICAL_SECTION_DEFINE;

    /* If both DAI and PDM use the SRC, FSP_SUCCESS is also returned to the driver that calls Open later,
     * even if the SRC has already been opened. */
    p_ctrl->p_request = p_request;
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_ENTER;

        if (((SRC_W_REQUEST_STATUS_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_DAI]) ||
             (SRC_W_REQUEST_STATUS_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_PDM])) &&
            (SRC_W_PRV_OPEN == p_ctrl->open))
        {
            FSP_CRITICAL_SECTION_EXIT;

            return FSP_SUCCESS;
        }
    }

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    if (SRC_W_PRV_OPEN == p_ctrl->open)
    {
        if (NULL != p_request)
        {
            FSP_CRITICAL_SECTION_EXIT;
        }

        FSP_RETURN(FSP_ERR_ALREADY_OPEN);
    }
#endif

    p_ctrl->p_cfg             = p_cfg;
    p_ctrl->p_reg             = SRC_IF + (sizeof(SRC_IF_Type) * p_cfg->channel);
    p_ctrl->enabled           = false;
    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_callback_memory = NULL;
    p_ctrl->p_context         = p_cfg->p_context;

    p_ctrl->transfer_bytes_in = ((SRC_PCM_WIDTH_16_BITS == p_cfg->pcm_width_in) ? sizeof(int16_t) : sizeof(int32_t)) *
                                p_extend->transfer_length_in * SRC_W_NUM_AUDIO_CHANNELS;
    p_ctrl->transfer_bytes_out = ((SRC_PCM_WIDTH_16_BITS == p_cfg->pcm_width_out) ? sizeof(int16_t) : sizeof(int32_t)) *
                                 p_extend->transfer_length_out * SRC_W_NUM_AUDIO_CHANNELS;

#if SRC_W_CFG_DMA_ENABLE
    p_ctrl->state_in  = SRC_W_TRANSFER_2ND_BLOCK;
    p_ctrl->state_out = SRC_W_TRANSFER_2ND_BLOCK;

    p_ctrl->dma_req_in[SRC_W_TRANSFER_1ST_BLOCK] = false;
    p_ctrl->dma_req_in[SRC_W_TRANSFER_2ND_BLOCK] = false;

    /* Configure transfer. */
    fsp_err_t err = r_src_w_transfer_config(p_ctrl);
    if (FSP_SUCCESS != err)
    {
        if (NULL != p_request)
        {
            FSP_CRITICAL_SECTION_EXIT;
        }

        FSP_RETURN(err);
    }
#endif

    /* Configure hardware registers. */
    r_src_w_hw_config(p_ctrl);

    p_ctrl->open = SRC_W_PRV_OPEN;

    /* Exit critical section if it was entered earlier. */
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_EXIT;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Write data to the SRC_IN_REG of the SRC channel. Implements @ref src_api_t::write.
 *
 * @note The bytes argument must be equal to the configured src_w_extended_cfg_t::transfer_length_in x data byte width
 *       x 2 (L and R).
 * @note The write API cannot be used when the SRC is configured with DAI or PDM as its input source.
 * @note The expected type of p_src is (int16_t *) when src_cfg_t::pcm_width_in is configured as SRC_PCM_WIDTH_16_BITS;
 *       otherwise, (int32_t *) is expected.
 * @note To ensure continuity of the input samples, the write API must only be called from the
 *       SRC_EVENT_TRANSFER_REQUEST_IN event callback.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Write
 *
 * @retval FSP_SUCCESS           Data written successfully.
 * @retval FSP_ERR_ASSERTION     The pointer to p_ctrl was null.
 * @retval FSP_ERR_NOT_OPEN      The channel is not opened.
 * @retval FSP_ERR_INVALID_SIZE  The bytes value does not match the expected value.
 * @retval FSP_ERR_INVALID_MODE  Input DMA instances are not configured.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Write (src_ctrl_t * const p_api_ctrl, void const * const p_src, uint32_t const bytes)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_src);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if SRC_W_CFG_DMA_ENABLE

    /* Verify that the bytes is equal to the configured transfer length x data byte width x 2 (L and R). */
    FSP_ERROR_RETURN(p_ctrl->transfer_bytes_in == bytes, FSP_ERR_INVALID_SIZE);

    src_w_extended_cfg_t const * p_extend = (src_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    uint32_t transfer_length = p_extend->transfer_length_in;

    if ((NULL != p_ctrl->p_cfg->p_transfer_in1) && (NULL != p_ctrl->p_cfg->p_transfer_in2))
    {
        uint32_t   offset = (SRC_W_TRANSFER_1ST_BLOCK == p_ctrl->state_in) ? 0U : transfer_length;
        uint32_t   shift  = SRC_W_DATA_BIT_WIDTH - p_ctrl->p_cfg->pcm_width_in;
        uint32_t * p_in1  = ((uint32_t *) (p_ctrl->p_cfg->p_transfer_in1->p_cfg->p_info->p_src)) + offset;
        uint32_t * p_in2  = ((uint32_t *) (p_ctrl->p_cfg->p_transfer_in2->p_cfg->p_info->p_src)) + offset;
        uint32_t * p_inl  = (SRC_W_SEL_OUT_DAI == p_extend->sel_out) ? p_in1 : p_in2;
        uint32_t * p_inr  = (SRC_W_SEL_OUT_DAI == p_extend->sel_out) ? p_in2 : p_in1;

        /* Separate stereo data into left and right channel buffers with bit shifting
         * to accommodate the configured PCM width. */
        if (SRC_PCM_WIDTH_16_BITS == p_ctrl->p_cfg->pcm_width_in)
        {
            uint16_t * p_inlr = (uint16_t *) p_src;
            for (uint32_t i = 0U; i < transfer_length; i++)
            {
                *p_inl++ = ((uint32_t) (*p_inlr++)) << shift;
                *p_inr++ = ((uint32_t) (*p_inlr++)) << shift;
            }
        }
        else
        {
            uint32_t * p_inlr = (uint32_t *) p_src;
            for (uint32_t i = 0U; i < transfer_length; i++)
            {
                *p_inl++ = (*p_inlr++) << shift;
                *p_inr++ = (*p_inlr++) << shift;
            }
        }

        p_ctrl->dma_req_in[p_ctrl->state_in] = true;
    }
    else
    {
        FSP_RETURN(FSP_ERR_INVALID_MODE);
    }

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(bytes);
 #if !SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_src);
 #endif
    FSP_RETURN(FSP_ERR_INVALID_MODE);
#endif
}

/*******************************************************************************************************************//**
 * Read data from the SRC_OUT_REG of the SRC channel. Implements @ref src_api_t::read.
 *
 * @note The bytes argument must be equal to the configured src_w_extended_cfg_t::transfer_length_out x data byte width
 *       x 2 (L and R).
 * @note The read API cannot be used when the SRC is configured with DAI or PDM as its output source.
 * @note The expected type of p_dest is (int16_t *) when src_cfg_t::pcm_width_out is configured as
 *       SRC_PCM_WIDTH_16_BITS; otherwise, (int32_t *) is expected.
 * @note To ensure continuity of the output samples, the read API must only be called from the
 *       SRC_EVENT_TRANSFER_REQUEST_OUT event callback.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Read
 *
 * @retval FSP_SUCCESS           Data read successfully.
 * @retval FSP_ERR_ASSERTION     The pointer to p_ctrl was null.
 * @retval FSP_ERR_NOT_OPEN      The channel is not opened.
 * @retval FSP_ERR_INVALID_SIZE  The bytes value does not match the expected value.
 * @retval FSP_ERR_INVALID_MODE  Output DMA instances are not configured.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Read (src_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_dest);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if SRC_W_CFG_DMA_ENABLE

    /* Verify that the bytes is equal to the configured transfer length x data byte width x 2 (L and R). */
    FSP_ERROR_RETURN(p_ctrl->transfer_bytes_out == bytes, FSP_ERR_INVALID_SIZE);

    src_w_extended_cfg_t const * p_extend = (src_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    uint32_t transfer_length = p_extend->transfer_length_out;

    if ((NULL != p_ctrl->p_cfg->p_transfer_out1) && (NULL != p_ctrl->p_cfg->p_transfer_out2))
    {
        uint32_t  offset = (SRC_W_TRANSFER_1ST_BLOCK == p_ctrl->state_out) ? 0U : transfer_length;
        uint32_t  shift  = SRC_W_DATA_BIT_WIDTH - p_ctrl->p_cfg->pcm_width_out;
        int32_t * p_out1 = ((int32_t *) (p_ctrl->p_cfg->p_transfer_out1->p_cfg->p_info->p_dest)) + offset;
        int32_t * p_out2 = ((int32_t *) (p_ctrl->p_cfg->p_transfer_out2->p_cfg->p_info->p_dest)) + offset;
        int32_t * p_outl = (SRC_W_SEL_IN_DAI == p_extend->sel_in) ? p_out1 : p_out2;
        int32_t * p_outr = (SRC_W_SEL_IN_DAI == p_extend->sel_in) ? p_out2 : p_out1;

        /* Right-shift converted data to restore the original PCM width
         * and interleave left and right channels into stereo format. */
        if (SRC_PCM_WIDTH_16_BITS == p_ctrl->p_cfg->pcm_width_out)
        {
            int16_t * p_outlr = (int16_t *) p_dest;
            for (uint32_t i = 0U; i < transfer_length; i++)
            {
                *p_outlr++ = (int16_t) ((*p_outl++) >> shift);
                *p_outlr++ = (int16_t) ((*p_outr++) >> shift);
            }
        }
        else
        {
            int32_t * p_outlr = (int32_t *) p_dest;
            for (uint32_t i = 0U; i < transfer_length; i++)
            {
                *p_outlr++ = (*p_outl++) >> shift;
                *p_outlr++ = (*p_outr++) >> shift;
            }
        }
    }
    else
    {
        FSP_RETURN(FSP_ERR_INVALID_MODE);
    }

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(bytes);
 #if !SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_dest);
 #endif
    FSP_RETURN(FSP_ERR_INVALID_MODE);
#endif
}

/*******************************************************************************************************************//**
 * Enable SRC channel.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Enable
 *
 * @retval FSP_SUCCESS        Channel enabled successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl was null.
 * @retval FSP_ERR_NOT_OPEN   The channel is not opened.
 * @retval FSP_ERR_TIMEOUT    The SRC input or output did not become enabled within the timeout period.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Enable (src_ctrl_t * const p_api_ctrl)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    src_w_request_state_t const * p_request = p_ctrl->p_request;

    FSP_CRITICAL_SECTION_DEFINE;

    /* If either DAI or PDM is inactive, return success without enabling the channel. */
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_ENTER;

        if ((SRC_W_REQUEST_STATUS_INACTIVE == p_request->enable[SRC_W_REQUEST_SOURCE_DAI]) ||
            (SRC_W_REQUEST_STATUS_INACTIVE == p_request->enable[SRC_W_REQUEST_SOURCE_PDM]))
        {
            FSP_CRITICAL_SECTION_EXIT;

            return FSP_SUCCESS;
        }
    }

    fsp_err_t err = r_src_w_enable_channel(p_ctrl);

    /* Exit critical section if it was entered earlier. */
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_EXIT;
    }

    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable SRC channel.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Disable
 *
 * @retval FSP_SUCCESS        Channel disabled successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl was null.
 * @retval FSP_ERR_NOT_OPEN   The channel is not opened.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Disable (src_ctrl_t * const p_api_ctrl)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    r_src_w_disable_channel(p_ctrl);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provide information about SRC channel. Implements @ref src_api_t::infoGet.
 *
 * @note If PDM is selected as the source or destination, set sample_rate_in or sample_rate_out to the PDM clock
 *       frequency.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_InfoGet
 *
 * @retval FSP_SUCCESS        p_info updated with current instance information.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl or p_info was null.
 * @retval FSP_ERR_NOT_OPEN   The channel is not opened.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_InfoGet (src_ctrl_t * const p_api_ctrl, src_info_t * const p_info)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_info);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    uint32_t ctrl_reg = p_ctrl->p_reg->SRC_CTRL_REG;

    p_info->state_in        = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_IN_OK_Msk) ? SRC_STATUS_READY : SRC_STATUS_NOT_READY;
    p_info->state_out       = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_OUT_OK_Msk) ? SRC_STATUS_READY : SRC_STATUS_NOT_READY;
    p_info->overflow_in     = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_IN_OVFLOW_Msk) ? SRC_ERROR_OCCURRED : SRC_ERROR_NONE;
    p_info->overflow_out    = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_OUT_OVFLOW_Msk) ? SRC_ERROR_OCCURRED : SRC_ERROR_NONE;
    p_info->underflow_in    = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_IN_UNFLOW_Msk) ? SRC_ERROR_OCCURRED : SRC_ERROR_NONE;
    p_info->underflow_out   = (ctrl_reg & SRC_IF_SRC_CTRL_REG_SRC_OUT_UNFLOW_Msk) ? SRC_ERROR_OCCURRED : SRC_ERROR_NONE;
    p_info->sample_rate_in  = r_src_w_calculate_sample_rate_freq(p_ctrl, SRC_W_DIRECTION_INPUT);
    p_info->sample_rate_out = r_src_w_calculate_sample_rate_freq(p_ctrl, SRC_W_DIRECTION_OUTPUT);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Close SRC channel. Implements @ref src_api_t::close.
 *
 * This function closes SRC and closes the transfer drivers if they are used.
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_Close
 *
 * @retval FSP_SUCCESS        Channel closed successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl was null.
 * @retval FSP_ERR_NOT_OPEN   The channel is not opened.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_Close (src_ctrl_t * const p_api_ctrl)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    src_w_request_state_t const * p_request = p_ctrl->p_request;

    FSP_CRITICAL_SECTION_DEFINE;

    /* If either DAI or PDM is actively using the SRC, return success without closing the channel. */
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_ENTER;

        if (((SRC_W_REQUEST_STATUS_ACTIVE == p_request->open[SRC_W_REQUEST_SOURCE_DAI]) &&
             (SRC_W_REQUEST_STATUS_RELEASE_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_PDM])) ||
            ((SRC_W_REQUEST_STATUS_RELEASE_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_DAI]) &&
             (SRC_W_REQUEST_STATUS_ACTIVE == p_request->open[SRC_W_REQUEST_SOURCE_PDM])) ||
            ((SRC_W_REQUEST_STATUS_RELEASE_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_DAI]) &&
             (SRC_W_REQUEST_STATUS_RELEASE_PENDING == p_request->open[SRC_W_REQUEST_SOURCE_PDM])))
        {
            FSP_CRITICAL_SECTION_EXIT;

            return FSP_SUCCESS;
        }
    }

    r_src_w_disable_channel(p_ctrl);

#if SRC_W_CFG_DMA_ENABLE
    r_src_w_close_transfer(p_ctrl);
#endif

    /* Disable CLK_SRC. If SRC supports multiple channels, it must not affect the other channels. */
    APU->APU_SRC_DIV_REG_b.CLK_SRC_EN = 0U;

    p_ctrl->open = 0U;

    /* Exit critical section if it was entered earlier. */
    if (NULL != p_request)
    {
        FSP_CRITICAL_SECTION_EXIT;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Update the user callback and has option of providing memory for callback structure.
 * Implements src_api_t::callbackSet
 *
 * Example:
 * @snippet r_src_w_example.c R_SRC_W_CallbackSet
 *
 * @retval FSP_SUCCESS                 Callback updated successfully.
 * @retval FSP_ERR_ASSERTION           A required pointer is NULL.
 * @retval FSP_ERR_INVALID_POINTER     p_context is not in non-secure memory when p_callback is non-secure.
 * @retval FSP_ERR_NOT_OPEN            The channel is not opened.
 * @retval FSP_ERR_NO_CALLBACK_MEMORY  p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_CallbackSet (src_ctrl_t * const          p_api_ctrl,
                               void (                    * p_callback)(src_callback_args_t *),
                               void * const                p_context,
                               src_callback_args_t * const p_callback_memory)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if (!callback_is_secure && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    src_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(src_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Clear error state.
 *
 * @param[in] p_api_ctrl  Pointer to API control structure.
 * @param[in] error       Error type to clear.
 *
 * @retval FSP_SUCCESS        Error state cleared successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_api_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN   The channel is not opened.
 **********************************************************************************************************************/
fsp_err_t R_SRC_W_ErrorClear (src_ctrl_t * const p_api_ctrl, src_w_error_t error)
{
    src_w_instance_ctrl_t * p_ctrl = (src_w_instance_ctrl_t *) p_api_ctrl;

#if SRC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SRC_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    if (SRC_W_ERROR_IN == error)
    {
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_FLOWCLR = 1U;
    }
    else if (SRC_W_ERROR_OUT == error)
    {
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_FLOWCLR = 1U;
    }
    else
    {
        /* Do nothing. */
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end defgroup SRC_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Hardware configuration for settings given by the configuration structure.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 **********************************************************************************************************************/
static void r_src_w_hw_config (src_w_instance_ctrl_t * p_ctrl)
{
    src_w_extended_cfg_t * p_extend = (src_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Enable CLK_SRC. */
    APU->APU_SRC_DIV_REG_b.CLK_SRC_EN = 1U;

    /* Input source. */
    p_ctrl->p_reg->SRC_IN_MUX_REG = p_extend->sel_in;

    /* Sync source. */
    p_ctrl->p_reg->SRC_SYNC_SRCIN_SEL_REG  = (SRC_W_SEL_IN_DAI == p_extend->sel_in) ? 2U : 0U;
    p_ctrl->p_reg->SRC_SYNC_SRCOUT_SEL_REG = (SRC_W_SEL_OUT_DAI == p_extend->sel_out) ? 2U : 1U;

    /* Sample rate. */
    p_ctrl->p_reg->SRC_IN_FS_REG_b.SRC_IN_FS =
        (SRC_W_MODE_MANUAL == p_extend->mode_in) ?
        r_src_w_calculate_sample_rate_setting(p_ctrl->p_cfg->sample_rate_in) &
        SRC_IF_SRC_IN_FS_REG_SRC_IN_FS_Msk : 0U;
    p_ctrl->p_reg->SRC_OUT_FS_REG_b.SRC_OUT_FS =
        (SRC_W_MODE_MANUAL == p_extend->mode_out) ?
        r_src_w_calculate_sample_rate_setting(p_ctrl->p_cfg->sample_rate_out) &
        SRC_IF_SRC_OUT_FS_REG_SRC_OUT_FS_Msk : 0U;

    /* SRC control reg. */
    src_w_pdm_clock_mode_t pdm_clock_mode_in;
    if ((SRC_W_SEL_IN_PDM == p_extend->sel_in) && (SRC_W_SEL_OUT_DAI == p_extend->sel_out))
    {
        pdm_clock_mode_in = (SRC_W_PDM_CLOCK_NORMAL == p_extend->pdm_clock_mode_in) ?
                            SRC_W_PDM_CLOCK_INVERT : SRC_W_PDM_CLOCK_NORMAL;
    }
    else
    {
        pdm_clock_mode_in = p_extend->pdm_clock_mode_in;
    }

    src_w_pdm_clock_mode_t pdm_clock_mode_out;
    if (((SRC_W_SEL_IN_DAI == p_extend->sel_in) &&
         ((SRC_W_SEL_OUT_PDM_RIGHT == p_extend->sel_out) ||
          (SRC_W_SEL_OUT_PDM_LEFT == p_extend->sel_out) ||
          (SRC_W_SEL_OUT_PDM_LEFT_RIGHT == p_extend->sel_out))))
    {
        pdm_clock_mode_out = (SRC_W_PDM_CLOCK_NORMAL == p_extend->pdm_clock_mode_out) ?
                             SRC_W_PDM_CLOCK_INVERT : SRC_W_PDM_CLOCK_NORMAL;
    }
    else
    {
        pdm_clock_mode_out = p_extend->pdm_clock_mode_out;
    }

    src_w_iir_filter_setting_t iir_in = (SRC_W_MODE_MANUAL == p_extend->mode_in) ?
                                        r_src_w_get_iir_filter_setting(p_ctrl->p_cfg->sample_rate_in,
                                                                       SRC_W_SAMPLE_TYPE_AUDIO) :
                                        SRC_W_IIR_FILTER_SETTING_48000_HZ;
    src_w_iir_filter_setting_t iir_out = (SRC_W_MODE_MANUAL == p_extend->mode_out) ?
                                         r_src_w_get_iir_filter_setting(p_ctrl->p_cfg->sample_rate_out,
                                                                        SRC_W_SAMPLE_TYPE_AUDIO) :
                                         SRC_W_IIR_FILTER_SETTING_48000_HZ;
    uint32_t pdm_mode = (SRC_W_SEL_OUT_DAI == p_extend->sel_out) ? 0U : p_extend->sel_out;
    p_ctrl->p_reg->SRC_CTRL_REG = ((uint32_t) p_extend->mode_in << SRC_IF_SRC_CTRL_REG_SRC_IN_AMODE_Pos) |
                                  ((uint32_t) p_extend->bypass_filter << SRC_IF_SRC_CTRL_REG_SRC_IN_CAL_BYPASS_Pos) |
                                  ((uint32_t) pdm_clock_mode_in << SRC_IF_SRC_CTRL_REG_SRC_PDM_IN_INV_Pos) |
                                  ((uint32_t) iir_in << SRC_IF_SRC_CTRL_REG_SRC_IN_DS_Pos) |
                                  ((uint32_t) p_extend->dithering << SRC_IF_SRC_CTRL_REG_SRC_DITHER_DISABLE_Pos) |
                                  ((uint32_t) p_extend->pcm_gain << SRC_IF_SRC_CTRL_REG_SRC_PCM_GAIN_Pos) |
                                  (0U << SRC_IF_SRC_CTRL_REG_SRC_FIFO_IN1_ENABLE_Pos) |
                                  (0U << SRC_IF_SRC_CTRL_REG_SRC_FIFO_IN2_ENABLE_Pos) |
                                  ((uint32_t) pdm_clock_mode_out << SRC_IF_SRC_CTRL_REG_SRC_PDM_OUT_INV_Pos) |
                                  ((uint32_t) p_extend->mode_out << SRC_IF_SRC_CTRL_REG_SRC_OUT_AMODE_Pos) |
                                  ((uint32_t) p_extend->bypass_filter << SRC_IF_SRC_CTRL_REG_SRC_OUT_CAL_BYPASS_Pos) |
                                  ((uint32_t) p_extend->coeff_set << SRC_IF_SRC_CTRL_REG_SRC_OUT_SET_Pos) |
                                  ((uint32_t) iir_out << SRC_IF_SRC_CTRL_REG_SRC_OUT_US_Pos) |
                                  (0U << SRC_IF_SRC_CTRL_REG_SRC_FIFO_OUT1_ENABLE_Pos) |
                                  (0U << SRC_IF_SRC_CTRL_REG_SRC_FIFO_OUT2_ENABLE_Pos) |
                                  ((uint32_t) pdm_mode << SRC_IF_SRC_CTRL_REG_SRC_PDM_MODE_Pos) |
                                  ((uint32_t) p_extend->coeff_set << SRC_IF_SRC_CTRL_REG_SRC_IN_COEF_SET_Pos);
}

/*******************************************************************************************************************//**
 * Wait until SRC input and output become enabled.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 *
 * @retval FSP_SUCCESS      SRC input and output became enabled.
 * @retval FSP_ERR_TIMEOUT  The SRC input or output did not become enabled within the timeout period.
 **********************************************************************************************************************/
static fsp_err_t r_src_w_wait_until_enabled (src_w_instance_ctrl_t * p_ctrl)
{
    uint32_t timeout = 0U;

    while ((0U == p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_OK) || (0U == p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_OK))
    {
        FSP_ERROR_RETURN((timeout++ < SRC_W_TIMEOUT), FSP_ERR_TIMEOUT);
        R_BSP_SoftwareDelay(SRC_W_DELAY_MILLISECONDS, BSP_DELAY_UNITS_MILLISECONDS);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable SRC channel.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 *
 * @retval FSP_SUCCESS      The given transfer instances were configured successfully.
 * @retval FSP_ERR_TIMEOUT  The SRC input or output did not become enabled within the timeout period.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::enable.
 **********************************************************************************************************************/
static fsp_err_t r_src_w_enable_channel (src_w_instance_ctrl_t * p_ctrl)
{
    p_ctrl->enabled = false;

    fsp_err_t err;

#if SRC_W_CFG_DMA_ENABLE

    /* Enable Transfer. */
    err = r_src_w_enable_transfer(p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Clear the transfer buffer before enabling the SRC. */
    r_src_w_clear_transfer_buffer(p_ctrl);
#endif

    src_w_extended_cfg_t * p_extend = (src_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;

    /* Enable SRC. */
    p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 1U;

    /* Wait until the SRC input and output are enabled. */
    err = r_src_w_wait_until_enabled(p_ctrl);
    if (FSP_SUCCESS != err)
    {
        /* If the input or output is connected to DAI, attempt to reset the IIR filter settings and re-enable SRC. */
        if ((SRC_W_SEL_IN_DAI == p_extend->sel_in) || (SRC_W_SEL_OUT_DAI == p_extend->sel_out))
        {
            /* Disable SRC. */
            p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 0U;

            if (SRC_W_SEL_IN_DAI == p_extend->sel_in)
            {
                p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_DS = SRC_W_IIR_FILTER_SETTING_192000_HZ;
            }

            if (SRC_W_SEL_OUT_DAI == p_extend->sel_out)
            {
                p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_US = SRC_W_IIR_FILTER_SETTING_192000_HZ;
            }

            /* Enable SRC. */
            p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 1U;

            /* Wait until the SRC input and output are enabled. */
            err = r_src_w_wait_until_enabled(p_ctrl);
        }

        if (FSP_SUCCESS != err)
        {
            r_src_w_disable_channel(p_ctrl);
            FSP_RETURN(err);
        }
    }

    /* When PDM is selected as the source or destination, update the IIR filter settings according to the PDM sample
     * rate. The PDM sample rate is determined after SRC_IN_OK/SRC_OUT_OK becomes 1 after enabling SRC. */
    src_w_iir_filter_setting_t iir_in  = (src_w_iir_filter_setting_t) p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_DS;
    src_w_iir_filter_setting_t iir_out = (src_w_iir_filter_setting_t) p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_US;

    /* Get the appropriate IIR filter settings when the input conversion mode is set to automatic. */
    if (SRC_W_SEL_IN_REG != p_extend->sel_in)
    {
        uint32_t rate_hz = r_src_w_calculate_sample_rate_freq(p_ctrl, SRC_W_DIRECTION_INPUT);
        if (SRC_W_SEL_IN_DAI == p_extend->sel_in)
        {
            iir_in = r_src_w_get_iir_filter_setting(rate_hz, SRC_W_SAMPLE_TYPE_AUDIO);
        }
        else
        {
            iir_in = r_src_w_get_iir_filter_setting(rate_hz, SRC_W_SAMPLE_TYPE_PDM);
        }
    }

    /* Get the appropriate IIR filter settings when the output conversion mode is set to automatic. */
    if (SRC_W_SEL_OUT_REG != p_extend->sel_out)
    {
        uint32_t rate_hz = r_src_w_calculate_sample_rate_freq(p_ctrl, SRC_W_DIRECTION_OUTPUT);
        if (SRC_W_SEL_OUT_DAI == p_extend->sel_out)
        {
            iir_out = r_src_w_get_iir_filter_setting(rate_hz, SRC_W_SAMPLE_TYPE_AUDIO);
        }
        else
        {
            iir_out = r_src_w_get_iir_filter_setting(rate_hz, SRC_W_SAMPLE_TYPE_PDM);
        }
    }

    /* Update IIR filter settings if they have changed. */
    if ((iir_in != p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_DS) || (iir_out != p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_US))
    {
        /* Disable SRC. */
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 0U;

        /* Update IIR settings. */
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_DS  = iir_in;
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_US = iir_out;

        /* Enable SRC. */
        p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 1U;

        /* Wait until the SRC input and output are enabled. */
        err = r_src_w_wait_until_enabled(p_ctrl);
        if (FSP_SUCCESS != err)
        {
            r_src_w_disable_channel(p_ctrl);
            FSP_RETURN(err);
        }
    }

    p_ctrl->enabled = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable SRC channel.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 **********************************************************************************************************************/
static void r_src_w_disable_channel (src_w_instance_ctrl_t * p_ctrl)
{
    p_ctrl->enabled = false;

#if SRC_W_CFG_DMA_ENABLE

    /* Disable transfers. */
    r_src_w_disable_transfer(p_ctrl);

    /* Clear transfer state. */
    p_ctrl->state_in  = SRC_W_TRANSFER_2ND_BLOCK;
    p_ctrl->state_out = SRC_W_TRANSFER_2ND_BLOCK;

    p_ctrl->dma_req_in[SRC_W_TRANSFER_1ST_BLOCK] = false;
    p_ctrl->dma_req_in[SRC_W_TRANSFER_2ND_BLOCK] = false;
#endif

    /* Disable SRC. */
    p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_EN = 0U;
}

/*******************************************************************************************************************//**
 * Calculate the sample rate register setting for manual mode from frequency.
 * The sample rate register value is determined by the following equation:
 *     rate_reg = rate_hz * 4096 * 32768 / (100 * SRC_CLK)
 *
 * @param[in] rate_hz  Sample rate [Hz].
 **********************************************************************************************************************/
static uint32_t r_src_w_calculate_sample_rate_setting (uint32_t rate_hz)
{
    if (rate_hz > SRC_SAMPLE_RATE_48000_HZ)
    {
        rate_hz = SRC_SAMPLE_RATE_48000_HZ;
    }

    return (uint32_t) ((SRC_W_SAMPLE_RATE_NUM_COEF * rate_hz) / (SRC_W_SAMPLE_RATE_DEN_COEF * SRC_W_SRC_CLK_FREQ_HZ));
}

/*******************************************************************************************************************//**
 * Calculate the sample rate frequency from register setting.
 *
 * @param[in] p_ctrl     Pointer to SRC instance control block.
 * @param[in] direction  Direction type (input or output).
 **********************************************************************************************************************/
static uint32_t r_src_w_calculate_sample_rate_freq (src_w_instance_ctrl_t * p_ctrl, src_w_direction_t direction)
{
    uint64_t multiplier;
    uint64_t rate_reg;

    if (SRC_W_DIRECTION_INPUT == direction)
    {
        multiplier = p_ctrl->p_reg->SRC_IN_MUX_REG_b.PDM_MUX_IN ?
                     SRC_W_PDM_RATE_MULTIPLE_FACTOR : (uint64_t) p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_IN_DS + 1ULL;
        rate_reg = (uint64_t) p_ctrl->p_reg->SRC_IN_FS_REG_b.SRC_IN_FS;
    }
    else
    {
        multiplier = (0U != p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_PDM_MODE) ?
                     SRC_W_PDM_RATE_MULTIPLE_FACTOR : (uint64_t) p_ctrl->p_reg->SRC_CTRL_REG_b.SRC_OUT_US + 1ULL;
        rate_reg = (uint64_t) p_ctrl->p_reg->SRC_OUT_FS_REG_b.SRC_OUT_FS;
    }

    return (uint32_t) ((SRC_W_SAMPLE_RATE_DEN_COEF * SRC_W_SRC_CLK_FREQ_HZ * rate_reg * multiplier) /
                       SRC_W_SAMPLE_RATE_NUM_COEF);
}

/*******************************************************************************************************************//**
 * Get the IIR filter setting based on the sample rate.
 *
 * @param[in] rate_hz      Sample rate [Hz].
 * @param[in] sample_type  Sample type (audio or PDM).
 **********************************************************************************************************************/
static src_w_iir_filter_setting_t r_src_w_get_iir_filter_setting (uint32_t rate_hz, src_w_sample_type_t sample_type)
{
    if (SRC_W_SAMPLE_TYPE_AUDIO == sample_type)
    {
        if (rate_hz <= SRC_SAMPLE_RATE_48000_HZ)
        {
            return SRC_W_IIR_FILTER_SETTING_48000_HZ;
        }
        else if (rate_hz <= SRC_SAMPLE_RATE_96000_HZ)
        {
            return SRC_W_IIR_FILTER_SETTING_96000_HZ;
        }
        else
        {
            return SRC_W_IIR_FILTER_SETTING_192000_HZ;
        }
    }
    else
    {
        if (rate_hz <= SRC_W_PDM_RATE_THRESHOLD_LOW_HZ)
        {
            return SRC_W_IIR_FILTER_SETTING_48000_HZ;
        }
        else if (rate_hz <= SRC_W_PDM_RATE_THRESHOLD_HIGH_HZ)
        {
            return SRC_W_IIR_FILTER_SETTING_96000_HZ;
        }
        else
        {
            return SRC_W_IIR_FILTER_SETTING_192000_HZ;
        }
    }
}

#if SRC_W_CFG_DMA_ENABLE

/*******************************************************************************************************************//**
 * Configure the given transfer instances for receiving and transmitting data without CPU intervention.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 *
 * @retval FSP_SUCCESS  The given transfer instances were configured successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::open.
 **********************************************************************************************************************/
static fsp_err_t r_src_w_transfer_config (src_w_instance_ctrl_t * p_ctrl)
{
    /* Transfer instances and their register addresses */
    const transfer_instance_t * p_transfers[4] =
    {
        p_ctrl->p_cfg->p_transfer_in1,
        p_ctrl->p_cfg->p_transfer_in2,
        p_ctrl->p_cfg->p_transfer_out1,
        p_ctrl->p_cfg->p_transfer_out2
    };

    void * p_reg_addrs[4] =
    {
        (void *) &(p_ctrl->p_reg->SRC_IN1_REG),
        (void *) &(p_ctrl->p_reg->SRC_IN2_REG),
        (void *) &(p_ctrl->p_reg->SRC_OUT1_REG),
        (void *) &(p_ctrl->p_reg->SRC_OUT2_REG)
    };

    /* Open all DMAs */
    for (uint32_t i = 0U; i < 4U; i++)
    {
        if (NULL != p_transfers[i])
        {
            /* Set destination/source register address */
            if (i < 2U)
            {
                /* Input transfers: set p_dest */
                p_transfers[i]->p_cfg->p_info->p_dest = p_reg_addrs[i];
            }
            else
            {
                /* Output transfers: set p_src */
                p_transfers[i]->p_cfg->p_info->p_src = p_reg_addrs[i];
            }

            fsp_err_t err = p_transfers[i]->p_api->open(p_transfers[i]->p_ctrl, p_transfers[i]->p_cfg);
            if (FSP_SUCCESS != err)
            {
                /* Close already opened transfers on error */
                for (uint32_t j = 0U; j < i; j++)
                {
                    if (NULL != p_transfers[j])
                    {
                        (void) p_transfers[j]->p_api->close(p_transfers[j]->p_ctrl);
                    }
                }

                FSP_RETURN(err);
            }
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable transfers.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 *
 * @retval FSP_SUCCESS  Transfers were enabled successfully.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref transfer_api_t::enable.
 **********************************************************************************************************************/
static fsp_err_t r_src_w_enable_transfer (src_w_instance_ctrl_t * p_ctrl)
{
    /* Enable DMA before enabling the SRC to ensure that the DMA samples for the left and right channels remain
     * synchronized. */
    const transfer_instance_t * p_transfers[4] =
    {
        p_ctrl->p_cfg->p_transfer_in1,
        p_ctrl->p_cfg->p_transfer_in2,
        p_ctrl->p_cfg->p_transfer_out1,
        p_ctrl->p_cfg->p_transfer_out2
    };

    for (uint32_t i = 0U; i < 4U; i++)
    {
        if (NULL != p_transfers[i])
        {
            fsp_err_t err = p_transfers[i]->p_api->enable(p_transfers[i]->p_ctrl);
            if (FSP_SUCCESS != err)
            {
                /* Disable previously enabled transfers on error */
                for (uint32_t j = 0U; j < i; j++)
                {
                    if (NULL != p_transfers[j])
                    {
                        (void) p_transfers[j]->p_api->disable(p_transfers[j]->p_ctrl);
                    }
                }

                FSP_RETURN(err);
            }
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable transfers.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 **********************************************************************************************************************/
static void r_src_w_disable_transfer (src_w_instance_ctrl_t * p_ctrl)
{
    /* Disable DMA. */
    const transfer_instance_t * p_transfers[4] =
    {
        p_ctrl->p_cfg->p_transfer_in1,
        p_ctrl->p_cfg->p_transfer_in2,
        p_ctrl->p_cfg->p_transfer_out1,
        p_ctrl->p_cfg->p_transfer_out2
    };

    for (uint32_t i = 0U; i < 4U; i++)
    {
        if (NULL != p_transfers[i])
        {
            (void) p_transfers[i]->p_api->disable(p_transfers[i]->p_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * Close transfers.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 **********************************************************************************************************************/
static void r_src_w_close_transfer (src_w_instance_ctrl_t * p_ctrl)
{
    /* Close DMAs. */
    const transfer_instance_t * p_transfers[4] =
    {
        p_ctrl->p_cfg->p_transfer_in1,
        p_ctrl->p_cfg->p_transfer_in2,
        p_ctrl->p_cfg->p_transfer_out1,
        p_ctrl->p_cfg->p_transfer_out2
    };

    for (uint32_t i = 0U; i < 4U; i++)
    {
        if (NULL != p_transfers[i])
        {
            (void) p_transfers[i]->p_api->close(p_transfers[i]->p_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * Clear transfer buffers.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 **********************************************************************************************************************/
static void r_src_w_clear_transfer_buffer (src_w_instance_ctrl_t * p_ctrl)
{
    /* Clear transfer buffers. */
    const transfer_instance_t * p_transfers[4] =
    {
        p_ctrl->p_cfg->p_transfer_in1,
        p_ctrl->p_cfg->p_transfer_in2,
        p_ctrl->p_cfg->p_transfer_out1,
        p_ctrl->p_cfg->p_transfer_out2
    };

    for (uint32_t i = 0U; i < 4U; i++)
    {
        if (NULL != p_transfers[i])
        {
            /* Clear buffer. Read the volatile transfer fields one at a time to keep the access order defined. */
            transfer_info_t * p_info = p_transfers[i]->p_cfg->p_info;
            uint32_t          length = p_info->length;
            uint32_t          bytes  = length << p_info->transfer_settings_word_b.size;
            if (i < 2U)
            {
                memset((void *) p_info->p_src, 0, bytes);
            }
            else
            {
                memset((void *) p_info->p_dest, 0, bytes);
            }
        }
    }
}

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in] p_ctrl  Pointer to SRC instance control block.
 * @param[in] event   Event code.
 **********************************************************************************************************************/
static void r_src_w_call_callback (src_w_instance_ctrl_t * p_ctrl, src_event_t event)
{
    src_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    src_callback_args_t * p_args = p_ctrl->p_callback_memory;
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

    p_args->channel   = p_ctrl->p_cfg->channel;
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
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
        src_w_prv_ns_callback p_callback = (src_w_prv_ns_callback) (p_ctrl->p_callback);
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

/*******************************************************************************************************************//**
 * Callback that must be called after an input DMAC transfer completes.
 *
 * @param[in] p_args  Pointer to transfer callback parameters.
 **********************************************************************************************************************/
void src_w_in_dmac_callback (transfer_callback_args_t * p_args)
{
    src_w_dma_context_t const * p_dma_context = (src_w_dma_context_t const *) p_args->p_context;
    src_w_instance_ctrl_t     * p_ctrl        = p_dma_context->p_ctrl;

    p_ctrl->state_in = p_dma_context->dma_state;

    bool dma_req_prev = p_ctrl->dma_req_in[p_ctrl->state_in];

    p_ctrl->dma_req_in[p_ctrl->state_in] = false;

    if (p_ctrl->enabled)
    {
        r_src_w_call_callback(p_ctrl, SRC_EVENT_TRANSFER_REQUEST_IN);
    }

    /* Clear any remaining buffer data when there is no write request to prevent old data from being transferred. */
    if ((true == dma_req_prev) && (false == p_ctrl->dma_req_in[p_ctrl->state_in]))
    {
        uint32_t  transfer_length = ((src_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->transfer_length_in;
        uint32_t  offset          = (SRC_W_TRANSFER_1ST_BLOCK == p_ctrl->state_in) ? 0U : transfer_length;
        int32_t * p_in1           = (int32_t *) (p_ctrl->p_cfg->p_transfer_in1->p_cfg->p_info->p_src);
        int32_t * p_in2           = (int32_t *) (p_ctrl->p_cfg->p_transfer_in2->p_cfg->p_info->p_src);

        memset(&p_in1[offset], 0, transfer_length * sizeof(int32_t));
        memset(&p_in2[offset], 0, transfer_length * sizeof(int32_t));
    }
}

/*******************************************************************************************************************//**
 * Callback that must be called after an output DMAC transfer completes.
 *
 * @param[in] p_args  Pointer to transfer callback parameters.
 **********************************************************************************************************************/
void src_w_out_dmac_callback (transfer_callback_args_t * p_args)
{
    src_w_dma_context_t const * p_dma_context = (src_w_dma_context_t const *) p_args->p_context;
    src_w_instance_ctrl_t     * p_ctrl        = p_dma_context->p_ctrl;

    p_ctrl->state_out = p_dma_context->dma_state;

    if (p_ctrl->enabled)
    {
        r_src_w_call_callback(p_ctrl, SRC_EVENT_TRANSFER_REQUEST_OUT);
    }
}

#endif
