/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pdm_w.h"
#include "r_pdm_w_cfg.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* "PDMW" in ASCII, used to determine if the driver is open. */
#define PDM_W_PRV_OPEN             (0x50444D57UL)

/* Left and right audio channels. */
#define PDM_W_NUM_AUDIO_CHANNEL    (2U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * pdm_w_prv_ns_callback)(pdm_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile pdm_w_prv_ns_callback)(pdm_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/

static void r_pdm_w_call_callback(pdm_w_instance_ctrl_t * p_ctrl, pdm_event_t event);

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/

void pdm_w_src_callback(src_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** PDM implementation of the PDM interface. */
const pdm_api_t g_pdm_on_pdm_w =
{
    .open                  = R_PDM_W_Open,
    .start                 = R_PDM_W_Start,
    .stop                  = R_PDM_W_Stop,
    .soundDetectionEnable  = R_PDM_W_SoundDetectionEnable,
    .soundDetectionDisable = R_PDM_W_SoundDetectionDisable,
    .read                  = R_PDM_W_Read,
    .statusGet             = R_PDM_W_StatusGet,
    .close                 = R_PDM_W_Close,
    .callbackSet           = R_PDM_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup PDM_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Opens the PDM driver channel. Implements @ref pdm_api_t::open.
 *
 * This function sets the configurations specified in pdm_cfg_t. It also opens SRC instances.
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_Open
 *
 * @retval FSP_SUCCESS           Initialized successfully.
 * @retval FSP_ERR_ASSERTION     A required pointer is NULL.
 * @retval FSP_ERR_ALREADY_OPEN  The control block has already been opened.
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::open.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_Open (pdm_ctrl_t * const p_api_ctrl, pdm_cfg_t const * const p_cfg)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    pdm_w_extended_cfg_t * p_extend       = (pdm_w_extended_cfg_t *) p_cfg->p_extend;
    const src_instance_t * p_src_instance = (const src_instance_t *) p_extend->p_src_instance;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_src_instance);
#endif

    p_ctrl->p_cfg                      = p_cfg;
    p_ctrl->p_callback                 = p_cfg->p_callback;
    p_ctrl->p_callback_memory          = NULL;
    p_ctrl->p_context                  = p_cfg->p_context;
    p_ctrl->p_buffer                   = NULL;
    p_ctrl->p_buffer_current           = NULL;
    p_ctrl->p_buffer_end               = NULL;
    p_ctrl->number_of_data_to_callback = 0U;
    p_ctrl->data_count                 = 0U;
    p_ctrl->transfer_bytes             = 0U;
    p_ctrl->started                    = false;

    pdm_w_request_state_t * p_request = p_extend->p_request;

    p_ctrl->p_request = p_request;
    if (NULL != p_request)
    {
        if ((NULL != p_request->p_open) && (NULL != p_request->p_enable))
        {
            *p_request->p_open   = PDM_W_REQUEST_STATUS_PENDING;
            *p_request->p_enable = PDM_W_REQUEST_STATUS_INACTIVE;
        }
    }

    /* Configure SRC. */
    fsp_err_t err = p_src_instance->p_api->open(p_src_instance->p_ctrl, p_src_instance->p_cfg);
    if (FSP_SUCCESS != err)
    {
        if (NULL != p_request)
        {
            *p_request->p_open = PDM_W_REQUEST_STATUS_INACTIVE;
        }

        FSP_RETURN(err);
    }

    if (NULL != p_request)
    {
        *p_request->p_open = PDM_W_REQUEST_STATUS_ACTIVE;
    }

    /* Configure hardware registers. */
    APU->APU_PDM_CLK_REG_b.PDM_DIV = p_extend->clk_div;
    APU->APU_PDM_CTRL_REG          = ((uint32_t) p_extend->mode << APU_APU_PDM_CTRL_REG_PDM_MASTER_MODE_Pos) |
                                     ((uint32_t) p_extend->clk_phase << APU_APU_PDM_CTRL_REG_PDM_PHASE_Pos) |
                                     ((uint32_t) p_extend->data_in_delay << APU_APU_PDM_CTRL_REG_PDM_IN_DELAY_Pos);

    p_ctrl->open = PDM_W_PRV_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Starts PDM. Implements @ref pdm_api_t::start.
 *
 * This function enables reception or transmission, and enables SRC instances used.
 *
 * @note The expected type of p_buffer is (int16_t *) when src_cfg_t::pcm_width_out or src_cfg_t::pcm_width_in is
 *       configured as SRC_PCM_WIDTH_16_BITS; otherwise, (int32_t *) is expected.
 * @note The SRC continuously processes data in p_buffer, which is treated as a ring buffer.
 * @note When PDM_DATA is configured as output, a callback is invoked after number_of_data_to_callback samples have been
 *       input to the SRC. Before the callback is invoked, the data immediately following those
 *       number_of_data_to_callback samples must already have been written to p_buffer. The callback is then expected to
 *       write the next number_of_data_to_callback samples after that.
 * @note When PDM_DATA is configured as input, a callback is invoked after number_of_data_to_callback samples have been
 *       output from the SRC. The callback is expected to read number_of_data_to_callback samples from p_buffer.
 * @note When the PDM operates in slave mode, the Start API must be called after the external clock is supplied.
 * @note When PDM/DAI or DAI/PDM is routed to the SRC input/output, respectively, the p_buffer, buffer_size,
 *       and number_of_data_to_callback arguments are ignored and can be set to any values.
 * @note When PDM/DAI or DAI/PDM is routed to the SRC input/output, respectively, the SRC is enabled and data transfer
 *       begins after both the DAI and PDM have started their transfers.
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_Start
 *
 * @retval FSP_SUCCESS           Driver moved to the started state successfully.
 * @retval FSP_ERR_ASSERTION     A required pointer is NULL or a parameter is invalid (when parameter checking
 *                               is enabled).
 * @retval FSP_ERR_NOT_OPEN      The control block is not opened.
 * @retval FSP_ERR_INVALID_SIZE  The number_of_data_to_callback is not a multiple of
 *                               pdm_w_extended_cfg_t::transfer_length, or buffer_size is not a multiple of
 *                               (sample_size × number_of_data_to_callback).
 * @return See @ref RENESAS_ERROR_CODES for other possible return codes. This function internally calls
 *         @ref src_api_t::enable.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_Start (pdm_ctrl_t * const p_api_ctrl,
                         void * const       p_buffer,
                         size_t const       buffer_size,
                         uint32_t const     number_of_data_to_callback)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    pdm_w_extended_cfg_t * p_extend       = (pdm_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t * p_src_instance = (const src_instance_t *) p_extend->p_src_instance;

    if (((NULL != p_src_instance->p_cfg->p_transfer_in1) && (NULL != p_src_instance->p_cfg->p_transfer_in2)) ||
        ((NULL != p_src_instance->p_cfg->p_transfer_out1) && (NULL != p_src_instance->p_cfg->p_transfer_out2)))
    {
#if PDM_W_CFG_PARAM_CHECKING_ENABLE
        FSP_ASSERT(NULL != p_buffer);
        FSP_ASSERT(0U != buffer_size);
 #if SIZE_MAX > UINT32_MAX
        FSP_ASSERT((size_t) UINT32_MAX >= buffer_size);
 #endif
        FSP_ASSERT(0U != number_of_data_to_callback);
#endif

        /* Verify that number_of_data_to_callback is a multiple of configured transfer length. */
        FSP_ERROR_RETURN((0U == (number_of_data_to_callback % p_extend->transfer_length)), FSP_ERR_INVALID_SIZE);

        /* Verify that buffer size is a multiple of sample size. */
        src_pcm_width_t pcm_width =
            ((NULL != p_src_instance->p_cfg->p_transfer_in1) && (NULL != p_src_instance->p_cfg->p_transfer_in2)) ?
            p_src_instance->p_cfg->pcm_width_in : p_src_instance->p_cfg->pcm_width_out;
        uint32_t sample_size = PDM_W_NUM_AUDIO_CHANNEL *
                               ((SRC_PCM_WIDTH_16_BITS == pcm_width) ? sizeof(int16_t) : sizeof(int32_t));
        FSP_ERROR_RETURN((0U == (buffer_size % sample_size)), FSP_ERR_INVALID_SIZE);

        /* Verify that number of samples in buffer is a multiple of the number of data to callback */
        uint32_t number_of_samples_in_buffer = (uint32_t) buffer_size / sample_size;
        FSP_ERROR_RETURN((0U == (number_of_samples_in_buffer % number_of_data_to_callback)), FSP_ERR_INVALID_SIZE);

        p_ctrl->transfer_bytes = p_extend->transfer_length * PDM_W_NUM_AUDIO_CHANNEL *
                                 ((SRC_PCM_WIDTH_16_BITS == pcm_width) ? sizeof(int16_t) : sizeof(int32_t));

        p_ctrl->p_buffer                   = (void *) p_buffer;
        p_ctrl->p_buffer_current           = (void *) p_buffer;
        p_ctrl->p_buffer_end               = (void *) ((uint8_t *) p_buffer + buffer_size);
        p_ctrl->number_of_data_to_callback = (uint32_t) number_of_data_to_callback;
        p_ctrl->data_count                 = 0U;
    }

    /* Enable PDM Clock. */
    if (PDM_W_MODE_MASTER == p_extend->mode)
    {
        APU->APU_PDM_CLK_REG_b.PDM_CLK_EN = 1U;
    }

    /* Enable SRC. */
    pdm_w_request_state_t * p_request = p_extend->p_request;
    if (NULL != p_request)
    {
        *p_request->p_enable = PDM_W_REQUEST_STATUS_PENDING;
    }

    fsp_err_t err = p_src_instance->p_api->enable(p_src_instance->p_ctrl);
    if (FSP_SUCCESS != err)
    {
        if (NULL != p_request)
        {
            *p_request->p_enable = PDM_W_REQUEST_STATUS_INACTIVE;
        }

        APU->APU_PDM_CLK_REG_b.PDM_CLK_EN = 0U;
        FSP_RETURN(err);
    }

    if (NULL != p_request)
    {
        *p_request->p_enable = PDM_W_REQUEST_STATUS_ACTIVE;
    }

    p_ctrl->started = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops PDM. Implements @ref pdm_api_t::stop.
 *
 * This function disables reception or transmission, and disables SRC instances used.
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_Stop
 *
 * @retval FSP_SUCCESS        Driver moved to the stopped state.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN   The control block is not opened.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_Stop (pdm_ctrl_t * const p_api_ctrl)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Disable SRC. */
    pdm_w_extended_cfg_t  * p_extend  = (pdm_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    pdm_w_request_state_t * p_request = p_extend->p_request;
    if (NULL != p_request)
    {
        *p_request->p_enable = PDM_W_REQUEST_STATUS_RELEASE_PENDING;
    }

    const src_instance_t * p_src_instance = (const src_instance_t *) p_extend->p_src_instance;
    p_src_instance->p_api->disable(p_src_instance->p_ctrl);

    if (NULL != p_request)
    {
        *p_request->p_enable = PDM_W_REQUEST_STATUS_INACTIVE;
    }

    /* Disable PDM Clock. */
    APU->APU_PDM_CLK_REG_b.PDM_CLK_EN = 0U;

    p_ctrl->started = false;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enables sound detection. Implements @ref pdm_api_t::soundDetectionEnable.
 *
 * @retval FSP_ERR_UNSUPPORTED  Function not supported in this implementation.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_SoundDetectionEnable (pdm_ctrl_t * const            p_api_ctrl,
                                        pdm_sound_detection_setting_t sound_detection_setting)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(sound_detection_setting);

    FSP_RETURN(FSP_ERR_UNSUPPORTED);
}

/*******************************************************************************************************************//**
 * Disables sound detection. Implements @ref pdm_api_t::soundDetectionDisable.
 *
 * @retval FSP_ERR_UNSUPPORTED  Function not supported in this implementation.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_SoundDetectionDisable (pdm_ctrl_t * const p_api_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);

    FSP_RETURN(FSP_ERR_UNSUPPORTED);
}

/*******************************************************************************************************************//**
 * Reads converted PCM data. Implements @ref pdm_api_t::read.
 *
 * @retval FSP_ERR_UNSUPPORTED  Function not supported in this implementation.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_Read (pdm_ctrl_t * const p_api_ctrl, void * const p_dest, uint32_t const bytes)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(p_dest);
    FSP_PARAMETER_NOT_USED(bytes);

    FSP_RETURN(FSP_ERR_UNSUPPORTED);
}

/*******************************************************************************************************************//**
 * Gets current driver status. Implements @ref pdm_api_t::statusGet.
 *
 * @note Sound_detection_enabled and error are not supported. Sound_detection_enabled is always set to false, and error
 *       is always set to PDM_ERROR_NONE.
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_StatusGet
 *
 * @retval FSP_SUCCESS        Status returned successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl or p_status is null.
 * @retval FSP_ERR_NOT_OPEN   The control block is not opened.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_StatusGet (pdm_ctrl_t * const p_api_ctrl, pdm_status_t * const p_status)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_status->state = p_ctrl->started ? PDM_STATE_IN_USE : PDM_STATE_STOPPED;
    p_status->error = PDM_ERROR_NONE;

    p_status->sound_detection_enabled = false;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Closes PDM. Implements @ref pdm_api_t::close.
 *
 * This function closes the PDM and SRC drivers.
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_Close
 *
 * @retval FSP_SUCCESS        Device closed successfully.
 * @retval FSP_ERR_ASSERTION  The pointer to p_ctrl is null.
 * @retval FSP_ERR_NOT_OPEN   The control block is not opened.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_Close (pdm_ctrl_t * const p_api_ctrl)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Close SRC. */
    pdm_w_extended_cfg_t  * p_extend  = (pdm_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    pdm_w_request_state_t * p_request = p_extend->p_request;
    if (NULL != p_request)
    {
        *p_request->p_open = PDM_W_REQUEST_STATUS_RELEASE_PENDING;
    }

    const src_instance_t * p_src_instance = (const src_instance_t *) p_extend->p_src_instance;
    p_src_instance->p_api->close(p_src_instance->p_ctrl);

    if (NULL != p_request)
    {
        *p_request->p_open = PDM_W_REQUEST_STATUS_INACTIVE;
    }

    /* Disable PDM Clock. */
    APU->APU_PDM_CLK_REG_b.PDM_CLK_EN = 0U;

    p_ctrl->started = false;
    p_ctrl->open    = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 * Implements pdm_api_t::callbackSet
 *
 * Example:
 * @snippet r_pdm_w_example.c R_PDM_W_CallbackSet
 *
 * @retval FSP_SUCCESS                 Callback updated successfully.
 * @retval FSP_ERR_ASSERTION           A required pointer is NULL.
 * @retval FSP_ERR_INVALID_POINTER     p_context is not in non-secure memory when p_callback is non-secure.
 * @retval FSP_ERR_NOT_OPEN            The control block is not opened.
 * @retval FSP_ERR_NO_CALLBACK_MEMORY  p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_PDM_W_CallbackSet (pdm_ctrl_t * const          p_api_ctrl,
                               void (                    * p_callback)(pdm_callback_args_t *),
                               void * const                p_context,
                               pdm_callback_args_t * const p_callback_memory)
{
    pdm_w_instance_ctrl_t * p_ctrl = (pdm_w_instance_ctrl_t *) p_api_ctrl;

#if PDM_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(PDM_W_PRV_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    pdm_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(pdm_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end defgroup PDM_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in] p_ctrl  Pointer to PDM instance control block.
 * @param[in] event   Event code.
 **********************************************************************************************************************/
static void r_pdm_w_call_callback (pdm_w_instance_ctrl_t * p_ctrl, pdm_event_t event)
{
    pdm_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    pdm_callback_args_t * p_args = p_ctrl->p_callback_memory;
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

    p_args->p_context = p_ctrl->p_context;
    p_args->event     = event;
    p_args->error     = PDM_ERROR_NONE;

#if BSP_TZ_SECURE_BUILD

    /* p_callback can point to a secure function or a non-secure function. */
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* If p_callback is secure, then the project does not need to change security state. */
        p_ctrl->p_callback(p_args);
    }
    else
    {
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the
         * callback. */
        pdm_w_prv_ns_callback p_callback = (pdm_w_prv_ns_callback) (p_ctrl->p_callback);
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

/***********************************************************************************************************************
 * Public ISRs
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Callback that must be called after a SRC transfer completes.
 *
 * @param[in] p_args  Pointer to SRC callback parameters.
 **********************************************************************************************************************/
void pdm_w_src_callback (src_callback_args_t * p_args)
{
    pdm_w_instance_ctrl_t * p_ctrl         = (pdm_w_instance_ctrl_t *) p_args->p_context;
    pdm_w_extended_cfg_t  * p_extend       = (pdm_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    const src_instance_t  * p_src_instance = (const src_instance_t *) p_extend->p_src_instance;

    /* SRC data input/output processing. */
    if (SRC_EVENT_TRANSFER_REQUEST_IN == p_args->event)
    {
        p_src_instance->p_api->write(p_src_instance->p_ctrl, p_ctrl->p_buffer_current, p_ctrl->transfer_bytes);
    }
    else
    {
        p_src_instance->p_api->read(p_src_instance->p_ctrl, p_ctrl->p_buffer_current, p_ctrl->transfer_bytes);
    }

    p_ctrl->data_count      += p_extend->transfer_length;
    p_ctrl->p_buffer_current =
        (void *) ((uint8_t *) p_ctrl->p_buffer_current + p_ctrl->transfer_bytes);

    /* p_buffer is handled as a ring buffer. */
    if ((uint8_t *) p_ctrl->p_buffer_current >= (uint8_t *) p_ctrl->p_buffer_end)
    {
        p_ctrl->p_buffer_current = p_ctrl->p_buffer;
    }

    /* Invoke the callback when the transmitted or received data size exceeds the threshold. */
    if (p_ctrl->data_count >= p_ctrl->number_of_data_to_callback)
    {
        p_ctrl->data_count = 0U;
        r_pdm_w_call_callback(p_ctrl, PDM_EVENT_DATA);
    }
}
