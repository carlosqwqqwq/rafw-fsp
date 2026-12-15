/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_ADC_W_B_H
#define R_ADC_W_B_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_adc_w_b_cfg.h"
#include "r_adc_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/*******************************************************************************************************************//**
 * @addtogroup ADC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define ADC_W_B_MAX_NUM_CHANNELS    (BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** ADC input mode. */
typedef enum e_adc_w_b_input_mode
{
    ADC_W_B_INPUT_DIFFERENTIAL = 0,    ///< Differential mode
    ADC_W_B_INPUT_SINGLE_ENDED,        ///< Single ended mode
} adc_w_b_input_mode_t;

/** Indexer for channels inputs used to non group mode. */
typedef enum e_adc_w_b_channel_mask
{
    ADC_W_B_MASK_CHANNEL_OFF = (0U),       ///< No channels selected
    ADC_W_B_MASK_CHANNEL_0   = (1U << 0U), ///< Channel 0 mask
    ADC_W_B_MASK_CHANNEL_1   = (1U << 1U), ///< Channel 1 mask
    ADC_W_B_MASK_CHANNEL_2   = (1U << 2U), ///< Channel 2 mask
    ADC_W_B_MASK_CHANNEL_3   = (1U << 3U), ///< Channel 3 mask
    ADC_W_B_MASK_CHANNEL_4   = (1U << 4U), ///< Channel 4 mask
    ADC_W_B_MASK_CHANNEL_5   = (1U << 5U), ///< Channel 5 mask
    ADC_W_B_MASK_CHANNEL_6   = (1U << 6U), ///< Channel 6 mask
    ADC_W_B_MASK_CHANNEL_7   = (1U << 7U), ///< Channel 7 mask
} adc_w_b_channel_mask_t;

/* VREF configuration options. */
typedef enum e_adc_w_b_vref_control
{
    ADC_W_B_VREF_CONTROL_INTERNAL = 0, ///< Internal reference voltage
    ADC_W_B_VREF_CONTROL_EXTERNAL,     ///< External reference voltage from P0[17]
} adc_w_b_vref_control_t;

/** ADC comparison settings */
typedef struct st_adc_w_b_compare_cfg
{
    uint16_t compare_low_thr;          ///< Specify the low threshold
    uint16_t compare_high_thr;         ///< Specify the high threshold
} adc_w_b_compare_cfg_t;

/** Specify the desired attenuation level on Vbat */
typedef enum e_adc_w_b_attenuation_lvl
{
    ADC_W_B_ATTENUATOR_400X,           ///< Enabling 4X attenuator (input voltages up to 5.75 V allowed)
    ADC_W_B_ATTENUATOR_200X,           ///< Enabling 2X attenuator (input voltages up to 3 V allowed)
    ADC_W_B_ATTENUATOR_133X,           ///< Enabling 1.33X attenuator (input voltages up to 2 V allowed)
    ADC_W_B_ATTENUATOR_300X            ///< Enabling 3X attenuator (input voltages up to 4.5 V allowed)
} adc_w_b_attenuation_lvl_t;

/** ADC_W_B active channels configuration */
typedef struct st_adc_w_b_scan_cfg
{
    bool                      override_buf;    ///< Select if data in circular buffer can be overwritten
    adc_group_mask_t          group_mask;      ///< Specify the used channels at group scan mode.
    adc_channel_t             channel_input_p; ///< ADC positive input selection
    adc_channel_t             channel_input_n; ///< ADC negative input selection
    adc_w_b_attenuation_lvl_t vbat_attenuator; ///< Attenuation level on Vbat
    bool                      enable_dma;      ///< Enable/disable DMA functionality

    /** Comparison settings for group channels (active channels at ADC_SCAN_MODE_REG)
     * compare_trhs[0] is used for rails and non group measurements */
    adc_w_b_compare_cfg_t compare_trhs[ADC_W_B_MAX_NUM_CHANNELS];
    bool chopper_mode;                         ///< Enable/disable chopper mode
    bool sign_change;                          ///< Enable/disable conversion with opposite sign at input and output
    bool mute_input;                           ///< Enable/disable ADC mute
} adc_w_b_scan_cfg_t;

/** ADC ISR configuration structure */
typedef struct st_adc_w_b_group_ch_isr_cfg
{
    uint8_t compare_window_u_ipl_ch[ADC_W_B_MAX_NUM_CHANNELS];   ///< ADC Compare Channel Upper threshold exceed IPL
    uint8_t compare_window_l_ipl_ch[ADC_W_B_MAX_NUM_CHANNELS];   ///< ADC Compare Channel Lower threshold exceed IPL
    uint8_t compare_window_w_ipl_ch[ADC_W_B_MAX_NUM_CHANNELS];   ///< ADC Compare Channel within threshold limits IPL

    IRQn_Type compare_window_u_irq_ch[ADC_W_B_MAX_NUM_CHANNELS]; ///< ADC Compare Channel Upper threshold exceed IRQ
    IRQn_Type compare_window_l_irq_ch[ADC_W_B_MAX_NUM_CHANNELS]; ///< ADC Compare Channel Lower threshold exceed IRQ
    IRQn_Type compare_window_w_irq_ch[ADC_W_B_MAX_NUM_CHANNELS]; ///< ADC Compare Channel within threshold limits IRQ
} adc_w_b_channels_isr_cfg_t;

/** ADC FIFO data type */
typedef struct st_adc_w_b_fifo_data
{
    uint16_t      data;                ///< Conversion Data.
    adc_channel_t channel : 7;         ///< Channel number for data.
} adc_w_b_fifo_data_t;

/** ADC FIFO Read data structure */
typedef struct st_adc_w_b_fifo_read
{
    uint8_t             count;         ///< Number of valid FIFO data read
    adc_w_b_fifo_data_t fifo_data[8];  ///< FIFO data
} adc_w_b_fifo_read_t;

/** Specify the duration of the sample period in adc clock cycles */
typedef enum e_adc_w_b_sample_period
{
    ADC_W_B_2_ADC_CLK = 0,
    ADC_W_B_8_ADC_CLK,
    ADC_W_B_16_ADC_CLK,
    ADC_W_B_24_ADC_CLK,
    ADC_W_B_32_ADC_CLK,
    ADC_W_B_40_ADC_CLK,
    ADC_W_B_48_ADC_CLK,
    ADC_W_B_56_ADC_CLK,
    ADC_W_B_64_ADC_CLK,
    ADC_W_B_72_ADC_CLK,
    ADC_W_B_80_ADC_CLK,
    ADC_W_B_88_ADC_CLK,
    ADC_W_B_96_ADC_CLK,
    ADC_W_B_104_ADC_CLK,
    ADC_W_B_112_ADC_CLK,
    ADC_W_B_120_ADC_CLK,
} adc_w_b_sample_period_t;

/** Number of averages per conversion (ADC_CONV_NRS). N_CONV = 2^NRS.
 * ENOB values are from RA6B1 datasheet Table 127. */
typedef enum e_adc_w_b_nrs
{
    ADC_W_B_NRS_0 = 0,                 ///< SE >8b / DIFF >9b, 1 sample (2 if ADC_CHOP)
    ADC_W_B_NRS_1 = 1,                 ///< SE/DIFF >9b, 2 samples
    ADC_W_B_NRS_2 = 2,                 ///< SE >9b / DIFF >10b, 4 samples
    ADC_W_B_NRS_3 = 3,                 ///< SE >9b / DIFF >10b, 8 samples
    ADC_W_B_NRS_4 = 4,                 ///< SE/DIFF >10b, 16 samples
    ADC_W_B_NRS_5 = 5,                 ///< SE/DIFF >10b, 32 samples
    ADC_W_B_NRS_6 = 6,                 ///< SE/DIFF >10b, 64 samples
    ADC_W_B_NRS_7 = 7,                 ///< SE/DIFF >10b, 128 samples
} adc_w_b_nrs_t;

/** Extended configuration structure for ADC. */
typedef struct st_adc_w_b_extended_cfg
{
    adc_w_b_input_mode_t    input_signal;                  ///< Select between single or differential mode
    adc_w_b_nrs_t           nrs;                           ///< Number of samples averaged per conversion (2^nrs). Higher values reduce noise and improve effective resolution at the cost of conversion time. See adc_w_b_nrs_t for ENOB values.
    adc_w_b_sample_period_t sample_time;                   ///< Specify the duration of the sample period
    uint32_t                samples_interval_time;         ///< Interval between consecutive conversions in continuous and group scan modes, in 125 ns steps (max ~262 ms). Must be greater than or equal to the total ADC conversion time: N_CHANNELS x 2^nrs x (T_SAMPLE + 250 ns).
    adc_w_b_vref_control_t  vref_control;                  ///< VREF configuration options

    const adc_w_b_channels_isr_cfg_t * p_channels_isr_cfg; ///< Pointer to channels ISR configuration
} adc_w_b_extended_cfg_t;

/** ADC_W_B instance control block. DO NOT INITIALIZE.  Initialized in @ref adc_api_t::open(). */
typedef struct
{
    ADC_Type        * p_reg;                    ///< Base register for this ADC
    adc_cfg_t const * p_cfg;                    ///< Pointer to configuration structure.
    uint32_t          opened;                   ///< Boolean to verify that the ADC has been initialized
    uint32_t          initialized;              ///< ADC is fully configured and ready for scanning

    adc_w_b_scan_cfg_t scan_cfg;                ///< Scan configuration for the ADC_W_B instance

    void (* p_callback)(adc_callback_args_t *); ///< Pointer to callback that is called when an adc_event_t occurs.
    adc_callback_args_t * p_callback_memory;    ///< Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.

    /* Pointer to context to be passed into callback function */
    void * p_context;

    uint16_t adc_channel_results[BSP_FEATURE_ADC_W_B_MAX_NUM_CHANNELS]; ///< Cached per-channel conversion results (group scan mode)
} adc_w_b_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Interface Structure for user access */
extern const adc_api_t g_adc_on_adc_w_b;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_ADC_W_B_Open(adc_ctrl_t * p_ctrl, adc_cfg_t const * const p_cfg);
fsp_err_t R_ADC_W_B_ScanCfg(adc_ctrl_t * p_ctrl, void const * const p_scan_cfg);
fsp_err_t R_ADC_W_B_InfoGet(adc_ctrl_t * p_ctrl, adc_info_t * p_adc_info);
fsp_err_t R_ADC_W_B_ScanStart(adc_ctrl_t * p_ctrl);
fsp_err_t R_ADC_W_B_ScanGroupStart(adc_ctrl_t * p_ctrl, adc_group_mask_t group_mask);
fsp_err_t R_ADC_W_B_ScanStop(adc_ctrl_t * p_ctrl);
fsp_err_t R_ADC_W_B_StatusGet(adc_ctrl_t * p_ctrl, adc_status_t * p_status);
fsp_err_t R_ADC_W_B_FifoRead(adc_ctrl_t * p_ctrl, adc_group_mask_t const group_mask,
                             adc_w_b_fifo_read_t * const p_data);
fsp_err_t R_ADC_W_B_Read(adc_ctrl_t * p_ctrl, adc_channel_t const reg_id, uint16_t * const p_data);
fsp_err_t R_ADC_W_B_Read32(adc_ctrl_t * p_ctrl, adc_channel_t const reg_id, uint32_t * const p_data);
fsp_err_t R_ADC_W_B_Close(adc_ctrl_t * p_ctrl);
fsp_err_t R_ADC_W_B_OffsetSet(adc_ctrl_t * const p_ctrl, adc_channel_t const reg_id, int32_t offset);
fsp_err_t R_ADC_W_B_Calibrate(adc_ctrl_t * const p_ctrl, void const * p_extend);
fsp_err_t R_ADC_W_B_CallbackSet(adc_ctrl_t * const          p_api_ctrl,
                                void (                    * p_callback)(adc_callback_args_t *),
                                void * const                p_context,
                                adc_callback_args_t * const p_callback_memory);

/*******************************************************************************************************************//**
 * @} (end defgroup ADC_W_B)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
