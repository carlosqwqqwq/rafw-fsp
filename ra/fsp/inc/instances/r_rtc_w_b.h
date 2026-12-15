/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_RTC_W_B_H
#define R_RTC_W_B_H

/*******************************************************************************************************************//**
 * @addtogroup RTC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rtc_api.h"
#include "r_rtc_w_b_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** ELC task upon ELC event. */
typedef enum e_rtc_w_b_elc_task
{
    RTC_W_B_ELC_TASK_CAPTURE           = 0x00, ///< ELC event will trigger a capture in RTC.
    RTC_W_B_ELC_TASK_START             = 0x01, ///< ELC event will Start RTC.
    RTC_W_B_ELC_TASK_STOP              = 0x02, ///< ELC event will Stop RTC.
    RTC_W_B_ELC_TASK_TOGGLE_START_STOP = 0x03, ///< ELC event will Start or Stop RTC based on its current state.
    RTC_W_B_ELC_TASK_DISABLED          = 0xFF, ///< ELC will not trigger RTC.
} rtc_w_b_elc_task_t;

/** RTC_W_B extended configuration .*/
typedef struct st_rtc_w_b_extended_cfg
{
    //! RTC keep flag.

    /*!
     * Configure RTC to keep or reset its time-related registers after an RTC SW reset.
     * When true, the time and calendar registers and any other registers which directly
     * affect or are affected by the time and calendar registers are NOT reset when RTC software
     * reset is applied. When false, the RTC software reset will reset every register except the
     * keep RTC and control registers.
     */
    bool               keep_rtc_reg;
    uint32_t           lp_clk_freq_hz;    ///< Actual frequency of the selected RTC clock source.
    rtc_w_b_elc_task_t elc_evt_task;      ///< Task to be performed upon ELC event.
    bool               capture_overwrite; ///< Overwrite captured timestamps before read.
    uint8_t            irq_interval;      ///< Number of captures that generate a capture interrupt in continuous mode.
    uint8_t            capture_ipl;       ///< Time Capture interrupt priority.
    IRQn_Type          capture_irq;       ///< Time Capture interrupt vector.
} rtc_w_b_extended_cfg_t;

/** Channel control block. DO NOT INITIALIZE. Initialization occurs when @ref rtc_api_t::open is called */
typedef struct st_rtc_w_b_ctrl
{
    uint32_t          open;                     ///< Whether or not driver is open.
    const rtc_cfg_t * p_cfg;                    ///< Pointer to initial configurations.

    void (* p_callback)(rtc_callback_args_t *); ///< Pointer to callback that is called when a rtc_event_t occurs.
    rtc_callback_args_t * p_callback_memory;    ///< Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.

    void * p_context;                           ///< Pointer to context to be passed into callback function.
} rtc_w_b_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const rtc_api_t g_rtc_on_rtc_w_b;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_Open(rtc_ctrl_t * const p_ctrl, rtc_cfg_t const * const p_cfg);
fsp_err_t R_RTC_W_B_Close(rtc_ctrl_t * const p_ctrl);
fsp_err_t R_RTC_W_B_ClockSourceSet(rtc_ctrl_t * const p_ctrl);
fsp_err_t R_RTC_W_B_CalendarTimeSet(rtc_ctrl_t * const p_ctrl, rtc_time_t * const p_time);
fsp_err_t R_RTC_W_B_CalendarTimeGet(rtc_ctrl_t * const p_ctrl, rtc_time_t * const p_time);
fsp_err_t R_RTC_W_B_CalendarAlarmSet(rtc_ctrl_t * const p_ctrl, rtc_alarm_time_t * const p_alarm);
fsp_err_t R_RTC_W_B_CalendarAlarmGet(rtc_ctrl_t * const p_ctrl, rtc_alarm_time_t * const p_alarm);
fsp_err_t R_RTC_W_B_PeriodicIrqRateSet(rtc_ctrl_t * const p_ctrl, rtc_periodic_irq_select_t const rate);
fsp_err_t R_RTC_W_B_ErrorAdjustmentSet(rtc_ctrl_t * const p_ctrl, rtc_error_adjustment_cfg_t const * const err_adj_cfg);
fsp_err_t R_RTC_W_B_InfoGet(rtc_ctrl_t * const p_ctrl, rtc_info_t * const p_rtc_info);
fsp_err_t R_RTC_W_B_PDCEventConfig(rtc_ctrl_t * const p_ctrl, uint16_t pdc_evt_period);
fsp_err_t R_RTC_W_B_MotorEventConfig(rtc_ctrl_t * const p_ctrl, uint16_t motor_evt_period);
fsp_err_t R_RTC_W_B_CallbackSet(rtc_ctrl_t * const          p_ctrl,
                                void (                    * p_callback)(rtc_callback_args_t *),
                                void * const                p_context,
                                rtc_callback_args_t * const p_callback_memory);
fsp_err_t R_RTC_W_B_TimeCaptureSet(rtc_ctrl_t * const p_ctrl, rtc_time_capture_t * const p_time_capture);
fsp_err_t R_RTC_W_B_TimeCaptureGet(rtc_ctrl_t * const p_ctrl, rtc_time_capture_t * const p_time_capture);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* R_RTC_W_B_H */

/*******************************************************************************************************************//**
 * @} (end addtogroup RTC_W_B)
 **********************************************************************************************************************/
