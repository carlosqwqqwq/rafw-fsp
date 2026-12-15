/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "r_adc_api.h"
#include "r_adc_w_b_cfg.h"
#include "r_adc_w_b.h"

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define ADC_W_B_OPEN                               (0x41444357U) /* ADCW in ascii */

#define ADC_W_B_OFFSET_ER_MASK                     (0xffffffU)

#define ADC_W_B_FIFO_STAGE_COUNT                   (8U)
#define ADC_W_B_OFFSET_RESET                       (0x800U)

#define ADC_W_B_12_BITS_MASK                       (0xfffU)
#define ADC_W_B_4_BITS_MASK                        (0xfU)
#define ADC_W_B_3_BITS_MASK                        (0x7U)

#define ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE      (0x8000U)
#define ADC_W_B_DIFFERENTIAL_RESULT_MID_SCALE      (0x0U)

#define ADC_W_B_CALIBRATION_DEVIATION              (0x60U)

#define ADC_W_B_IS_GROUP_MODE(mode)                    \
    ((ADC_MODE_GROUP_CONTINUOUS_SCAN == mode) ? true : \
     (ADC_MODE_GROUP_SINGLE_SCAN == mode) ? true : false)

#define ADC_W_B_ADC_TRIM_REG_RST_VAL               (0x00800800U)

#define ADC_W_B_CONT_SCAN                          (1U)
#define ADC_W_B_SINGLE_SCAN                        (0U)

#if defined(BSP_MCU_GROUP_RA6B1) || defined(BSP_MCU_GROUP_RA6U1)
 #define ADC_ADC_CTRL_REG_ADC_CONT_SAMPLING_Pos    (28UL)
 #define ADC_ADC_CTRL_REG_ADC_CONT_SAMPLING_Msk    (0x10000000UL)
 #define ADC_ADC_CTRL_REG_ADC_STARTUP_DELAY_Pos    (9UL)
 #define ADC_ADC_CTRL_REG_ADC_STARTUP_DELAY_Msk    (0x1fe00UL)
 #define ADC_ADC_CTRL_REG_ADC_STORE_DELAY_Pos      (25UL)
 #define ADC_ADC_CTRL_REG_ADC_STORE_DELAY_Msk      (0xe000000UL)
 #define ADC_ADC_CTRL_REG_ADC_TRIM_Pos             (17UL)
 #define ADC_ADC_CTRL_REG_ADC_TRIM_Msk             (0x20000UL)
 #define ADC_ADC_CTRL2_REG_ADC_CIC_COMP_EN_Pos     (14UL)
 #define ADC_ADC_CTRL2_REG_ADC_CIC_COMP_EN_Msk     (0x4000UL)
 #define ADC_ADC_CTRL2_REG_ADC_FILTER_ORDER_Pos    (12UL)
 #define ADC_ADC_CTRL2_REG_ADC_FILTER_ORDER_Msk    (0x3000UL)
 #define ADC_ADC_CTRL3_REG_ADC_DEM_Pos             (9UL)
 #define ADC_ADC_CTRL3_REG_ADC_DEM_Msk             (0x600UL)
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * adc_w_b_prv_ns_callback)(adc_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile adc_w_b_prv_ns_callback)(adc_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
static void adc_w_b_call_callback(adc_w_b_instance_ctrl_t * p_ctrl, adc_callback_args_t * p_args);
static void r_adc_w_b_disable_interrupts(adc_w_b_instance_ctrl_t * p_instance_ctrl);
static void r_adc_w_b_enable_interrupts(adc_w_b_instance_ctrl_t * p_instance_ctrl);
static void r_adc_w_b_irq_enable(adc_w_b_instance_ctrl_t * p_instance_ctrl, IRQn_Type irq, uint8_t ipl);
static void r_adc_w_b_irq_disable(IRQn_Type irq);
static void adc_w_b_isr_handler(adc_ctrl_t * const     p_instance_ctrl,
                                adc_event_t            event,
                                adc_group_mask_t       group_mask,
                                adc_w_b_channel_mask_t channel_mask,
                                adc_channel_t          channel);
static void r_adc_w_b_scan_end_common_isr(adc_event_t event);
static void adc_w_b_group_common_isr(adc_channel_t channel);

static void r_adc_w_b_mask_to_channels(adc_group_mask_t group_mask, adc_channel_t * buf);

static uint16_t  r_adc_w_b_single_ended_calibration(adc_w_b_instance_ctrl_t * const p_ctrl);
static uint16_t  r_adc_w_b_differential_calibration(adc_w_b_instance_ctrl_t * const p_ctrl);
static void      r_adc_w_b_open_operation_mode(adc_w_b_instance_ctrl_t * p_ctrl);
static fsp_err_t r_adc_w_b_cfg_sampling(adc_w_b_instance_ctrl_t * p_ctrl, adc_w_b_scan_cfg_t const * const p_scan_cfg);
static void      r_adc_w_b_channel_p_selection(adc_w_b_instance_ctrl_t * const  p_ctrl,
                                               adc_w_b_scan_cfg_t const * const p_scan_cfg);
static void r_adc_w_b_channel_n_selection(adc_w_b_instance_ctrl_t * const  p_ctrl,
                                          adc_w_b_scan_cfg_t const * const p_scan_cfg);
static fsp_err_t r_adc_w_b_cfg_group_scan(adc_w_b_instance_ctrl_t * const  p_ctrl,
                                          adc_w_b_scan_cfg_t const * const p_scan_cfg);
static void r_adc_w_b_cfg_scan(adc_w_b_instance_ctrl_t * const  p_instance_ctrl,
                               adc_w_b_scan_cfg_t const * const p_scan_cfg);
static void r_adc_w_b_force_stop(adc_w_b_instance_ctrl_t * p_instance_ctrl);

/***********************************************************************************************************************
 * Interrupt Service Routines
 **********************************************************************************************************************/
void adc_w_b_scan_end_isr(void);

void adc_w_b_cmr0_isr(void);
void adc_w_b_cmr1_isr(void);
void adc_w_b_cmr2_isr(void);
void adc_w_b_cmr3_isr(void);
void adc_w_b_cmr4_isr(void);
void adc_w_b_cmr5_isr(void);
void adc_w_b_cmr6_isr(void);
void adc_w_b_cmr7_isr(void);

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** ADC_W_B Implementation of ADC. */
const adc_api_t g_adc_on_adc_w_b =
{
    .open           = R_ADC_W_B_Open,
    .scanCfg        = R_ADC_W_B_ScanCfg,
    .infoGet        = R_ADC_W_B_InfoGet,
    .scanStart      = R_ADC_W_B_ScanStart,
    .scanGroupStart = R_ADC_W_B_ScanGroupStart,
    .scanStop       = R_ADC_W_B_ScanStop,
    .scanStatusGet  = R_ADC_W_B_StatusGet,
    .read           = R_ADC_W_B_Read,
    .read32         = R_ADC_W_B_Read32,
    .close          = R_ADC_W_B_Close,
    .calibrate      = R_ADC_W_B_Calibrate,
    .offsetSet      = R_ADC_W_B_OffsetSet,
    .callbackSet    = R_ADC_W_B_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup ADC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configures ADC general setting like operation mode, selects auto calibration option.
 * If provided, the function registers a callback function pointer for notifying the user whenever a scan has completed.
 * Implements @ref adc_api_t::open.
 *
 * @retval FSP_SUCCESS                      Module is ready for use.
 * @retval FSP_ERR_INVALID_HW_CONDITION     Required power domains are not enabled.
 * @retval FSP_ERR_ASSERTION                An input argument is invalid.
 * @retval FSP_ERR_ALREADY_OPEN             The instance control structure has already been opened.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Open (adc_ctrl_t * p_ctrl, adc_cfg_t const * const p_cfg)
{
    fsp_err_t                 err             = FSP_SUCCESS;
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;
    uint8_t    tcs_size;
    uint32_t * p_tcs_value;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(bsp_pd_is_up_check(BSP_PD_PER), FSP_ERR_INVALID_HW_CONDITION);
    FSP_ERROR_RETURN(bsp_pd_is_up_check(BSP_PD_COM), FSP_ERR_INVALID_HW_CONDITION);
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ERROR_RETURN(ADC_W_B_OPEN != p_instance_ctrl->opened, FSP_ERR_ALREADY_OPEN);
#endif

    /* Save configurations. */
    p_instance_ctrl->p_cfg             = p_cfg;
    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;
    p_instance_ctrl->p_reg             = ADC;

    /* Enable adc interrupt functionality. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_MINT = 1U;

    adc_w_b_extended_cfg_t const * p_extend = (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;

    r_adc_w_b_irq_enable(p_instance_ctrl, p_cfg->scan_end_irq, p_cfg->scan_end_ipl);

    r_adc_w_b_open_operation_mode(p_instance_ctrl);

    /* TCS settings */
    if (ADC_W_B_INPUT_SINGLE_ENDED == p_extend->input_signal)
    {
        bsp_tcs_get_custom_values(BSP_TCS_GID_ADC_SINGLE_TRIM, &p_tcs_value, &tcs_size);
    }
    else
    {
        bsp_tcs_get_custom_values(BSP_TCS_GID_ADC_DIFF_TRIM, &p_tcs_value, &tcs_size);
    }

    if (2 == tcs_size)
    {
        /* @internal Trim the ADC LDO level and gain using factory-calibrated values. */
        p_instance_ctrl->p_reg->ADC_TRIM_REG             = *p_tcs_value;
        p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFP  = ADC_W_B_OFFSET_RESET;
        p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFN  = ADC_W_B_OFFSET_RESET;
        p_instance_ctrl->p_reg->ADC_TRIM2_REG_b.ADC_GAIN =
            (uint8_t) ((*(p_tcs_value + 1) & ADC_ADC_TRIM2_REG_ADC_GAIN_Msk) >> ADC_ADC_TRIM2_REG_ADC_GAIN_Pos);
    }

    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN = 1U;
    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL_REG_b.ADC_LDO_OK, 0x1);

#if defined(BSP_MCU_GROUP_RA6B1) || defined(BSP_MCU_GROUP_RA6U1)
    uint32_t tmp = p_instance_ctrl->p_reg->ADC_CTRL3_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_DEM, tmp, 3U);
    p_instance_ctrl->p_reg->ADC_CTRL3_REG = tmp;
#else
    p_instance_ctrl->p_reg->ADC_CTRL3_REG_b.ADC_DEM = 3;
#endif

    /* Mark driver as opened */
    p_instance_ctrl->opened = ADC_W_B_OPEN;

    return err;
}

/*******************************************************************************************************************//**
 * Configures the ADC_W_B scan parameters. Also configures the adc sampling. Pass a pointer to
 * @ref adc_w_b_scan_cfg_t to p_scan_cfg.
 * Implements @ref adc_api_t::scanCfg.
 *
 * @retval FSP_SUCCESS                 Adc successfully configured either at scan mode or group scan mode.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Adc is not open.
 * @retval FSP_ERR_INVALID_STATE       Invalid Scan Configuration.
 * @retval FSP_ERR_INVALID_CHANNEL     Invalid configured channel for group converter id.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_ScanCfg (adc_ctrl_t * p_ctrl, void const * const p_scan_cfg)
{
    fsp_err_t err = FSP_SUCCESS;

    adc_w_b_scan_cfg_t const * p_scan_data     = (adc_w_b_scan_cfg_t const *) p_scan_cfg;
    adc_w_b_instance_ctrl_t  * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_scan_data);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
#endif

    err = r_adc_w_b_cfg_sampling(p_instance_ctrl, p_scan_data);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    p_instance_ctrl->p_reg->ADC_CTRL2_REG_b.ADC_ATTN = p_scan_data->vbat_attenuator;

    adc_mode_t adc_mode        = p_instance_ctrl->p_cfg->mode;
    bool       group_scan_mode = ADC_W_B_IS_GROUP_MODE(adc_mode);

    if (group_scan_mode)
    {
        err = r_adc_w_b_cfg_group_scan(p_instance_ctrl, p_scan_data);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
    else
    {
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
        adc_w_b_extended_cfg_t const * p_extend =
            (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;

        FSP_ERROR_RETURN((uint32_t) p_scan_data->channel_input_p < (uint32_t) ADC_CHANNEL_NONE,
                         FSP_ERR_INVALID_CHANNEL);

        if (ADC_W_B_INPUT_DIFFERENTIAL == p_extend->input_signal)
        {
            FSP_ERROR_RETURN((uint32_t) p_scan_data->channel_input_n < BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS,
                             FSP_ERR_INVALID_CHANNEL);
        }
#endif

        p_instance_ctrl->p_reg->ADC_SCAN_MODE_REG = 0U;
        r_adc_w_b_cfg_scan(p_instance_ctrl, p_scan_data);
    }

    /* Enable/disable DMA functionality. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_DMA_EN = p_scan_data->enable_dma ? 1U : 0U;

    /* Record the configuration that is now programmed into the hardware. */
    p_instance_ctrl->scan_cfg = *p_scan_data;

    /* Mark driver as initialized */
    p_instance_ctrl->initialized = ADC_W_B_OPEN;

    /* Return the error code */
    return err;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 * Implements @ref adc_api_t::callbackSet
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_CallbackSet (adc_ctrl_t * const          p_api_ctrl,
                                 void (                    * p_callback)(adc_callback_args_t *),
                                 void * const                p_context,
                                 adc_callback_args_t * const p_callback_memory)
{
    adc_w_b_instance_ctrl_t * p_ctrl = (adc_w_b_instance_ctrl_t *) p_api_ctrl;

#if (ADC_W_B_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(p_ctrl);
    FSP_ASSERT(p_callback);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    adc_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(adc_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif

    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Start an ADC conversion
 *
 * @pre Call R_ADC_W_B_ScanCfg after R_ADC_W_B_Open before starting a scan.
 *
 * @retval FSP_SUCCESS                 Scan or group scan starts successfully
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Unit is not open.
 * @retval FSP_ERR_NOT_INITIALIZED     Unit not initialized.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_ScanStart (adc_ctrl_t * p_ctrl)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->initialized, FSP_ERR_NOT_INITIALIZED);
#endif

    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL2_REG_b.ADC_STARTUP_OK, 0x1);
    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL_REG_b.ADC_START, 0x0);
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 1U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @ref adc_api_t::scanStart is not supported. Use scanStart instead.
 *
 * @retval FSP_ERR_UNSUPPORTED         Function not supported in this implementation.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_ScanGroupStart (adc_ctrl_t * p_ctrl, adc_group_mask_t group_mask)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(group_mask);

    /* Return the unsupported error. */
    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Force stop ADC operation.
 *
 * @retval FSP_SUCCESS                 All scans stopped.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Adc is not open.
 * @retval FSP_ERR_NOT_INITIALIZED     Adc is not initialized.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_ScanStop (adc_ctrl_t * p_ctrl)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->initialized, FSP_ERR_NOT_INITIALIZED);
#endif

    r_adc_w_b_force_stop(p_instance_ctrl);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provides the status of any scan process that was started.
 *
 * @retval FSP_SUCCESS                 Module status stored in the provided pointer p_status
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Unit is not open.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_StatusGet (adc_ctrl_t * p_ctrl, adc_status_t * p_status)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
#endif

    bool scan_in_progress = (bool) p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START;
    p_status->state = (scan_in_progress ? ADC_STATE_SCAN_IN_PROGRESS : ADC_STATE_IDLE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reads conversion results from a single channel or sensor.
 *
 * @retval FSP_SUCCESS                 Data read into provided p_data.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Adc is not open.
 * @retval FSP_ERR_NOT_INITIALIZED     Adc is not initialized.
 * @retval FSP_ERR_INVALID_CHANNEL     Invalid channel requested for the current scan mode.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Read (adc_ctrl_t * p_ctrl, adc_channel_t const channel_id, uint16_t * const p_data)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->initialized, FSP_ERR_NOT_INITIALIZED);
#endif

    adc_mode_t adc_mode        = p_instance_ctrl->p_cfg->mode;
    bool       group_scan_mode = ADC_W_B_IS_GROUP_MODE(adc_mode);

    if (group_scan_mode)
    {
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
        FSP_ERROR_RETURN((uint32_t) channel_id < BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS, FSP_ERR_INVALID_CHANNEL);
        FSP_ERROR_RETURN(0U != (p_instance_ctrl->scan_cfg.group_mask & (1U << (uint32_t) channel_id)),
                         FSP_ERR_INVALID_CHANNEL);
#endif
        *p_data = p_instance_ctrl->adc_channel_results[channel_id];
    }
    else
    {
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
        adc_w_b_extended_cfg_t const * p_extend =
            (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;

        /* Internal rails (>= max channels) are cached at index 0; treat them as channel 0 for mask validation. */
        adc_channel_t          ch_p         = p_instance_ctrl->scan_cfg.channel_input_p;
        adc_w_b_channel_mask_t scan_ch_mask =
            (adc_w_b_channel_mask_t) (1U << ((uint32_t) ch_p < BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS ?
                                             (uint32_t) ch_p : ADC_CHANNEL_0));

        if (ADC_W_B_INPUT_DIFFERENTIAL == p_extend->input_signal)
        {
            scan_ch_mask |= (adc_w_b_channel_mask_t) (1U << (uint32_t) p_instance_ctrl->scan_cfg.channel_input_n);
        }

        /* An internal rail can also be read by its own channel ID. */
        adc_channel_t read_ch = channel_id;
        if (((uint32_t) ch_p >= BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS) && (ch_p == channel_id))
        {
            read_ch = ADC_CHANNEL_0;
        }

        FSP_ERROR_RETURN((uint32_t) read_ch < BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS, FSP_ERR_INVALID_CHANNEL);
        FSP_ERROR_RETURN(0U != (scan_ch_mask & (1U << (uint32_t) read_ch)), FSP_ERR_INVALID_CHANNEL);
#else
        FSP_PARAMETER_NOT_USED(channel_id);
#endif

        adc_cfg_t const * p_cfg = p_instance_ctrl->p_cfg;
        if ((0 <= p_cfg->scan_end_irq) && (BSP_IRQ_DISABLED != p_cfg->scan_end_ipl))
        {
            /* Index by the configured input channel so the result is correct regardless of parameter checking. */
            uint32_t cache_index = (uint32_t) p_instance_ctrl->scan_cfg.channel_input_p;
            if (cache_index >= BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS)
            {
                cache_index = ADC_CHANNEL_0;
            }

            *p_data = p_instance_ctrl->adc_channel_results[cache_index];
        }
        else
        {
            /* Without the scan end interrupt nothing populates the cache, so read the result register directly. */
            *p_data = p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT;
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reads conversion results into a 32-bit result.
 *
 * @retval FSP_SUCCESS               Data read into provided p_data.
 * @retval FSP_ERR_ASSERTION         An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN          Adc is not open.
 * @retval FSP_ERR_NOT_INITIALIZED   Adc is not initialized.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Read32 (adc_ctrl_t * p_ctrl, adc_channel_t const channel_id, uint32_t * const p_data)
{
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_data);
#endif

    uint16_t  result_16 = 0U;
    fsp_err_t err       = R_ADC_W_B_Read(p_ctrl, channel_id, &result_16);
    FSP_ERROR_RETURN((FSP_SUCCESS == err), err);

    *p_data = result_16;

    return err;
}

/*******************************************************************************************************************//**
 * Reads conversion results from FIFO for the given group mask.
 *
 * @retval FSP_SUCCESS                 Data read into provided p_data.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Adc is not open.
 * @retval FSP_ERR_NOT_INITIALIZED     Adc is not initialized.
 * @retval FSP_ERR_INVALID_ARGUMENT    Invalid group provided.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_FifoRead (adc_ctrl_t * p_ctrl, adc_group_mask_t const group_mask,
                              adc_w_b_fifo_read_t * const p_data)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->initialized, FSP_ERR_NOT_INITIALIZED);
    FSP_ERROR_RETURN(group_mask < ADC_GROUP_MASK_8, FSP_ERR_INVALID_ARGUMENT);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    adc_channel_t buf_ch[ADC_W_B_FIFO_STAGE_COUNT];

    /* Calculate the number of set bits in the group mask to determine the number of FIFO elements. */
    uint8_t fifo_elements = (uint8_t) __builtin_popcount(group_mask);

    /* Initialize the channel buffer and populate it based on the group mask. */
    memset(buf_ch, ADC_CHANNEL_NONE, sizeof(buf_ch));
    r_adc_w_b_mask_to_channels(group_mask, buf_ch);

    volatile adc_w_b_fifo_data_t * p_data_dest = &p_data->fifo_data[0];

    /* Initialize the destination data structure, clearing channel and pair information. */
    for (uint8_t i = 0; i < ADC_W_B_FIFO_STAGE_COUNT; i++)
    {
        p_data_dest[i].channel = ADC_CHANNEL_NONE;
    }

    /* Read data from the ADC result register and populate the destination structure. */
    for (uint8_t i = 0; i < fifo_elements; i++)
    {
        p_data_dest[i].data = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG;

        /* Assign the correct channel based on the input mode. */
        p_data_dest[i].channel = buf_ch[i];
    }

    p_data->count = fifo_elements;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provides the calibration data.
 *
 * @pre Call R_ADC_W_B_Calibrate before calling this api.
 *
 * @retval FSP_SUCCESS               Info is read into p_adc_info.
 * @retval FSP_ERR_ASSERTION         An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN          Adc is not open.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_InfoGet (adc_ctrl_t * p_ctrl, adc_info_t * p_adc_info)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_adc_info);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
#endif

    adc_w_b_extended_cfg_t const * p_extend = (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;

    uint16_t calibration_res = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT;

    if (ADC_W_B_INPUT_SINGLE_ENDED == p_extend->input_signal)
    {
        p_adc_info->calibration_status =
            ((calibration_res > (ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE - ADC_W_B_CALIBRATION_DEVIATION) &&
              calibration_res <
              (ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE +
               ADC_W_B_CALIBRATION_DEVIATION)) ? ADC_W_B_CALIBRATION_STATUS_WITHIN_RANGE :
             ADC_W_B_CALIBRATION_STATUS_OUTSIDE_RANGE);
    }
    else
    {
        p_adc_info->calibration_status =
            (((int16_t) calibration_res >
              (int16_t) (ADC_W_B_DIFFERENTIAL_RESULT_MID_SCALE - ADC_W_B_CALIBRATION_DEVIATION)) &&
             ((int16_t) calibration_res <
              (int16_t) (ADC_W_B_DIFFERENTIAL_RESULT_MID_SCALE +
                         ADC_W_B_CALIBRATION_DEVIATION))) ? ADC_W_B_CALIBRATION_STATUS_WITHIN_RANGE :
            ADC_W_B_CALIBRATION_STATUS_OUTSIDE_RANGE;
    }

    uint32_t adc_trim_reg = p_instance_ctrl->p_reg->ADC_TRIM_REG;

    p_adc_info->calibration_data.trim_off_p = (uint16_t) ((adc_trim_reg >> ADC_ADC_TRIM_REG_ADC_OFFP_Pos) &
                                                          ADC_ADC_TRIM_REG_ADC_OFFP_Msk);
    p_adc_info->calibration_data.trim_off_n = (uint16_t) ((adc_trim_reg >> ADC_ADC_TRIM_REG_ADC_OFFN_Pos) &
                                                          ADC_W_B_12_BITS_MASK);
    p_adc_info->calibration_data.trim_ldo_lvl = (uint8_t) ((adc_trim_reg >> ADC_ADC_TRIM_REG_ADC_LDO_LEVEL_Pos) &
                                                           ADC_ADC_TRIM_REG_ADC_LDO_LEVEL_Msk);

    uint32_t adc_trim2_reg = p_instance_ctrl->p_reg->ADC_TRIM2_REG;

    p_adc_info->calibration_data.trim_cmp_n = (uint16_t) ((adc_trim2_reg >> ADC_ADC_TRIM2_REG_ADC_CMPN_Pos) &
                                                          ADC_ADC_TRIM2_REG_ADC_CMPN_Msk);
    p_adc_info->calibration_data.trim_cmp_p = (uint16_t) ((adc_trim2_reg >> ADC_ADC_TRIM2_REG_ADC_CMPP_Pos) &
                                                          ADC_ADC_TRIM2_REG_ADC_CMPP_Msk);
    p_adc_info->calibration_data.trim_gain = (uint8_t) ((adc_trim2_reg >> ADC_ADC_TRIM2_REG_ADC_GAIN_Pos) &
                                                        ADC_ADC_TRIM2_REG_ADC_GAIN_Msk);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function ends any scan in progress, disables interrupts, resets any compare thresholds and calibration data.
 *
 * @retval FSP_SUCCESS                 Module closed.
 * @retval FSP_ERR_ASSERTION           An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN            Unit is not open.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Close (adc_ctrl_t * p_ctrl)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;
#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
#endif

    for (uint8_t i = ADC_CHANNEL_0; i <= ADC_CHANNEL_7; i++)
    {
        p_instance_ctrl->p_reg->ADC_CMP_LO_THR_REG[i] = 0U;
        p_instance_ctrl->p_reg->ADC_CMP_HI_THR_REG[i] = 0U;
    }

    /* Force stop any active scans */
    r_adc_w_b_force_stop(p_instance_ctrl);

    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_MINT = 0U;

    /* Disable all adc interrupts */
    r_adc_w_b_disable_interrupts(p_instance_ctrl);

    p_instance_ctrl->p_reg->ADC_TRIM2_REG = 0U;
    p_instance_ctrl->p_reg->ADC_TRIM_REG  = ADC_W_B_ADC_TRIM_REG_RST_VAL;

    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN = 0U;

    /* Mark driver as closed   */
    p_instance_ctrl->opened      = 0U;
    p_instance_ctrl->initialized = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Initiates a manual offset error calibration of the ADC_W_B. This function must be called before starting a scan and again whenever ADC_W_B
 * configuration or state is changed.
 *
 * @note The application must wait for calibration to complete before
 * using other ADC_W_B functionality.
 *
 * @param[in]  p_ctrl       Pointer to the instance control structure
 * @param[in]  p_extend     Unused argument
 *
 * @retval FSP_SUCCESS                     Calibration successfully initiated.
 * @retval FSP_ERR_INVALID_HW_CONDITION    Required adc power supplies are not enabled.
 * @retval FSP_ERR_ASSERTION               An input argument is invalid.
 * @retval FSP_ERR_NOT_OPEN                Unit is not open.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Calibrate (adc_ctrl_t * const p_ctrl, void const * p_extend)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ADC_W_B_OPEN == p_instance_ctrl->opened, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((PMU_ANA->POWER_CTRL_REG_b.V10_ENABLE != 0), FSP_ERR_INVALID_HW_CONDITION);
    FSP_ERROR_RETURN((PMU_ANA->POWER_CTRL_REG_b.LDO_ANA_ENABLE != 0), FSP_ERR_INVALID_HW_CONDITION);
#endif

    FSP_PARAMETER_NOT_USED(p_extend);

    adc_w_b_extended_cfg_t const * ptr_extend = (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;

    /* Read the current offset error trim values to save them for restoration if calibration fails. */
    uint32_t offset_error_trim = FSP_MEM_GET_MASKED(&ADC->ADC_TRIM_REG, ADC_W_B_OFFSET_ER_MASK);

    uint16_t adc_off_p_init =
        (uint16_t) ((offset_error_trim >> ADC_ADC_TRIM_REG_ADC_OFFP_Pos) & ADC_ADC_TRIM_REG_ADC_OFFP_Msk);
    uint16_t adc_off_n_init =
        (uint16_t) ((offset_error_trim >> ADC_ADC_TRIM_REG_ADC_OFFN_Pos) & ADC_W_B_12_BITS_MASK);

    /* Configure ADC control register with specific settings for calibration (sample time, conversion number, startup delay). */
    uint32_t tmp = p_instance_ctrl->p_reg->ADC_CTRL_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_SAMPLE_TIME, tmp, 2);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_CONV_NRS, tmp, 3);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_STARTUP_DELAY, tmp, 0xff);
    p_instance_ctrl->p_reg->ADC_CTRL_REG = tmp;

    /* Keep the LDO level before calibration. */
    uint8_t ldo_lvl_init = (uint8_t) p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_LDO_LEVEL;

    /* Set LDO level and interval for calibration. */
    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_LDO_LEVEL = 6;

    p_instance_ctrl->p_reg->ADC_INTERVAL_REG_b.ADC_INTERVAL = 0x2000;

    /* Ensure ADC is disabled before starting calibration sequence. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN = 0;
    FSP_HARDWARE_REGISTER_WAIT(p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN, 0x0);

    uint16_t calibration_res     = 0;
    bool     calibration_success = false;

    /* Perform calibration based on input signal type (Single-Ended or Differential). */
    if (ADC_W_B_INPUT_SINGLE_ENDED == ptr_extend->input_signal)
    {
        calibration_res = r_adc_w_b_single_ended_calibration(p_instance_ctrl);

        /* Check if result is within valid range for single-ended mode (approx mid-scale +/- tolerance). */
        if ((calibration_res > (ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE - ADC_W_B_CALIBRATION_DEVIATION)) &&
            (calibration_res < (ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE + ADC_W_B_CALIBRATION_DEVIATION)))
        {
            calibration_success = true;
        }
    }
    else
    {
        calibration_res = r_adc_w_b_differential_calibration(p_instance_ctrl);

        if (((int16_t) calibration_res >
             (int16_t) (ADC_W_B_DIFFERENTIAL_RESULT_MID_SCALE - ADC_W_B_CALIBRATION_DEVIATION)) &&
            ((int16_t) calibration_res <
             (int16_t) (ADC_W_B_DIFFERENTIAL_RESULT_MID_SCALE + ADC_W_B_CALIBRATION_DEVIATION)))
        {
            calibration_success = true;
        }
    }

    /* If calibration failed, restore the initial offset trim values. */
    if (!calibration_success)
    {
        tmp = p_instance_ctrl->p_reg->ADC_TRIM_REG;
        FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFP, tmp, adc_off_p_init);
        FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFN, tmp, adc_off_n_init);
        p_instance_ctrl->p_reg->ADC_TRIM_REG = tmp;
    }

    /* Unmute the ADC inputs. */
    tmp = p_instance_ctrl->p_reg->ADC_CTRL3_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_MUTE, tmp, 0);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_SIGN, tmp, 0);
    p_instance_ctrl->p_reg->ADC_CTRL3_REG = tmp;

    /* Restore original configuration settings (sample time, averaging, startup delay). */
    tmp = p_instance_ctrl->p_reg->ADC_CTRL_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_SAMPLE_TIME, tmp, ptr_extend->sample_time);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_CONV_NRS, tmp, (uint8_t) ptr_extend->nrs);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_STARTUP_DELAY, tmp, 0xff);
    p_instance_ctrl->p_reg->ADC_CTRL_REG = tmp;

    /* Restore LDO trim and sample interval settings. */
    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_LDO_LEVEL =
        (uint32_t) (ldo_lvl_init & ADC_W_B_4_BITS_MASK);
    p_instance_ctrl->p_reg->ADC_INTERVAL_REG_b.ADC_INTERVAL = ptr_extend->samples_interval_time &
                                                              ADC_ADC_INTERVAL_REG_ADC_INTERVAL_Msk;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @ref adc_api_t::offsetSet is not supported on the ADC_W_B.
 *
 * @retval FSP_ERR_UNSUPPORTED         Function not supported in this implementation.
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_OffsetSet (adc_ctrl_t * const p_ctrl, adc_channel_t const reg_id, int32_t offset)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(reg_id);
    FSP_PARAMETER_NOT_USED(offset);

    /* Return the unsupported error. */
    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup ADC_W_B)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * @brief Disable all adc_w_b interrupts
 * @param p_instance_ctrl - pointer to adc_w_b instance control structure
 * @return None
 **********************************************************************************************************************/
static void r_adc_w_b_disable_interrupts (adc_w_b_instance_ctrl_t * p_instance_ctrl)
{
    adc_w_b_extended_cfg_t const     * p_extend  = (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;
    const adc_w_b_channels_isr_cfg_t * p_isr_cfg = p_extend->p_channels_isr_cfg;

    /* Disable scan end IRQ */
    r_adc_w_b_irq_disable(p_instance_ctrl->p_cfg->scan_end_irq);

    for (uint8_t i = 0; i < ADC_W_B_MAX_NUM_CHANNELS; i++)
    {
        /* Disable Upper Threshold IRQ */
        r_adc_w_b_irq_disable(p_isr_cfg->compare_window_u_irq_ch[i]);

        /* Disable Lower Threshold IRQ */
        r_adc_w_b_irq_disable(p_isr_cfg->compare_window_l_irq_ch[i]);

        /* Disable Within Threshold IRQ */
        r_adc_w_b_irq_disable(p_isr_cfg->compare_window_w_irq_ch[i]);
    }
}

/***********************************************************************************************************************
 * @brief Enable all configured adc_w_b thresholds interrupts
 * @param p_instance_ctrl - pointer to adc_w_b instance control structure
 * @return None
 **********************************************************************************************************************/
static void r_adc_w_b_enable_interrupts (adc_w_b_instance_ctrl_t * p_instance_ctrl)
{
    adc_w_b_extended_cfg_t const     * p_extend  = (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;
    const adc_w_b_channels_isr_cfg_t * p_isr_cfg = p_extend->p_channels_isr_cfg;

    for (uint8_t i = 0; i < ADC_W_B_MAX_NUM_CHANNELS; i++)
    {
        /* Enable Upper Threshold IRQ */
        r_adc_w_b_irq_enable(p_instance_ctrl, p_isr_cfg->compare_window_u_irq_ch[i],
                             p_isr_cfg->compare_window_u_ipl_ch[i]);

        /* Enable Lower Threshold IRQ */
        r_adc_w_b_irq_enable(p_instance_ctrl, p_isr_cfg->compare_window_l_irq_ch[i],
                             p_isr_cfg->compare_window_l_ipl_ch[i]);

        /* Enable Within Threshold IRQ */
        r_adc_w_b_irq_enable(p_instance_ctrl, p_isr_cfg->compare_window_w_irq_ch[i],
                             p_isr_cfg->compare_window_w_ipl_ch[i]);
    }
}

/***********************************************************************************************************************
 * @brief Common ISR processing wrapper.
 * @param p_instance_ctrl - pointer to adc_w_b instance control structure
 * @param event           -  ISR event to process
 * @param group_mask      - ADC groups related to ISR event
 * @param channel_mask    - ADC channels related to ISR event
 * @param channel         - ADC channel related to event
 * @return None
 **********************************************************************************************************************/
static void adc_w_b_isr_handler (adc_ctrl_t * const     p_instance_ctrl,
                                 adc_event_t            event,
                                 adc_group_mask_t       group_mask,
                                 adc_w_b_channel_mask_t channel_mask,
                                 adc_channel_t          channel)
{
    adc_w_b_instance_ctrl_t * p_ctrl = (adc_w_b_instance_ctrl_t *) p_instance_ctrl;

    if (p_ctrl->p_callback)
    {
        adc_callback_args_t args;
        args.event        = event;
        args.channel      = channel;
        args.channel_mask = (uint64_t) channel_mask;
        args.group_mask   = group_mask;
        args.p_context    = p_ctrl->p_context;

        adc_w_b_call_callback(p_ctrl, &args);
    }
}

/***********************************************************************************************************************
 * @brief Helper function to enable configured interrupts
 * @param p_instance_ctrl - pointer to adc_w_b instance control structure
 * @param irq             - Configured interrupt vector table allocation
 * @param ipl             - Configured interrupt priority level
 * @return None
 **********************************************************************************************************************/
static void r_adc_w_b_irq_enable (adc_w_b_instance_ctrl_t * p_instance_ctrl, IRQn_Type irq, uint8_t ipl)
{
    if ((0 <= irq) && (BSP_IRQ_DISABLED != ipl))
    {
        R_BSP_IrqCfgEnable(irq, ipl, p_instance_ctrl);
    }
}

/*******************************************************************************************************************//**
 * Disables and clears context for the requested IRQ.
 *
 * @param[in]  irq  IRQ to disable
 **********************************************************************************************************************/
static void r_adc_w_b_irq_disable (IRQn_Type irq)
{
    if (0 <= irq)
    {
        R_BSP_IrqDisable(irq);
        R_FSP_IsrContextSet(irq, NULL);
    }
}

/***********************************************************************************************************************
 * @brief Common ISR callback wrapper. Manages callback argument memory and security context.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_args -  Pointer to callback arguments
 * @return None
 **********************************************************************************************************************/
static void adc_w_b_call_callback (adc_w_b_instance_ctrl_t * p_ctrl, adc_callback_args_t * p_args)
{
    adc_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    adc_callback_args_t * p_args_memory = p_ctrl->p_callback_memory;
    if (NULL == p_args_memory)
    {
        /* Use provided args struct on stack */
        p_args_memory = p_args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested interrupt. */
        args = *p_args_memory;

        /* Copy the stacked args to callback memory */
        *p_args_memory = *p_args;
    }

#if BSP_TZ_SECURE_BUILD

    /* p_callback can point to a secure function or a non-secure function. */
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* If p_callback is secure, then the project does not need to change security state. */
        p_ctrl->p_callback(p_args_memory);
    }
    else
    {
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
        adc_w_b_prv_ns_callback p_callback = (adc_w_b_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args_memory);
    }

#else

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
    p_ctrl->p_callback(p_args_memory);
#endif

    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

/*******************************************************************************************************************//**
 * Clears interrupt flag and calls a callback to notify application of the event.
 *
 * @param[in]  event                   Event that triggered the ISR
 **********************************************************************************************************************/
static void r_adc_w_b_scan_end_common_isr (adc_event_t event)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type                      irq             = R_FSP_CurrentIrqGet();
    adc_w_b_instance_ctrl_t      * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    adc_w_b_extended_cfg_t const * p_extend        =
        (adc_w_b_extended_cfg_t const *) p_instance_ctrl->p_cfg->p_extend;
    adc_w_b_scan_cfg_t const * p_scan_cfg = &p_instance_ctrl->scan_cfg;

    /* Clear the BSP IRQ Flag     */
    R_BSP_IrqStatusClear(irq);

    p_instance_ctrl->p_reg->ADC_IRQ_STAT_REG_b.ADC_IRQ_STAT = ADC_ADC_IRQ_STAT_REG_ADC_IRQ_STAT_Msk;

    adc_callback_args_t args;
    args.event = event;

    /* Initialize the unit to 0.  It is not used in this implementation. */
    args.unit = 0;

    adc_mode_t adc_mode        = p_instance_ctrl->p_cfg->mode;
    bool       group_scan_mode = ADC_W_B_IS_GROUP_MODE(adc_mode);

    if (group_scan_mode)
    {
        args.group_mask   = p_scan_cfg->group_mask;
        args.channel      = ADC_CHANNEL_NONE;
        args.channel_mask = ADC_W_B_MASK_CHANNEL_OFF;

        /* Drain the FIFO and cache per-channel results for use by R_ADC_W_B_Read. */
        adc_group_mask_t mask          = p_scan_cfg->group_mask;
        uint8_t          fifo_elements = (uint8_t) __builtin_popcount(mask);
        adc_channel_t    buf_ch[ADC_W_B_FIFO_STAGE_COUNT];
        memset(buf_ch, ADC_CHANNEL_NONE, sizeof(buf_ch));
        r_adc_w_b_mask_to_channels(mask, buf_ch);

        for (uint8_t i = 0; i < fifo_elements; i++)
        {
            uint16_t data = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG;
            if (buf_ch[i] < BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS)
            {
                p_instance_ctrl->adc_channel_results[buf_ch[i]] = data;
            }
        }
    }
    else
    {
        args.group_mask = ADC_GROUP_MASK_NONE;
        args.channel    = p_scan_cfg->channel_input_p;
        uint16_t data = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG;

        uint32_t ch_p_cache_index = (uint32_t) args.channel;
        if (ch_p_cache_index >= BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS)
        {
            ch_p_cache_index = ADC_CHANNEL_0;
        }

        p_instance_ctrl->adc_channel_results[ch_p_cache_index] = data;

        if (ADC_W_B_INPUT_DIFFERENTIAL == p_extend->input_signal)
        {
            adc_channel_t ch_n = p_scan_cfg->channel_input_n;

            args.channel_mask = (1U << (uint32_t) args.channel) | (1U << (uint32_t) ch_n);
        }
        else
        {
            args.channel_mask = 1U << (uint32_t) args.channel;
        }
    }

    /* Populate the context field. */
    args.p_context = p_instance_ctrl->p_context;

    /* If a callback was provided, call it with the argument */
    if (NULL != p_instance_ctrl->p_callback)
    {
        adc_w_b_call_callback(p_instance_ctrl, &args);
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Common isr related with Group Mode Channels 1-7.
 *
 * @param[in]  channel                   Group Channel
 **********************************************************************************************************************/
static void adc_w_b_group_common_isr (adc_channel_t channel)
{
    FSP_CONTEXT_SAVE;

    IRQn_Type                 irq    = R_FSP_CurrentIrqGet();
    adc_w_b_instance_ctrl_t * p_ctrl = (adc_w_b_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    adc_w_b_extended_cfg_t const * p_extend = (adc_w_b_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;
    adc_event_t event = ADC_EVENT_WINDOW_COMPARE_WITHIN;

    const adc_w_b_channels_isr_cfg_t * p_group_cfg = p_extend->p_channels_isr_cfg;

    if (irq == p_group_cfg->compare_window_u_irq_ch[channel])
    {
        event = ADC_EVENT_WINDOW_COMPARE_UPPER;
    }
    else if (irq == p_group_cfg->compare_window_l_irq_ch[channel])
    {
        event = ADC_EVENT_WINDOW_COMPARE_LOWER;
    }
    else
    {
        // do nothing
    }

    adc_w_b_isr_handler(p_ctrl, event, p_ctrl->scan_cfg.group_mask, ADC_W_B_MASK_CHANNEL_OFF, channel);

    R_BSP_IrqStatusClear(irq);

    FSP_CONTEXT_RESTORE;
}

/***********************************************************************************************************************
 * @brief Configures ADC input signal type, continuous mode, oversampling, startup, store delay and reference voltage.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 **********************************************************************************************************************/
static void r_adc_w_b_open_operation_mode (adc_w_b_instance_ctrl_t * p_ctrl)
{
    adc_w_b_extended_cfg_t const * p_extend = (adc_w_b_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    FSP_MEM_SET_MASKED(0x40400264UL, 0x3800UL, 0x3800UL);

    uint32_t adc_cont = ((ADC_MODE_CONTINUOUS_SCAN == p_ctrl->p_cfg->mode) ||
                         (ADC_MODE_GROUP_CONTINUOUS_SCAN == p_ctrl->p_cfg->mode) ?
                         ADC_W_B_CONT_SCAN : ADC_W_B_SINGLE_SCAN);

    uint32_t tmp = p_ctrl->p_reg->ADC_CTRL_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_CONT, tmp, adc_cont);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_SE, tmp, p_extend->input_signal);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_STARTUP_DELAY, tmp, 0xff);
    p_ctrl->p_reg->ADC_CTRL_REG = tmp;

    /* Selects the reference voltage */
    p_ctrl->p_reg->ADC_CTRL2_REG_b.ADC_REF_EXT = p_extend->vref_control;

    /* Set oversampling ratio (ADC_CONV_NRS): N_CONV = 2^NRS averages per conversion (Table 127). */
    p_ctrl->p_reg->ADC_CTRL_REG_b.ADC_CONV_NRS = (uint8_t) p_extend->nrs & ADC_W_B_3_BITS_MASK;
}

/***********************************************************************************************************************
 * @brief Configures ADC sampling options.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_scan_cfg - pointer to the scan configuration being applied
 * @retval FSP_SUCCESS              Sampling configured.
 * @retval FSP_ERR_ASSERTION        An input argument is invalid.
 **********************************************************************************************************************/
static fsp_err_t r_adc_w_b_cfg_sampling (adc_w_b_instance_ctrl_t * p_ctrl, adc_w_b_scan_cfg_t const * const p_scan_cfg)
{
    fsp_err_t err = FSP_SUCCESS;
    adc_w_b_extended_cfg_t const * p_extend = (adc_w_b_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(p_extend->samples_interval_time > 0, FSP_ERR_INVALID_STATE);
#endif

    uint32_t tmp = p_ctrl->p_reg->ADC_CTRL_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL_REG, ADC_SAMPLE_TIME, tmp, p_extend->sample_time);
    p_ctrl->p_reg->ADC_CTRL_REG = tmp;

    p_ctrl->p_reg->ADC_INTERVAL_REG_b.ADC_INTERVAL = p_extend->samples_interval_time &
                                                     ADC_ADC_INTERVAL_REG_ADC_INTERVAL_Msk;

    p_ctrl->p_reg->ADC_CTRL3_REG_b.ADC_CHOP = p_scan_cfg->chopper_mode ? 1U : 0U;

    return err;
}

/***********************************************************************************************************************
 * @brief Helper function to convert a group mask into an array of channel numbers.
 *
 * @param[in]  group_mask  The bitmask representing the selected channels.
 * @param[out] buf         Buffer to store the resulting channel numbers.
 **********************************************************************************************************************/
static void r_adc_w_b_mask_to_channels (adc_group_mask_t group_mask, adc_channel_t * buf)
{
    uint8_t bit_index = 0;
    uint8_t i         = 0;
    while (group_mask)
    {
        if (group_mask & 0x1U)
        {
            buf[bit_index] = (adc_channel_t) i;
            bit_index++;
        }

        group_mask >>= 0x1U;
        i++;
    }
}

/***********************************************************************************************************************
 * @brief Selects adc positive input channel. Used only at scan mode.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_scan_cfg - pointer to adc_w_b scan configuration structure
 **********************************************************************************************************************/
static void r_adc_w_b_channel_p_selection (adc_w_b_instance_ctrl_t * const  p_ctrl,
                                           adc_w_b_scan_cfg_t const * const p_scan_cfg)
{
    adc_channel_t ch_p = p_scan_cfg->channel_input_p;
    p_ctrl->p_reg->ADC_CTRL2_REG_b.ADC_INP = ch_p;
}

/***********************************************************************************************************************
 * @brief Selects adc negative input channel. Used only at scan mode.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_scan_cfg - pointer to adc_w_b scan configuration structure
 **********************************************************************************************************************/
static void r_adc_w_b_channel_n_selection (adc_w_b_instance_ctrl_t * const  p_ctrl,
                                           adc_w_b_scan_cfg_t const * const p_scan_cfg)
{
    adc_channel_t ch_n = p_scan_cfg->channel_input_n;
    p_ctrl->p_reg->ADC_CTRL2_REG_b.ADC_INN = (uint32_t) ch_n & 0x7U;
}

/***********************************************************************************************************************
 * @brief Enables the related adc channels indicated by the group_mask. Used only group scan mode.
 * Selects if circular buffer could be overwritten and configures the compare thresholds.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_scan_cfg - pointer to adc_w_b scan configuration structure
 **********************************************************************************************************************/
static fsp_err_t r_adc_w_b_cfg_group_scan (adc_w_b_instance_ctrl_t * const  p_ctrl,
                                           adc_w_b_scan_cfg_t const * const p_scan_cfg)
{
    fsp_err_t              err        = FSP_SUCCESS;
    adc_group_mask_t const group_mask = p_scan_cfg->group_mask;

#if ADC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ERROR_RETURN(group_mask < ADC_GROUP_MASK_8, FSP_ERR_INVALID_CHANNEL);
#endif

    if (NULL != p_ctrl->p_cfg->p_callback)
    {
        r_adc_w_b_enable_interrupts(p_ctrl);
    }

    p_ctrl->p_reg->ADC_SCAN_MODE_REG =
        (uint32_t) (group_mask | (p_scan_cfg->override_buf << ADC_ADC_SCAN_MODE_REG_ADC_SCAN_BUFFER_MODE_Pos));

    for (uint8_t i = 0; i < ADC_W_B_MAX_NUM_CHANNELS; i++)
    {
        p_ctrl->p_reg->ADC_CMP_LO_THR_REG[i] = p_scan_cfg->compare_trhs[i].compare_low_thr;
        p_ctrl->p_reg->ADC_CMP_HI_THR_REG[i] = p_scan_cfg->compare_trhs[i].compare_high_thr;
    }

    return err;
}

/***********************************************************************************************************************
 * @brief Configures the adc for scan mode. Selects the related channels and configures the compare thresholds.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 * @param p_scan_cfg - pointer to adc_w_b scan configuration structure
 **********************************************************************************************************************/
static void r_adc_w_b_cfg_scan (adc_w_b_instance_ctrl_t * const p_ctrl, adc_w_b_scan_cfg_t const * const p_scan_cfg)
{
    adc_w_b_extended_cfg_t const     * p_extend  = (adc_w_b_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;
    const adc_w_b_channels_isr_cfg_t * p_isr_cfg = p_extend->p_channels_isr_cfg;
    adc_channel_t ch_p = p_scan_cfg->channel_input_p;

    if (NULL != p_ctrl->p_cfg->p_callback)
    {
        r_adc_w_b_irq_enable(p_ctrl,
                             p_isr_cfg->compare_window_u_irq_ch[ADC_CHANNEL_0],
                             p_isr_cfg->compare_window_u_ipl_ch[ADC_CHANNEL_0]);
        r_adc_w_b_irq_enable(p_ctrl,
                             p_isr_cfg->compare_window_l_irq_ch[ADC_CHANNEL_0],
                             p_isr_cfg->compare_window_l_ipl_ch[ADC_CHANNEL_0]);
        r_adc_w_b_irq_enable(p_ctrl,
                             p_isr_cfg->compare_window_w_irq_ch[ADC_CHANNEL_0],
                             p_isr_cfg->compare_window_w_ipl_ch[ADC_CHANNEL_0]);
    }

    r_adc_w_b_channel_p_selection(p_ctrl, p_scan_cfg);

    ch_p = ADC_CHANNEL_0;
    p_ctrl->p_reg->ADC_CMP_LO_THR_REG[ch_p] = p_scan_cfg->compare_trhs[ch_p].compare_low_thr;
    p_ctrl->p_reg->ADC_CMP_HI_THR_REG[ch_p] = p_scan_cfg->compare_trhs[ch_p].compare_high_thr;

    if (ADC_W_B_INPUT_DIFFERENTIAL == p_extend->input_signal)
    {
        adc_channel_t ch_n = p_scan_cfg->channel_input_n;
        r_adc_w_b_channel_n_selection(p_ctrl, p_scan_cfg);
        p_ctrl->p_reg->ADC_CMP_LO_THR_REG[ch_n] = p_scan_cfg->compare_trhs[ch_n].compare_low_thr;
        p_ctrl->p_reg->ADC_CMP_HI_THR_REG[ch_n] = p_scan_cfg->compare_trhs[ch_n].compare_high_thr;
    }
}

/***********************************************************************************************************************
 * @brief Calibration routine for single ended signal.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 **********************************************************************************************************************/
static uint16_t r_adc_w_b_single_ended_calibration (adc_w_b_instance_ctrl_t * const p_ctrl)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

    uint16_t calibration_res = 0;

    uint32_t adc_off_p;
    uint32_t adc_off_n;

    uint32_t temp;

    /* Reset the offset trim registers to default values before calibration. */
    temp = p_instance_ctrl->p_reg->ADC_TRIM_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFP, temp, ADC_W_B_OFFSET_RESET);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFN, temp, ADC_W_B_OFFSET_RESET);
    p_instance_ctrl->p_reg->ADC_TRIM_REG = temp;

    /* Mute the ADC input and set the sign bit to 0 for the first measurement. */
    temp = p_instance_ctrl->p_reg->ADC_CTRL3_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_MUTE, temp, 1);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_SIGN, temp, 0);
    p_instance_ctrl->p_reg->ADC_CTRL3_REG = temp;

    /* Enable the ADC and wait for it to become ready. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN = 1;
    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL_REG_b.ADC_EN, 0x1);

    /* Start the first conversion and wait for completion. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 1;
    FSP_HARDWARE_REGISTER_WAIT(p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START, 0x0);

    /* Calculate the positive offset based on the result relative to mid-scale (0x8000). */
    adc_off_p = (p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT - ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE) >> 4;

    /* Set the sign bit to 1 for the second measurement and start conversion. */
    p_instance_ctrl->p_reg->ADC_CTRL3_REG_b.ADC_SIGN = 1;
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 1;

    FSP_HARDWARE_REGISTER_WAIT(p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START, 0x0);

    /* Calculate the negative offset and apply the calculated trim values to the registers. */
    adc_off_n = (p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT - ADC_W_B_SINGLE_ENDED_RESULT_MID_SCALE) >> 4;
    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFP = (ADC_W_B_OFFSET_RESET - 2 * adc_off_p) &
                                                      ADC_ADC_TRIM_REG_ADC_OFFP_Msk;
    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFN = (ADC_W_B_OFFSET_RESET - 2 * adc_off_n) &
                                                      ADC_W_B_12_BITS_MASK;

    calibration_res = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT;

    return calibration_res;
}

/***********************************************************************************************************************
 * @brief Calibration routine for differential signal.
 * @param p_ctrl - pointer to adc_w_b instance control structure
 **********************************************************************************************************************/
static uint16_t r_adc_w_b_differential_calibration (adc_w_b_instance_ctrl_t * const p_ctrl)
{
    adc_w_b_instance_ctrl_t * p_instance_ctrl = (adc_w_b_instance_ctrl_t *) p_ctrl;

    uint16_t calibration_res = 0;

    int32_t adc_off_p;
    int32_t adc_off_n;

    uint32_t temp;

    /* Reset the offset trim registers to default values before calibration. */
    temp = p_instance_ctrl->p_reg->ADC_TRIM_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFP, temp, ADC_W_B_OFFSET_RESET);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_TRIM_REG, ADC_OFFN, temp, ADC_W_B_OFFSET_RESET);
    p_instance_ctrl->p_reg->ADC_TRIM_REG = temp;

    /* Mute the ADC input and set the sign bit to 0 for the first measurement. */
    temp = p_instance_ctrl->p_reg->ADC_CTRL3_REG;
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_MUTE, temp, 1);
    FSP_REG_VAR_FIELD_SET(ADC, ADC_CTRL3_REG, ADC_SIGN, temp, 0);
    p_instance_ctrl->p_reg->ADC_CTRL3_REG = temp;

    /* Enable the ADC and wait for it to become ready. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_EN = 1;
    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL_REG_b.ADC_EN, 0x1);

    /* Start the first conversion and wait for completion. */
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 1;
    FSP_HARDWARE_REGISTER_WAIT(p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START, 0x0);

    /* Calculate the positive offset from the signed result. */
    adc_off_p = ((int32_t) (int16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT) >> 4;

    /* Set the sign bit to 1 for the second measurement and start conversion. */
    p_instance_ctrl->p_reg->ADC_CTRL3_REG_b.ADC_SIGN = 1;
    p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 1;

    FSP_HARDWARE_REGISTER_WAIT(p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START, 0x0);

    /* Calculate the negative offset and apply the calculated trim values to the registers. */
    adc_off_n = ((int32_t) (int16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT) >> 4;

    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFP = (uint32_t) ((int32_t) ADC_W_B_OFFSET_RESET - adc_off_p) &
                                                      ADC_ADC_TRIM_REG_ADC_OFFP_Msk;
    p_instance_ctrl->p_reg->ADC_TRIM_REG_b.ADC_OFFN = (uint32_t) ((int32_t) ADC_W_B_OFFSET_RESET - adc_off_n) &
                                                      ADC_W_B_12_BITS_MASK;

    calibration_res = (uint16_t) p_instance_ctrl->p_reg->ADC_RESULT_REG_b.ADC_RESULT;

    return calibration_res;
}

/***********************************************************************************************************************
 * @brief Helper function - Force stop ADC operation
 * @param p_instance_ctrl - Pointer to adc_w_b instance configuration
 * @return None
 **********************************************************************************************************************/
static void r_adc_w_b_force_stop (adc_w_b_instance_ctrl_t * p_instance_ctrl)
{
    if ((ADC_MODE_CONTINUOUS_SCAN == p_instance_ctrl->p_cfg->mode) ||
        (ADC_MODE_GROUP_CONTINUOUS_SCAN == p_instance_ctrl->p_cfg->mode))
    {
        p_instance_ctrl->p_reg->ADC_CTRL_REG &=
            ~((1U << ADC_ADC_CTRL_REG_ADC_START_Pos) | (1U << ADC_ADC_CTRL_REG_ADC_CONT_Pos));
    }
    else
    {
        p_instance_ctrl->p_reg->ADC_CTRL_REG_b.ADC_START = 0U;
    }

    FSP_HARDWARE_REGISTER_WAIT(ADC->ADC_CTRL_REG_b.ADC_START, 0x0);
}

/***********************************************************************************************************************
 * Interrupt Service Routines
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * @brief Calibration end ISR, used both for scan mode and group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_scan_end_isr (void)
{
    r_adc_w_b_scan_end_common_isr(ADC_EVENT_SCAN_COMPLETE);
}

/***********************************************************************************************************************
 * @brief Window compare isr, used for scan mode thresholds interupts and group channel 0 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr0_isr (void)
{
    FSP_CONTEXT_SAVE;

    IRQn_Type                      irq        = R_FSP_CurrentIrqGet();
    adc_w_b_instance_ctrl_t      * p_ctrl     = (adc_w_b_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    adc_w_b_extended_cfg_t const * p_extend   = (adc_w_b_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;
    adc_w_b_scan_cfg_t const     * p_scan_cfg = &p_ctrl->scan_cfg;

    adc_event_t   event = ADC_EVENT_WINDOW_COMPARE_WITHIN;
    uint32_t      group_mask;
    uint32_t      channel_mask;
    adc_channel_t channel;

    const adc_w_b_channels_isr_cfg_t * p_group_cfg = p_extend->p_channels_isr_cfg;

    if (irq == p_group_cfg->compare_window_u_irq_ch[ADC_CHANNEL_0])
    {
        event = ADC_EVENT_WINDOW_COMPARE_UPPER;
    }
    else if (irq == p_group_cfg->compare_window_l_irq_ch[ADC_CHANNEL_0])
    {
        event = ADC_EVENT_WINDOW_COMPARE_LOWER;
    }
    else
    {
        // do nothing
    }

    if (ADC_W_B_IS_GROUP_MODE(p_ctrl->p_cfg->mode))
    {
        /* Group mode Channel 0 */
        group_mask   = p_scan_cfg->group_mask;
        channel      = ADC_CHANNEL_0;
        channel_mask = ADC_W_B_MASK_CHANNEL_OFF;
    }
    else
    {
        /* Standard scan mode */
        group_mask = ADC_GROUP_MASK_NONE;
        channel    = p_scan_cfg->channel_input_p;

        if (ADC_W_B_INPUT_DIFFERENTIAL == p_extend->input_signal)
        {
            adc_channel_t ch_n = p_scan_cfg->channel_input_n;
            channel_mask = (1U << (uint32_t) channel) | (1U << (uint32_t) ch_n);
        }
        else
        {
            channel_mask = 1U << (uint32_t) channel;
        }
    }

    adc_w_b_isr_handler(p_ctrl, event, (adc_group_mask_t) group_mask, (adc_w_b_channel_mask_t) channel_mask, channel);

    R_BSP_IrqStatusClear(irq);

    FSP_CONTEXT_RESTORE;
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 1 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr1_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_1);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 2 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr2_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_2);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 3 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr3_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_3);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 4 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr4_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_4);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 5 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr5_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_5);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 6 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr6_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_6);
}

/***********************************************************************************************************************
 * @brief Window compare isr for Channel 7 at group scan mode
 * @param  None
 * @return None
 **********************************************************************************************************************/
void adc_w_b_cmr7_isr (void)
{
    adc_w_b_group_common_isr(ADC_CHANNEL_7);
}
