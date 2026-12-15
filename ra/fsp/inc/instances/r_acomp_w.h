/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_ACOMP_W_H
#define R_ACOMP_W_H

/*******************************************************************************************************************//**
 * @addtogroup ACOMP_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_comparator_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define ACOMP_W_VREF_SCALER_MAX          (63U)
#define ACOMP_W_DEFAULT_SETTLING_TIME    (0x3FU)

/*********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum
{
    ACOMP_W_REFERENCE_GND             = 0, /// 0V comparator reference
    ACOMP_W_REFERENCE_INTERNAL_FIXED  = 1, /// Fixed internal comparator reference at 0.8V
    ACOMP_W_REFERENCE_INTERNAL_SCALED = 2, /// Internal comparator reference adjusted by vref_scaler
    ACOMP_W_REFERENCE_GPIO            = 3, /// External comparator reference ADC_REF
    ACOMP_W_REFERENCE_ACOMP_IN0       = 4, /// Reference to ACOMP_IN0 (also ADC0)
    ACOMP_W_REFERENCE_ACOMP_IN5       = 5, /// Reference to ACOMP_IN5 (also ADC5)
    ACOMP_W_REFERENCE_ACOMP_IN2       = 6, /// Reference to ACOMP_IN2 (also ADC2)
    ACOMP_W_REFERENCE_ACOMP_IN1       = 7, /// Reference to ACOMP_IN1 (also ADC1)
} acomp_w_reference_t;

typedef enum
{
    ACOMP_W_INPUT_ACOMP_IN0 = 0,       /// Reference to ACOMP_IN0 (also ADC0)
    ACOMP_W_INPUT_ACOMP_IN1 = 1,       /// Reference to ACOMP_IN1 (also ADC1)
    ACOMP_W_INPUT_ACOMP_IN2 = 2,       /// Reference to ACOMP_IN2 (also ADC2)
    ACOMP_W_INPUT_ACOMP_IN3 = 3,       /// Reference to ACOMP_IN3 (also ADC3)
    ACOMP_W_INPUT_ACOMP_IN4 = 4,       /// Reference to ACOMP_IN4 (also ADC4)
    ACOMP_W_INPUT_ACOMP_IN5 = 5,       /// Reference to ACOMP_IN5 (also ADC5)
    ACOMP_W_INPUT_ACOMP_IN6 = 6,       /// Reference to ACOMP_IN6 (also ADC6)
    ACOMP_W_INPUT_ACOMP_IN7 = 7,       /// Reference to ACOMP_IN7 (also ADC7)
} acomp_w_input_t;

/* ACOMP_W extended configuration */
typedef struct
{
    acomp_w_reference_t reference_voltage; /// Analog comparator Voltage reference
    uint8_t             settling_time;     /// Settling time for acomp in us + 1
    acomp_w_input_t     gpio_channel;      /// Multiplexed gpio input channels
    uint8_t             vref_scaler;       /// Analog comparator voltage reference scaler (vref = 12.5mV + N * 25mV | 12.5mV - 1.5875mV)
} acomp_w_extended_cfg_t;

/* Channel instance control block. DO NOT INITIALIZE.  Initialization occurs in @ref comparator_api_t::open. */
typedef struct st_acomp_w_instance_ctrl
{
    uint32_t                 open;                 // Used to determine if channel control block is in use
    const comparator_cfg_t * p_cfg;                // Pointer to initial configurations
    bool                     output_enabled;       // 0: output disabled, 1: output enabled
    comparator_callback_args_t * p_callback_memory; // TrustZone: Non-secure callback memory location
} acomp_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const comparator_api_t g_comparator_on_acomp_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_ACOMP_W_Open(comparator_ctrl_t * const p_ctrl, comparator_cfg_t const * const p_cfg);
fsp_err_t R_ACOMP_W_OutputEnable(comparator_ctrl_t * const p_ctrl);
fsp_err_t R_ACOMP_W_InfoGet(comparator_ctrl_t * const p_ctrl, comparator_info_t * const p_info);
fsp_err_t R_ACOMP_W_StatusGet(comparator_ctrl_t * const p_ctrl, comparator_status_t * const p_status);
fsp_err_t R_ACOMP_W_Close(comparator_ctrl_t * const p_ctrl);
fsp_err_t R_ACOMP_W_PowerModeSet(comparator_ctrl_t * const p_ctrl, bool const lp_mode);

/*******************************************************************************************************************//**
 * @} (end defgroup ACOMP_W)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_ACOMP_W_H
