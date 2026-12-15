/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rtc_w_b.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define RTC_W_B_MASK_LSB                           (0xF0)

/* Divisors and Multipliers. */
#define RTC_W_B_DIV_MUL_100                        (100)
#define RTC_W_B_DIV_400                            (400)
#define RTC_W_B_MUL_1000                           (1000)

#define RTC_W_B_FIRST_DAY_OF_A_MONTH               (1)

/* Month : valid range between 0 to 11.*/
#define RTC_W_B_MONTHS_VALUE_MAX                   (11)
#define RTC_W_B_LAST_DAY_OF_LEAP_FEB_MONTH         (29)

/* Year : valid range between 0 to 1099.*/
#define RTC_W_B_YEAR_VALUE_MAX                     (1099)

/* Seconds : valid range between 0 to 59.*/
#define RTC_W_B_SECONDS_VALUE_MAX                  (59)

/* Minute : valid range between 0 to 59. */
#define RTC_W_B_MINUTES_VALUE_MAX                  (59)

/* Hours : valid range between 0 to 23. */
#define RTC_W_B_HOURS_VALUE_MAX                    (23)

/* Macro definitions for February and March months. */
#define RTC_W_B_FEBRUARY_MONTH                     (1U)
#define RTC_W_B_MARCH_MONTH                        (2U)

/* As per HW manual, value of Month is between 1 to 12.
 * But as per C standards, tm_month is between 0 to 11.*/
#define RTC_W_B_TIME_H_MONTH_WDAY_OFFSET           (1)

/* As per HW manual, value of Year is between 1900 to 2999.
 * But as per C standards, tm_year is years since 1900.*/
#define RTC_W_B_TIME_H_YEAR_OFFSET                 (1900)

/* 24 hour mode.*/
#define RTC_W_B_24H_CLK                            (0)

/* Mask to retrieve hour, minutes & seconds */
#define RTC_W_B_HR_MIN_SEC_MASK                    (RTC_RTC_TIME_REG_RTC_TIME_S_U_Msk |  \
                                                    RTC_RTC_TIME_REG_RTC_TIME_S_T_Msk |  \
                                                    RTC_RTC_TIME_REG_RTC_TIME_M_U_Msk |  \
                                                    RTC_RTC_TIME_REG_RTC_TIME_M_T_Msk |  \
                                                    RTC_RTC_TIME_REG_RTC_TIME_HR_U_Msk | \
                                                    RTC_RTC_TIME_REG_RTC_TIME_HR_T_Msk)

/* Control register value to start/stop time and date count. */
#define RTC_W_B_START_COUNT                        (0)
#define RTC_W_B_STOP_COUNT                         (3)

/** "RTCW" in ASCII, used to determine if device is open. */
#define RTC_W_B_OPEN                               (0x52544357ULL)

#if defined(CRG_AON_CLK_RTCDIV_REG_RTC_DIV_DENOM_Pos)
 #define CRG_CLK_RTCDIV_REG                        CRG_AON->CLK_RTCDIV_REG
 #define CRG_CLK_RTCDIV_RESET_REQ_FIELD            CRG_AON->CLK_RTCDIV_REG_b.RTC_CTRL_RESET_REQ
 #define CRG_CLK_RTCDIV_ENABLE_FIELD               CRG_AON->CLK_RTCDIV_REG_b.RTC_DIV_ENABLE
 #define CRG_CLK_RTCDIV_DIV_INT_POS                CRG_AON_CLK_RTCDIV_REG_RTC_DIV_INT_Pos
#elif defined(CRG_TOP_CLK_RTCDIV_REG_RTC_DIV_DENOM_Pos)
 #define CRG_CLK_RTCDIV_REG                        CRG_TOP->CLK_RTCDIV_REG
 #define CRG_CLK_RTCDIV_RESET_REQ_FIELD            CRG_TOP->CLK_RTCDIV_REG_b.RTC_RESET_REQ
 #define CRG_CLK_RTCDIV_ENABLE_FIELD               CRG_TOP->CLK_RTCDIV_REG_b.RTC_DIV_ENABLE
 #define CRG_CLK_RTCDIV_DIV_INT_POS                CRG_TOP_CLK_RTCDIV_REG_RTC_DIV_INT_Pos
#endif

/* Masks for RTC interrupts. */
#define RTC_W_B_ALARM_INT_MASK                     (0x40UL)
#define RTC_W_B_ALL_INT_MASK                       (0x7FUL)

#define RTC_W_B_PERIOD_INT_MASK                    (0x3FUL)
#define RTC_W_B_DAY_MASK                           (RTC_RTC_CALENDAR_REG_RTC_CAL_DAY_Msk)

/* Masks for RTC capture sources. */
#define RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_MASK      (RTC_RTC_CAP_CTRL_REG_RTC_CH_0_TRIG_SEL_Msk >> \
                                                    RTC_RTC_CAP_CTRL_REG_RTC_CH_0_TRIG_SEL_Pos)
#define RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_OFFSET    (3U)

/* XTAL32K can only be running if the subclock crystal is populated. */
#if BSP_FEATURE_CGC_HAS_SOSC && BSP_CLOCK_CFG_SUBCLOCK_POPULATED
 #define RTC_W_B_PRV_XTALK_IS_ENABLED()    bsp_clock_xtalk_is_enabled()
#else
 #define RTC_W_B_PRV_XTALK_IS_ENABLED()    (false)
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * rtc_w_b_prv_ns_callback)(rtc_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile rtc_w_b_prv_ns_callback)(rtc_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static uint8_t            r_rtc_w_b_dec_to_bcd(uint8_t to_convert);
static void               r_rtc_w_b_conf_clock_source(rtc_clock_source_t clock_source, uint32_t lp_clk_freq_hz);
static rtc_clock_source_t r_rtc_w_b_clock_source_resolve(rtc_clock_source_t clock_source);
static void               r_rtc_w_b_software_reset(void);
static void               r_rtc_w_b_config_rtc_interrupts(rtc_w_b_instance_ctrl_t * const p_ctrl,
                                                          rtc_cfg_t const * const         p_cfg);
static void r_rtc_w_b_read_date_time(rtc_time_t * p_time, uint8_t channel);
static void r_rtc_w_b_call_callback(rtc_w_b_instance_ctrl_t * p_ctrl, rtc_event_t event);

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_rtc_w_b_time_and_date_validate(rtc_time_t * const p_time);
static fsp_err_t r_rtc_w_b_time_validate(rtc_time_t * const p_time);
static fsp_err_t r_rtc_w_b_date_validate(rtc_time_t * const p_time);
static fsp_err_t r_rtc_w_b_alarm_time_and_date_validate(rtc_alarm_time_t * const p_alarm);
static fsp_err_t r_rtc_w_b_alarm_time_validate(rtc_alarm_time_t * const p_alarm);
static fsp_err_t r_rtc_w_b_alarm_date_validate(rtc_alarm_time_t * const p_alarm);
static fsp_err_t r_rtc_w_b_month_and_year_validate(uint32_t year, uint32_t month);
static fsp_err_t r_rtc_w_b_monthday_validate(uint32_t   day_of_month,
                                             uint32_t * num_days_month,
                                             uint32_t   month,
                                             uint32_t   year);

#endif

/* ISR function prototype. */
void rtc_w_b_event_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/
#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE

/* Number of days in each months start from January to December */
static const uint8_t g_days_in_months[12] = {31U, 28U, 31U, 30U, 31U, 30U, 31U, 31U, 30U, 31U, 30U, 31U};
#endif

/** RTC Implementation of Real Time Clock  */
const rtc_api_t g_rtc_on_rtc_w_b =
{
    .open               = R_RTC_W_B_Open,
    .close              = R_RTC_W_B_Close,
    .clockSourceSet     = R_RTC_W_B_ClockSourceSet,
    .calendarTimeGet    = R_RTC_W_B_CalendarTimeGet,
    .calendarTimeSet    = R_RTC_W_B_CalendarTimeSet,
    .calendarAlarmGet   = R_RTC_W_B_CalendarAlarmGet,
    .calendarAlarmSet   = R_RTC_W_B_CalendarAlarmSet,
    .periodicIrqRateSet = R_RTC_W_B_PeriodicIrqRateSet,
    .infoGet            = R_RTC_W_B_InfoGet,
    .errorAdjustmentSet = R_RTC_W_B_ErrorAdjustmentSet,
    .callbackSet        = R_RTC_W_B_CallbackSet,
    .timeCaptureSet     = R_RTC_W_B_TimeCaptureSet,
    .timeCaptureGet     = R_RTC_W_B_TimeCaptureGet,
};

/*******************************************************************************************************************//**
 * @addtogroup RTC_W_B
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Opens and configures the RTC driver module. Implements @ref rtc_api_t::open.
 * Configuration includes clock source, retainability of RTC registers and interrupt callback function.
 * The RTC clock source is selected by rtc_cfg_t::clock_source, independently of the Low-Power clock. The selected
 * oscillator must be enabled before calling this function. RTC_CLOCK_SOURCE_LP_CLK (the value of a zero-initialized
 * clock_source) selects the oscillator used as Low-Power clock at the time of this call; the RTC does not follow
 * later changes of the Low-Power clock.
 *
 * Example:
 * @snippet r_rtc_w_b_example.c R_RTC_W_B_Open
 *
 * @param[in] p_ctrl                     Pointer to the instance control structure.
 * @param[in] p_cfg                      Pointer to configuration structure.
 *
 * @retval FSP_SUCCESS                   Initialization was successful and RTC has started.
 * @retval FSP_ERR_ASSERTION             Invalid p_ctrl or p_cfg pointer.
 * @retval FSP_ERR_ALREADY_OPEN          Module is already open.
 * @retval FSP_ERR_INVALID_ARGUMENT      Invalid RTC clock source selected.
 * @retval FSP_ERR_INVALID_HW_CONDITION  The selected RTC clock source is not enabled, or RTC_CLOCK_SOURCE_LP_CLK is
 *                                       selected and the Low-Power clock is neither RCX nor XTAL32K.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_Open (rtc_ctrl_t * const p_ctrl, rtc_cfg_t const * const p_cfg)
{
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    fsp_err_t                 err             = FSP_SUCCESS;

    /* Parameter checking */
#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(RTC_W_B_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);

    FSP_ERROR_RETURN((RTC_CLOCK_SOURCE_LP_CLK == p_cfg->clock_source) ||
                     (RTC_CLOCK_SOURCE_RCX == p_cfg->clock_source) ||
                     (RTC_CLOCK_SOURCE_XTAL32K == p_cfg->clock_source),
                     FSP_ERR_INVALID_ARGUMENT);

    /* Only RCX and XTAL32K can clock the RTC, also when the LP clock is used as RTC clock source. */
    rtc_clock_source_t const clock_source = r_rtc_w_b_clock_source_resolve(p_cfg->clock_source);
    FSP_ERROR_RETURN((RTC_CLOCK_SOURCE_RCX == clock_source) || (RTC_CLOCK_SOURCE_XTAL32K == clock_source),
                     FSP_ERR_INVALID_HW_CONDITION);
    FSP_ERROR_RETURN((RTC_CLOCK_SOURCE_RCX == clock_source) ? bsp_clock_rcx_is_enabled() :
                     RTC_W_B_PRV_XTALK_IS_ENABLED(),
                     FSP_ERR_INVALID_HW_CONDITION);
#endif

    /* Save the module's configuration. */
    p_instance_ctrl->p_cfg = p_cfg;

    p_instance_ctrl->p_callback        = p_cfg->p_callback;
    p_instance_ctrl->p_context         = p_cfg->p_context;
    p_instance_ctrl->p_callback_memory = NULL;

    rtc_w_b_extended_cfg_t const * p_extend = p_instance_ctrl->p_cfg->p_extend;

    /* Select the RTC clock source and set the pre-scaler for the 100Hz RTC granularity. */
    r_rtc_w_b_conf_clock_source(r_rtc_w_b_clock_source_resolve(p_cfg->clock_source), p_extend->lp_clk_freq_hz);

    /* Configure Interrupt priorities and context. */
    r_rtc_w_b_config_rtc_interrupts(p_instance_ctrl, p_cfg);

    /* 24hour mode support. */
    RTC->RTC_HOUR_MODE_REG = RTC_W_B_24H_CLK;

    /* Configure registers' retainability. */
    RTC->RTC_KEEP_RTC_REG = p_extend->keep_rtc_reg;

#if (!BSP_FEATURE_ELC_MISSING)

    /* Configure RTC's functionality on ELC event. */
    if (p_extend->elc_evt_task != RTC_W_B_ELC_TASK_DISABLED)
    {
        RTC->RTC_ELC_SEL_TASK_REG = p_extend->elc_evt_task;
    }
#endif

#if BSP_FEATURE_RTC_CAPTURE_CHANNELS
 #if defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk)
    CRG_AON->HIBERN_CTRL_REG |= CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk;
 #endif

 #if defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_21_IE_Msk)
    CRG_AON->HIBERN_CTRL_REG |= CRG_AON_HIBERN_CTRL_REG_WKUP_P0_21_IE_Msk;
 #endif
#endif

    /* Mark driver as open by initializing it to "RTC" in its ASCII equivalent. */
    p_instance_ctrl->open = RTC_W_B_OPEN;

    return err;
}

/*******************************************************************************************************************//**
 * Close the RTC driver.
 * Implements @ref rtc_api_t::close
 *
 * @param[in] p_ctrl            Pointer to the instance control structure.
 *
 * @retval FSP_SUCCESS          De-Initialization was successful and RTC driver closed.
 * @retval FSP_ERR_ASSERTION    Invalid p_ctrl.
 * @retval FSP_ERR_NOT_OPEN     Driver not open already for close.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_Close (rtc_ctrl_t * const p_ctrl)
{
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    rtc_w_b_extended_cfg_t  * p_extend        = (rtc_w_b_extended_cfg_t *) p_instance_ctrl->p_cfg->p_extend;

    /* Parameter checking. */
#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Clear Alarm, Periodic & Capture Interrupts. */
    RTC->RTC_INTERRUPT_DISABLE_REG = RTC_W_B_ALL_INT_MASK;
    if (p_instance_ctrl->p_cfg->periodic_irq >= 0)
    {
        R_BSP_IrqDisable(p_instance_ctrl->p_cfg->periodic_irq);
        R_FSP_IsrContextSet(p_instance_ctrl->p_cfg->periodic_irq, NULL);
    }

    if (p_instance_ctrl->p_cfg->alarm_irq >= 0)
    {
        R_BSP_IrqDisable(p_instance_ctrl->p_cfg->alarm_irq);
        R_FSP_IsrContextSet(p_instance_ctrl->p_cfg->alarm_irq, NULL);
    }

    if (p_extend->capture_irq >= 0)
    {
        R_BSP_IrqDisable(p_extend->capture_irq);
        R_FSP_IsrContextSet(p_extend->capture_irq, NULL);
    }

    /* Stop counting. */
    RTC->RTC_CONTROL_REG = RTC_W_B_STOP_COUNT;

    /* Disable capture & ELC tasks by selecting Capture as the task upon ELC event
     * & then clear the capture configuration register. */
#if (!BSP_FEATURE_ELC_MISSING)
    RTC->RTC_ELC_SEL_TASK_REG = 0U;
#endif
#if BSP_FEATURE_RTC_CAPTURE_CHANNELS
    RTC->RTC_CAP_CTRL_REG = 0U;

 #if defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk)
    CRG_AON->HIBERN_CTRL_REG &= ~CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk;
 #endif

 #if defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_21_IE_Msk)
    CRG_AON->HIBERN_CTRL_REG &= ~CRG_AON_HIBERN_CTRL_REG_WKUP_P0_21_IE_Msk;
 #endif
#endif

    p_instance_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Sets the RTC clock source.
 *
 * Implements @ref rtc_api_t::clockSourceSet.
 *
 * @param[in] p_ctrl                 Pointer to the instance control structure.
 *
 * @retval FSP_ERR_UNSUPPORTED       Clock source is selected by rtc_cfg_t::clock_source and applied by R_RTC_W_B_Open.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_ClockSourceSet (rtc_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Set the calendar time.
 *
 * Implements @ref rtc_api_t::calendarTimeSet.
 *
 * @param[in] p_ctrl                Pointer to the instance control structure.
 * @param[in] p_time                Pointer to the date and time structure to be set.
 *
 * @note p_time must point to writable RAM; do not place it in non-volatile memory or an MPU write-protected region,
 * as it may be modified during validation.
 *
 * @retval FSP_SUCCESS              Calendar time set operation was successful.
 * @retval FSP_ERR_ASSERTION        Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN         Driver not open already for operation.
 * @retval FSP_ERR_INVALID_ARGUMENT Invalid time parameter field.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_CalendarTimeSet (rtc_ctrl_t * const p_ctrl, rtc_time_t * const p_time)
{
    fsp_err_t err = FSP_SUCCESS;

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_time);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);

    /* Verify the seconds, minutes, hours, year ,day of the week, day of the month, month and year are valid values */
    FSP_ERROR_RETURN(FSP_SUCCESS == r_rtc_w_b_time_and_date_validate(p_time), FSP_ERR_INVALID_ARGUMENT);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    RTC->RTC_CONTROL_REG = RTC_W_B_STOP_COUNT;

    /* Set the year, month, day of the week, ... */
    uint32_t time_bcd;
    time_bcd  = 0x0;
    time_bcd += ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_time->tm_sec) << RTC_RTC_TIME_REG_RTC_TIME_S_U_Pos);
    time_bcd += ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_time->tm_min) << RTC_RTC_TIME_REG_RTC_TIME_M_U_Pos);
    time_bcd += ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_time->tm_hour) << RTC_RTC_TIME_REG_RTC_TIME_HR_U_Pos);

    uint32_t date_bcd;

    /* Add 1 to match with HW register. 1 = Sunday */
    date_bcd = (uint32_t) (p_time->tm_wday + RTC_W_B_TIME_H_MONTH_WDAY_OFFSET);

    /* Add 1 to match with HW register. */
    date_bcd +=
        ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) (p_time->tm_mon + RTC_W_B_TIME_H_MONTH_WDAY_OFFSET)) <<
            RTC_RTC_CALENDAR_REG_RTC_CAL_M_U_Pos);
    date_bcd += ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_time->tm_mday) << RTC_RTC_CALENDAR_REG_RTC_CAL_D_U_Pos);

    /* Add 1900 to match with HW register. */
    uint16_t year = (uint16_t) (p_time->tm_year) + RTC_W_B_TIME_H_YEAR_OFFSET;
    date_bcd +=
        ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) (year % RTC_W_B_DIV_MUL_100)) <<
            RTC_RTC_CALENDAR_REG_RTC_CAL_Y_U_Pos);
    date_bcd +=
        ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) (year / RTC_W_B_DIV_MUL_100)) <<
            RTC_RTC_CALENDAR_REG_RTC_CAL_C_U_Pos);

    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;

    RTC->RTC_TIME_REG     = time_bcd;
    RTC->RTC_CALENDAR_REG = date_bcd;

    FSP_CRITICAL_SECTION_EXIT;

    RTC->RTC_CONTROL_REG = RTC_W_B_START_COUNT;

    return err;
}

/*******************************************************************************************************************//**
 * Get the calendar time.
 *
 * Implements @ref rtc_api_t::calendarTimeGet
 *
 * @param[in]  p_ctrl               Pointer to the instance control structure.
 * @param[out] p_time               Provided pointer to the date and time structure.
 *
 * @retval FSP_SUCCESS              Calendar time get operation was successful.
 * @retval FSP_ERR_ASSERTION        Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN         Driver not open already for operation.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_CalendarTimeGet (rtc_ctrl_t * const p_ctrl, rtc_time_t * const p_time)
{
#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_time);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    r_rtc_w_b_read_date_time(p_time, 0);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the calendar alarm time.
 *
 * Implements @ref rtc_api_t::calendarAlarmSet.
 *
 * @pre The calendar counter must be running before the alarm can be set.
 *
 * @param[in] p_ctrl                Pointer to the instance control structure.
 * @param[in] p_alarm               Pointer to alarm setting structure.
 *
 * @retval FSP_SUCCESS              Calendar alarm time set operation was successful.
 * @retval FSP_ERR_INVALID_ARGUMENT Invalid time parameter field.
 * @retval FSP_ERR_ASSERTION        Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN         Driver not open already for operation.
 * @retval FSP_ERR_IRQ_BSP_DISABLED User IRQ parameter not valid.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_CalendarAlarmSet (rtc_ctrl_t * const p_ctrl, rtc_alarm_time_t * const p_alarm)
{
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_alarm);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(p_instance_ctrl->p_cfg->alarm_irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);

    /* Verify the seconds, minutes, hours, day of the month and month are valid values */
    FSP_ERROR_RETURN(FSP_SUCCESS == r_rtc_w_b_alarm_time_and_date_validate(p_alarm), FSP_ERR_INVALID_ARGUMENT);
#endif

    IRQn_Type alarm_irq = p_instance_ctrl->p_cfg->alarm_irq;

    /* Disable the alarm interrupt request. */
    R_BSP_IrqDisable(alarm_irq);
    RTC->RTC_INTERRUPT_DISABLE_REG = RTC_W_B_ALARM_INT_MASK;
    RTC->RTC_ALARM_ENABLE_REG      = 0x0;

    /* Set alarm time. */
    uint32_t alarm_time_bcd = 0x0;

    if (p_alarm->sec_match)
    {
        alarm_time_bcd +=
            ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_alarm->time.tm_sec) <<
                RTC_RTC_TIME_ALARM_REG_RTC_TIME_S_U_Pos);
    }

    if (p_alarm->min_match)
    {
        alarm_time_bcd +=
            ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_alarm->time.tm_min) <<
                RTC_RTC_TIME_ALARM_REG_RTC_TIME_M_U_Pos);
    }

    if (p_alarm->hour_match)
    {
        /* FSP forces 24hour mode. */
        alarm_time_bcd +=
            ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_alarm->time.tm_hour) <<
                RTC_RTC_TIME_ALARM_REG_RTC_TIME_HR_U_Pos);
    }

    RTC->RTC_TIME_ALARM_REG = alarm_time_bcd;

    /* Set alarm date. */
    uint32_t alarm_clndr_bcd = 0x0;
    if (p_alarm->mon_match)
    {
        alarm_clndr_bcd =
            ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) (p_alarm->time.tm_mon + RTC_W_B_TIME_H_MONTH_WDAY_OFFSET)) <<
                RTC_RTC_CALENDAR_ALARM_REG_RTC_CAL_M_U_Pos);
    }

    if (p_alarm->mday_match)
    {
        alarm_clndr_bcd +=
            ((uint32_t) r_rtc_w_b_dec_to_bcd((uint8_t) p_alarm->time.tm_mday) <<
                RTC_RTC_CALENDAR_ALARM_REG_RTC_CAL_D_U_Pos);
    }

    RTC->RTC_CALENDAR_ALARM_REG = alarm_clndr_bcd;

    uint8_t mask = 0x0;

    mask += (uint8_t) (p_alarm->sec_match << RTC_RTC_ALARM_ENABLE_REG_RTC_ALARM_SEC_EN_Pos);
    mask += (uint8_t) (p_alarm->min_match << RTC_RTC_ALARM_ENABLE_REG_RTC_ALARM_MIN_EN_Pos);
    mask += (uint8_t) (p_alarm->hour_match << RTC_RTC_ALARM_ENABLE_REG_RTC_ALARM_HOUR_EN_Pos);
    mask += (uint8_t) (p_alarm->mday_match << RTC_RTC_ALARM_ENABLE_REG_RTC_ALARM_DATE_EN_Pos);
    mask += (uint8_t) (p_alarm->mon_match << RTC_RTC_ALARM_ENABLE_REG_RTC_ALARM_MNTH_EN_Pos);

    RTC->RTC_ALARM_ENABLE_REG     = mask;
    RTC->RTC_INTERRUPT_ENABLE_REG = RTC_W_B_ALARM_INT_MASK;
    R_BSP_IrqEnable(alarm_irq);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the calendar alarm time.
 *
 * Implements @ref rtc_api_t::calendarAlarmGet
 *
 * @param[in]  p_ctrl            Pointer to the instance control structure.
 * @param[out] p_alarm           Provided pointer to alarm structure.
 *
 * @retval FSP_SUCCESS           Calendar alarm time get operation was successful.
 * @retval FSP_ERR_ASSERTION     Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN      Driver not open already for operation.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_CalendarAlarmGet (rtc_ctrl_t * const p_ctrl, rtc_alarm_time_t * const p_alarm)
{
    fsp_err_t err = FSP_SUCCESS;

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_alarm);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    uint32_t time_bcd;

    time_bcd = RTC->RTC_TIME_ALARM_REG;

    p_alarm->time.tm_hour = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_HR_T, time_bcd) * 10 +
                                       FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_HR_U, time_bcd));
    p_alarm->time.tm_min = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_M_T, time_bcd) * 10 +
                                      FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_M_U, time_bcd));
    p_alarm->time.tm_sec = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_S_T, time_bcd) * 10 +
                                      FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_ALARM_REG, RTC_TIME_S_U, time_bcd));

    uint32_t date_bcd;

    date_bcd = RTC->RTC_CALENDAR_ALARM_REG;

    p_alarm->time.tm_mday = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_ALARM_REG, RTC_CAL_D_T, date_bcd) * 10 +
                                       FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_ALARM_REG, RTC_CAL_D_U, date_bcd));

    /* Subtract one from month to match with C time.h standards. */
    p_alarm->time.tm_mon = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_ALARM_REG, RTC_CAL_M_T, date_bcd) * 10 +
                                      FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_ALARM_REG, RTC_CAL_M_U,
                                                            date_bcd) - RTC_W_B_TIME_H_MONTH_WDAY_OFFSET);

    return err;
}

/*******************************************************************************************************************//**
 * Set the periodic interrupt rate and enable periodic interrupt. Periodic interrupts refer to the recurring
 * interrupts when a unit of time rolls over.
 *
 * Implements @ref rtc_api_t::periodicIrqRateSet
 *
 * @note To start the RTC @ref R_RTC_W_B_CalendarTimeSet must be called at least once.
 *
 * Example:
 * @snippet r_rtc_w_b_example.c R_RTC_W_B_PeriodicIrqRateSet
 *
 * @param[in] p_ctrl                 Pointer to the instance control structure.
 * @param[in] rate                   Periodic interrupt rate to be set.
 *
 * @retval FSP_SUCCESS               The periodic interrupt rate was successfully set.
 * @retval FSP_ERR_ASSERTION         Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN          Driver not open already for operation.
 * @retval FSP_ERR_IRQ_BSP_DISABLED  User IRQ parameter not valid.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_PeriodicIrqRateSet (rtc_ctrl_t * const p_ctrl, rtc_periodic_irq_select_t const rate)
{
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(p_instance_ctrl->p_cfg->periodic_irq >= 0, FSP_ERR_IRQ_BSP_DISABLED);
#endif

    fsp_err_t err = FSP_SUCCESS;

    /* Disable previous interrupts. */
    R_BSP_IrqDisable(p_instance_ctrl->p_cfg->periodic_irq);
    RTC->RTC_INTERRUPT_DISABLE_REG = RTC_W_B_PERIOD_INT_MASK;

    /* Clear pending interrupts. */
    (void) RTC->RTC_EVENT_FLAGS_REG;

    /* Rate will be in fact the enabling bitmask for the requested interrupt. */
    RTC->RTC_INTERRUPT_ENABLE_REG = rate;

    if (RTC_PERIODIC_IRQ_SELECT_DISABLE != rate)
    {
        R_BSP_IrqEnable(p_instance_ctrl->p_cfg->periodic_irq);
    }

    return err;
}

/*******************************************************************************************************************//**
 * Get RTC clock source and running status information and store it in provided pointer p_rtc_info
 *
 * Implements @ref rtc_api_t::infoGet
 *
 * The reported clock source is the oscillator actually clocking the RTC (RTC_CLOCK_SOURCE_RCX or
 * RTC_CLOCK_SOURCE_XTAL32K), even if the module was opened with RTC_CLOCK_SOURCE_LP_CLK.
 *
 * @param[in] p_ctrl            Pointer to the instance control structure.
 * @param[in] p_rtc_info        Provided pointer to information structure.
 *
 * @retval FSP_SUCCESS          Get information Successful.
 * @retval FSP_ERR_ASSERTION    Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN     Driver not open already for operation.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_InfoGet (rtc_ctrl_t * const p_ctrl, rtc_info_t * const p_rtc_info)
{
#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_rtc_info);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    p_rtc_info->clock_source = (rtc_clock_source_t) (CRG_AON->CLK_RTCDIV_REG_b.RTC_CLK_SEL);
    p_rtc_info->status       = (rtc_status_t) (RTC->RTC_CONTROL_REG_b.RTC_TIME_DISABLE ^ 1);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * This function sets time error adjustment
 *
 * @retval FSP_ERR_UNSUPPORTED          Time error adjustment functionality is not supported.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_ErrorAdjustmentSet (rtc_ctrl_t * const p_ctrl, rtc_error_adjustment_cfg_t const * const err_adj_cfg)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(err_adj_cfg);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 * Implements rtc_api_t::callbackSet
 *
 * @param[in] p_ctrl                     Pointer to instance control structure.
 * @param[in] p_callback                 Function pointer to the callback function.
 * @param[in] p_context                  Pointer to context to be passed into callback function.
 * @param[in] p_callback_memory          Pointer to non-secure memory for callback abort.
 *
 * @retval  FSP_SUCCESS                  Callback was successfully updated.
 * @retval  FSP_ERR_ASSERTION            Pointer to RTC control block is NULL or the RTC is not configured to use the
 *                                       internal clock.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_CallbackSet (rtc_ctrl_t * const          p_ctrl,
                                 void (                    * p_callback)(rtc_callback_args_t *),
                                 void * const                p_context,
                                 rtc_callback_args_t * const p_callback_memory)
{
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;

#if (RTC_W_B_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Store callback and context. */
#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    rtc_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                      CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);
#endif

    /* Store callback and context. */
#if BSP_TZ_SECURE_BUILD
    p_instance_ctrl->p_callback = callback_is_secure ? p_callback :
                                  (void (*)(rtc_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_instance_ctrl->p_callback = p_callback;
#endif
    p_instance_ctrl->p_context         = p_context;
    p_instance_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set time capture configuration for the provided channel.
 *
 * Implements @ref rtc_api_t::timeCaptureSet
 *
 * @retval FSP_SUCCESS                 Setting for Time capture was successful.
 * @retval FSP_ERR_ASSERTION           Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN            Driver does not open already for operation.
 * @retval FSP_ERR_INVALID_CHANNEL     Invalid input channel set.
 * @retval FSP_ERR_INVALID_MODE        Invalid channel selection for continuous mode or invalid ELC settings.
 * @retval FSP_ERR_UNSUPPORTED         Hardware does not support this feature.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_TimeCaptureSet (rtc_ctrl_t * const p_ctrl, rtc_time_capture_t * const p_time_capture)
{
#if BSP_FEATURE_RTC_CAPTURE_CHANNELS
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;

 #if (RTC_W_B_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_time_capture);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(BSP_FEATURE_RTC_CAPTURE_CHANNELS > p_time_capture->channel, FSP_ERR_INVALID_CHANNEL);
 #endif

    rtc_w_b_extended_cfg_t const * p_extend = p_instance_ctrl->p_cfg->p_extend;

    if (p_extend->capture_irq >= 0)
    {
        R_BSP_IrqDisable(p_extend->capture_irq);
    }

    uint32_t cap_ctrl_tmp = RTC->RTC_CAP_CTRL_REG;

    /* Get the current capturing mode. */
    rtc_time_capture_mode_t curr_mode =
        (rtc_time_capture_mode_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_CAP_CTRL_REG, RTC_TRIGGER_MODE, cap_ctrl_tmp)
                                   );

    /* If we are changing Capturing mode clear the previous capture configurations. */
    if (curr_mode != p_time_capture->mode)
    {
        cap_ctrl_tmp = 0;
    }

    /* Configure continuous mode specific settings. */
    if (RTC_TIME_CAPTURE_MODE_CONTINUOUS == p_time_capture->mode)
    {
        /* Verify that channel 0 is selected for Continuous mode. */
        FSP_ERROR_RETURN(0U == p_time_capture->channel, FSP_ERR_INVALID_MODE);

        /* Configure continuous mode's interrupt generation. */
        FSP_REG_VAR_FIELD_SET(RTC, RTC_CAP_CTRL_REG, RTC_CAP_IRQ_THRES, cap_ctrl_tmp, p_extend->irq_interval);
    }

    /* Configure interrupts. */
    if (p_extend->capture_irq >= 0)
    {
        /* Enable capture interrupt for the requested channel. */
        uint32_t cap_intr_tmp = RTC->RTC_CAP_INTERRUPT_MASK_REG;
        cap_intr_tmp &= ~(1U << p_time_capture->channel);
        RTC->RTC_CAP_INTERRUPT_MASK_REG = cap_intr_tmp;

        R_BSP_IrqEnable(p_extend->capture_irq);
    }

    /* Configure capturing sources. */
    if ((RTC_TIME_CAPTURE_SOURCE_PIN_RISING & p_time_capture->source) ||
        (RTC_TIME_CAPTURE_SOURCE_PIN_FALLING & p_time_capture->source))
    {
        /* Enable GPIO source in RTC_CAP_CTRL_REG. */
        cap_ctrl_tmp |= ((uint32_t) RTC_TIME_CAPTURE_SOURCE_PIN_RISING) << (RTC_RTC_CAP_CTRL_REG_RTC_CH_0_TRIG_SEL_Pos +
                                                                            RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_OFFSET *
                                                                            p_time_capture->channel);

        /* Specify the polarity of the current channel's GPIO in RTC_GPIO_POL_REG. */
        uint32_t tmp      = RTC->RTC_GPIO_POL_REG & (uint32_t) (~(1 << p_time_capture->channel));
        uint32_t polarity = ((p_time_capture->source & 2U) >> 1) ^ 1;
        tmp |= polarity << p_time_capture->channel;
        RTC->RTC_GPIO_POL_REG = tmp;
    }
    else
    {
        if (RTC_TIME_CAPTURE_SOURCE_ELC_EVENT & p_time_capture->source)
        {
            /* Verify that Capture has been configured as the RTC task on ELC event. */
            FSP_ERROR_RETURN(0U == RTC->RTC_ELC_SEL_TASK_REG_b.RTC_ELC_TASK, FSP_ERR_INVALID_MODE);
        }

        cap_ctrl_tmp |= ((uint32_t) p_time_capture->source) << (RTC_RTC_CAP_CTRL_REG_RTC_CH_0_TRIG_SEL_Pos +
                                                                RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_OFFSET *
                                                                p_time_capture->channel);
    }

    /* Configure the overwite option for all the capturing channels. */
    FSP_REG_VAR_FIELD_SET(RTC, RTC_CAP_CTRL_REG, RTC_CAP_OVERWRITE, cap_ctrl_tmp, p_extend->capture_overwrite);

    /* Configure the capturing mode. */
    FSP_REG_VAR_FIELD_SET(RTC, RTC_CAP_CTRL_REG, RTC_TRIGGER_MODE, cap_ctrl_tmp, p_time_capture->mode);

    /* Save the configuration. */
    RTC->RTC_CAP_CTRL_REG = cap_ctrl_tmp;

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_time_capture);

    return FSP_ERR_UNSUPPORTED;
#endif
}

/*******************************************************************************************************************//**
 * Get time capture value of the provided channel.
 *
 * Implements @ref rtc_api_t::timeCaptureGet
 *
 * @retval FSP_SUCCESS                 Get time capture successful.
 * @retval FSP_ERR_ASSERTION           Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN            Driver does not open already for operation.
 * @retval FSP_ERR_INVALID_CHANNEL     Invalid input channel get.
 * @retval FSP_ERR_INVALID_STATE       Invalid operation state.
 * @retval FSP_ERR_UNSUPPORTED         Hardware does not support this feature.
 **********************************************************************************************************************/
fsp_err_t R_RTC_W_B_TimeCaptureGet (rtc_ctrl_t * const p_ctrl, rtc_time_capture_t * const p_time_capture)
{
#if BSP_FEATURE_RTC_CAPTURE_CHANNELS
 #if (RTC_W_B_CFG_PARAM_CHECKING_ENABLE)
    rtc_w_b_instance_ctrl_t * p_instance_ctrl = (rtc_w_b_instance_ctrl_t *) p_ctrl;
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_time_capture);
    FSP_ERROR_RETURN(RTC_W_B_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(BSP_FEATURE_RTC_CAPTURE_CHANNELS > p_time_capture->channel, FSP_ERR_INVALID_CHANNEL);
 #else
    FSP_PARAMETER_NOT_USED(p_ctrl);
 #endif

    /* Get the current configuration of the capture functionality. */
    uint32_t cap_ctrl_tmp = RTC->RTC_CAP_CTRL_REG;

    /* Get the current capturing mode. */
    p_time_capture->mode = (rtc_time_capture_mode_t) FSP_REG_VAR_FIELD_GET(RTC,
                                                                           RTC_CAP_CTRL_REG,
                                                                           RTC_TRIGGER_MODE,
                                                                           cap_ctrl_tmp);

    if (RTC_TIME_CAPTURE_MODE_CONTINUOUS == p_time_capture->mode)
    {
        /* Verify that channel 0 is selected for Continuous mode. */
        FSP_ERROR_RETURN(0U == p_time_capture->channel, FSP_ERR_INVALID_STATE);
    }

    /* Get the enabled sources for the specified channel. */
    uint8_t channel_reg_offset = (uint8_t) (RTC_RTC_CAP_CTRL_REG_RTC_CH_0_TRIG_SEL_Pos +
                                            RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_OFFSET * p_time_capture->channel);
    uint32_t cap_src_tmp = (cap_ctrl_tmp >> channel_reg_offset) & (RTC_W_B_CAP_CTRL_REG_CH_TRIG_SEL_MASK);

    /* If GPIOs are used as triggering sources, check the polarity of the specified input channel. */
    if (cap_src_tmp & RTC_TIME_CAPTURE_SOURCE_PIN_RISING)
    {
        if (RTC->RTC_GPIO_POL_REG & (1U << p_time_capture->channel))
        {
            /* Polarity is Active Low, report the correct pin source type. */
            cap_src_tmp = (cap_src_tmp & (uint32_t) (~RTC_TIME_CAPTURE_SOURCE_PIN_RISING)) |
                          RTC_TIME_CAPTURE_SOURCE_PIN_FALLING;
        }
    }

    p_time_capture->source = (rtc_time_capture_source_t) cap_src_tmp;

    /* If the triggering sources are disabled return. */
    if (0 == cap_src_tmp)
    {
        return FSP_ERR_INVALID_STATE;
    }

    /* Read the captured value. */
    r_rtc_w_b_read_date_time(&p_time_capture->time, p_time_capture->channel + 1);

    return FSP_SUCCESS;
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_time_capture);

    return FSP_ERR_UNSUPPORTED;
#endif
}

/*******************************************************************************************************************//**
 * @} (end addtogroup RTC_W_B)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Convert decimal to BCD.
 *
 * @param[in] to_convert   Decimal Value to be converted.
 *
 * @retval Converted BCD value.
 **********************************************************************************************************************/
static uint8_t r_rtc_w_b_dec_to_bcd (uint8_t to_convert)
{
    return (uint8_t) ((((to_convert / (uint8_t) 10) << 4) & (uint8_t) RTC_W_B_MASK_LSB) | (to_convert % (uint8_t) 10));
}

/*******************************************************************************************************************//**
 * Resolve RTC_CLOCK_SOURCE_LP_CLK to the oscillator currently selected as Low-Power clock.
 *
 * LP_CLK_SEL uses the same encoding as RTC_CLK_SEL, so its value can be used as RTC clock source directly.
 *
 * @param[in] clock_source   Configured RTC clock source.
 *
 * @return RTC clock source to be written to RTC_CLK_SEL.
 **********************************************************************************************************************/
static rtc_clock_source_t r_rtc_w_b_clock_source_resolve (rtc_clock_source_t clock_source)
{
    return (RTC_CLOCK_SOURCE_LP_CLK == clock_source) ?
           (rtc_clock_source_t) CRG_TOP->CLK_CTRL_REG_b.LP_CLK_SEL : clock_source;
}

/*******************************************************************************************************************//**
 * Select the RTC clock source and configure the 100 Hz RTC granularity.
 *
 * The selected RTC clock source must be configured and enabled before calling this function.
 *
 * @param[in] clock_source   Selected RTC clock source.
 * @param[in] lp_clk_freq_hz Selected RTC clock source frequency in Hz.
 **********************************************************************************************************************/
static void r_rtc_w_b_conf_clock_source (rtc_clock_source_t clock_source, uint32_t lp_clk_freq_hz)
{
    uint32_t clk_rtc_div;
    uint32_t div_int  = lp_clk_freq_hz / RTC_W_B_DIV_MUL_100;
    uint32_t div_frac = 10 * (lp_clk_freq_hz - (div_int * RTC_W_B_DIV_MUL_100));
    clk_rtc_div  = div_frac;
    clk_rtc_div += div_int << CRG_CLK_RTCDIV_DIV_INT_POS;

    /* Setting RTC_CLK_SEL. */
    clk_rtc_div |= ((uint32_t) clock_source << CRG_AON_CLK_RTCDIV_REG_RTC_CLK_SEL_Pos) &
                   CRG_AON_CLK_RTCDIV_REG_RTC_CLK_SEL_Msk;

    CRG_CLK_RTCDIV_REG = clk_rtc_div;

    r_rtc_w_b_software_reset();

    CRG_CLK_RTCDIV_ENABLE_FIELD = 1;
}

/*******************************************************************************************************************//**
 * Perform an RTC software reset.
 *
 * Calling this function will reset the time and calendar registers, the keep RTC register as well
 * as the event period registers.
 **********************************************************************************************************************/
static void r_rtc_w_b_software_reset (void)
{
    uint8_t temp_reg;
    temp_reg = (uint8_t) RTC->RTC_INTERRUPT_MASK_REG;

    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;

    /* Mask all interrupts to avoid trigger due to reset. */
    RTC->RTC_INTERRUPT_DISABLE_REG = RTC_W_B_ALL_INT_MASK;

    /* Reset request. */
    CRG_CLK_RTCDIV_RESET_REQ_FIELD = 1;
    CRG_CLK_RTCDIV_RESET_REQ_FIELD = 0;

    /* Restore interrupt mask. */
    RTC->RTC_INTERRUPT_ENABLE_REG = ~(uint32_t) temp_reg & RTC_W_B_ALL_INT_MASK;
    FSP_CRITICAL_SECTION_EXIT;
}

/*******************************************************************************************************************//**
 * Set IRQ priority and control info for IRQ handler.
 *
 * @param[in]  p_ctrl                  Instance control block.
 * @param[in]  p_cfg                   Pointer to rtc configuration.
 **********************************************************************************************************************/
static void r_rtc_w_b_config_rtc_interrupts (rtc_w_b_instance_ctrl_t * const p_ctrl, rtc_cfg_t const * const p_cfg)
{
    rtc_w_b_extended_cfg_t * p_extend = (rtc_w_b_extended_cfg_t *) p_cfg->p_extend;

    if (p_cfg->periodic_irq >= 0)
    {
        R_BSP_IrqCfg(p_cfg->periodic_irq, p_cfg->periodic_ipl, p_ctrl);
    }

    if (p_cfg->alarm_irq >= 0)
    {
        R_BSP_IrqCfg(p_cfg->alarm_irq, p_cfg->alarm_ipl, p_ctrl);
    }

    if (p_extend->capture_irq >= 0)
    {
        R_BSP_IrqCfg(p_extend->capture_irq, p_extend->capture_ipl, p_ctrl);
    }
}

/*******************************************************************************************************************//**
 * Read time and convert from BCD to decimal form.
 *
 * @param[in]  p_time                  Time structure.
 * @param[in]  channel                 If channel = 0, reads time from the RTC's time/date counters.
 *                                     Otherwise, reads the specified channel's captured timestamp.
 **********************************************************************************************************************/
static void r_rtc_w_b_read_date_time (rtc_time_t * p_time, uint8_t channel)
{
    uint32_t time_bcd = 0;
    uint32_t date_bcd = 0;

    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;

    if (0 == channel)
    {
        date_bcd = RTC->RTC_CALENDAR_REG;
        time_bcd = RTC->RTC_TIME_REG;

        /* Check for midnight & read date again to ensure that it is valid */
        if (!(time_bcd & RTC_W_B_HR_MIN_SEC_MASK))
        {
            date_bcd = RTC->RTC_CALENDAR_REG;
        }
    }
    else
    {
        volatile uint32_t * rtc_cap_channel_reg =
            FSP_REG_ADDR_GET_INDEXED(RTC, RTC_TIME_CAP_0_REG, 8, (uint32_t) (channel - 1));
        time_bcd            = *rtc_cap_channel_reg;
        rtc_cap_channel_reg = FSP_REG_ADDR_GET_INDEXED(RTC, RTC_CALENDAR_CAP_0_REG, 8, (uint32_t) (channel - 1));
        date_bcd            = *rtc_cap_channel_reg;
    }

    if (time_bcd)
    {
        p_time->tm_hour = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_HR_T, time_bcd) * 10 +
                                     FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_HR_U, time_bcd));
        p_time->tm_min = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_M_T, time_bcd) * 10 +
                                    FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_M_U, time_bcd));
        p_time->tm_sec = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_S_T, time_bcd) * 10 +
                                    FSP_REG_VAR_FIELD_GET(RTC, RTC_TIME_REG, RTC_TIME_S_U, time_bcd));
    }

    if (date_bcd)
    {
        uint32_t year = FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_C_T, date_bcd) * RTC_W_B_MUL_1000 +
                        FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_C_U, date_bcd) * RTC_W_B_DIV_MUL_100 +
                        FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_Y_T, date_bcd) * 10 +
                        FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_Y_U, date_bcd);

        /* Subtract 1900 to match with C time.h standards. */
        p_time->tm_year = (int32_t) (year - RTC_W_B_TIME_H_YEAR_OFFSET);
        p_time->tm_mday = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_D_T, date_bcd) * 10 +
                                     FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_D_U, date_bcd));

        /* Subtract 1 to match with C time.h standards. */
        p_time->tm_mon = (int32_t) (FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_M_T, date_bcd) * 10 +
                                    FSP_REG_VAR_FIELD_GET(RTC, RTC_CALENDAR_REG, RTC_CAL_M_U,
                                                          date_bcd) - RTC_W_B_TIME_H_MONTH_WDAY_OFFSET);
        p_time->tm_wday = (int32_t) ((date_bcd & RTC_W_B_DAY_MASK) - RTC_W_B_TIME_H_MONTH_WDAY_OFFSET);
    }

    FSP_CRITICAL_SECTION_EXIT;
}

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in]     p_ctrl     Pointer to RTC instance control block.
 * @param[in]     event      Event code.
 **********************************************************************************************************************/
static void r_rtc_w_b_call_callback (rtc_w_b_instance_ctrl_t * p_ctrl, rtc_event_t event)
{
    rtc_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    rtc_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        /* Store on stack. */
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
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
        rtc_w_b_prv_ns_callback p_callback = (rtc_w_b_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args);
    }

#else

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
    p_ctrl->p_callback(p_args);
#endif
    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

#if RTC_W_B_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Validate time and date fields of time parameter fields.
 * Checking if seconds, minutes, hours are valid values by calling sub-function time validate.
 * Checking if year, month, day of the week and day of a month are valid values by calling sub-function
 * date validate.
 *
 * @param[in]  p_time                     Pointer to rtc_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_time_and_date_validate (rtc_time_t * const p_time)
{
    fsp_err_t err = FSP_SUCCESS;
    err = r_rtc_w_b_time_validate(p_time);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);
    err = r_rtc_w_b_date_validate(p_time);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Validate time fields of time type parameter.
 * Checking for the seconds, minutes, hours values for valid specified range.
 * Seconds 0 to 59.
 * Minutes 0 to 59.
 * Hours   0 to 23.
 *
 * @param[in]  p_time                     Pointer to rtc_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_time_validate (rtc_time_t * p_time)
{
    fsp_err_t err = FSP_SUCCESS;
    if ((p_time->tm_sec < 0) || (p_time->tm_sec > RTC_W_B_SECONDS_VALUE_MAX) ||
        (p_time->tm_min < 0) || (p_time->tm_min > RTC_W_B_MINUTES_VALUE_MAX) ||
        (p_time->tm_hour < 0) || (p_time->tm_hour > RTC_W_B_HOURS_VALUE_MAX))
    {
        err = FSP_ERR_INVALID_ARGUMENT;
    }

    return err;
}

/*******************************************************************************************************************//**
 * Validate date fields of time parameter and set day of a Week using Zeller's congruence.
 *
 * Day of week between 0 to 6. There's a mismatch between hardware configuration,
 * as we have a value from 1 through 7 (in BCD) for Day of week register in the RTC.
 * This difference will be taken care in the Set and Get functions.
 *
 * Day of month between 1 to 31.
 *
 * Month between 0 to 11 as per standard time.h. There's a mismatch between hardware configuration,
 * as we have a value from 01 through 12 (in BCD) for Month Counter register in the RTC.
 * This difference will be taken care in the Set and Get functions.
 *
 * As per HW manual, value of Year is between 1900 to 2999, the RTC has a 1099 year calendar from 1900 to 2999.
 * But as per C standards, tm_year is years since 1900.
 * A sample year set in an application would be like time.tm_year = 2019-1900; (to set year 2019)
 * Since RTC API follows the Date and Time structure defined in C standard library <time.h>, the valid value of year is
 * between 0 and 1099, which will be internally converted to HW required value.
 *
 * @param[in]  p_time                     Pointer to rtc_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_date_validate (rtc_time_t * const p_time)
{
    uint32_t day_of_week;
    uint32_t num_days_month;
    uint32_t day_of_month;
    uint32_t month;
    uint32_t year;
    uint32_t k_year;
    uint32_t j_year;

    day_of_month = (uint32_t) p_time->tm_mday;
    month        = (uint32_t) p_time->tm_mon;
    year         = (uint32_t) p_time->tm_year;

    /* Checking the error condition for year and months values.
     * Here valid value of year is between 0 to 1099 and for month 0 to 11. */
    fsp_err_t err = FSP_SUCCESS;
    err = r_rtc_w_b_month_and_year_validate(year, month);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);

    /* For particular valid month, number of days in a month is updated. */
    num_days_month = g_days_in_months[month];

    /* Checking for February month and Conditions for Leap year.
     * Year needs to be translated from time.h format. */
    year += RTC_W_B_TIME_H_YEAR_OFFSET;
    err   = r_rtc_w_b_monthday_validate(day_of_month, &num_days_month, month, year);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);

    /* Month parameter valid values are 0 to 11 for January to December.
     * For Zeller's congruence formula below, adjust month to run from 3 to 14 for March to February. */
    if (month < RTC_W_B_MARCH_MONTH)
    {
        month = (month + 12U);

        /* Adjust year if January or February. */
        --year;
    }

    month = month + RTC_W_B_TIME_H_MONTH_WDAY_OFFSET;

    /* For the Gregorian calendar, Zeller's congruence formulas is
     * h = ( q + [13(m+1)/5] + K + [K/4] + [J/4] + [5J])mod 7 (mod : modulo)
     * h is the day of the week , q is the day of the month,
     * m is the month (3 = March, 4 = April,..., 14 = February)
     * K is the year of the century (year % 100), J is the zero-based century (⌊ year/100 ⌋)
     * Day of week between 0 to 6 :- Saturday - Friday */
    k_year      = year % RTC_W_B_DIV_MUL_100;
    j_year      = year / RTC_W_B_DIV_MUL_100;
    day_of_week = day_of_month + ((13 * (month + 1)) / 5) + k_year + (k_year / 4) + (j_year / 4) + (5 * j_year);
    day_of_week = day_of_week % 7;

    /* We want day of week between 0 to 6 :- Sunday to Saturday */
    /* d = (h + 6)mod 7 (mod : modulo) */
    p_time->tm_wday = (int16_t) ((day_of_week + 6U) % 7U);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Validate alarm time and date of alarm time type parameter.
 * Checking if the seconds, minutes, hours are valid values, based on alarm enable bits.
 * Checking if year, month, day of the week and day of a month are valid values, based on alarm enable bits.
 * If alarm enable bit is set for year, month, and day of a month for valid range, Week of the day is
 * calculated and updated in alarm time.
 *
 * @param[in]  p_alarm_time               Pointer to rtc_alarm_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_alarm_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_alarm_time_and_date_validate (rtc_alarm_time_t * const p_alarm_time)
{
    fsp_err_t err = FSP_SUCCESS;
    err = r_rtc_w_b_alarm_time_validate(p_alarm_time);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);
    err = r_rtc_w_b_alarm_date_validate(p_alarm_time);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Validate alarm time fields of Alarm time type parameter.
 * Checking if the seconds, minutes, hours value is in the valid specified range, based on alarm enable bits.
 * Seconds 0 to 59.
 * Minutes 0 to 59.
 * Hours   0 to 23.
 *
 * @param[in]  p_alarm_time               Pointer to rtc_alarm_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_alarm_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_alarm_time_validate (rtc_alarm_time_t * const p_alarm_time)
{
    fsp_err_t err = FSP_SUCCESS;
    if (((p_alarm_time->sec_match) &&
         ((p_alarm_time->time.tm_sec < 0) || (p_alarm_time->time.tm_sec > RTC_W_B_SECONDS_VALUE_MAX))) ||
        ((p_alarm_time->min_match) &&
         ((p_alarm_time->time.tm_min < 0) || (p_alarm_time->time.tm_min > RTC_W_B_MINUTES_VALUE_MAX))) ||
        ((p_alarm_time->hour_match) &&
         ((p_alarm_time->time.tm_hour < 0) || (p_alarm_time->time.tm_hour > RTC_W_B_HOURS_VALUE_MAX))))
    {
        err = FSP_ERR_INVALID_ARGUMENT;
    }

    return err;
}

/*******************************************************************************************************************//**
 * Validate alarm month and day of month of time type parameter.
 * Checking if month and day of month value is in the valid specified range, based on alarm enable bits.
 * Month : 0 to 11.
 * Day of month  : 1 to 28/29/30/31.
 *
 * @param[in]  p_alarm                    Pointer to rtc_alarm_time_t.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid field in rtc_alarm_time_t structure.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_alarm_date_validate (rtc_alarm_time_t * const p_alarm)
{
    fsp_err_t err = FSP_SUCCESS;

    uint32_t num_days_month;
    uint32_t day_of_month;
    uint32_t month;
    uint32_t year;

    day_of_month = (uint32_t) p_alarm->time.tm_mday;
    month        = (uint32_t) p_alarm->time.tm_mon;

    /* Alarm on year time unit is not supported. */
    year = (uint32_t) p_alarm->time.tm_year;

    err = r_rtc_w_b_month_and_year_validate(year, month);
    FSP_ERROR_RETURN(err == FSP_SUCCESS, err);

    if (p_alarm->mday_match)
    {
        /* For particular valid month, number of days in a month is updated. */
        num_days_month = g_days_in_months[month];

        /* Checking for February month and Conditions for Leap year.
         * Year needs to be translated from time.h format. */
        year += RTC_W_B_TIME_H_YEAR_OFFSET;
        err   = r_rtc_w_b_monthday_validate(day_of_month, &num_days_month, month, year);
        FSP_ERROR_RETURN(err == FSP_SUCCESS, err);
    }

    return err;
}

/*******************************************************************************************************************//**
 * Validates the year and month paremeters.
 * Month : 0 to 11.
 * Year  : 0 to 1099.
 *
 * @param[in]  year                       Year parameter.
 * @param[in]  month                      Month parameter.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid year or month.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_month_and_year_validate (uint32_t year, uint32_t month)
{
    if ((year > RTC_W_B_YEAR_VALUE_MAX) || (month > RTC_W_B_MONTHS_VALUE_MAX))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Validates the day of month parameter and the number of total days in a month.
 *
 * @param[in]  day_of_month               Day of month parameter.
 * @param[in]  p_num_days_month           Pointer to total number of days in the month parameter.
 * @param[in]  month                      Month parameter.
 * @param[in]  year                       Year parameter.
 *
 * @retval FSP_SUCCESS                    Validation successful.
 * @retval FSP_ERR_INVALID_ARGUMENT       Invalid day of the month.
 **********************************************************************************************************************/
static fsp_err_t r_rtc_w_b_monthday_validate (uint32_t   day_of_month,
                                              uint32_t * p_num_days_month,
                                              uint32_t   month,
                                              uint32_t   year)
{
    /* Checking for February month and Conditions for Leap year : Every fourth year is a leap year,
     * except for century-years (divisible by 100) which must be also divisible by 400. */
    if (RTC_W_B_FEBRUARY_MONTH == month)
    {
        if ((0 == (year % 4U)) && (((0 != year % RTC_W_B_DIV_MUL_100)) || (0 == (year % RTC_W_B_DIV_400))))
        {
            *p_num_days_month = RTC_W_B_LAST_DAY_OF_LEAP_FEB_MONTH;
        }
    }

    /* Checking for day of a month values for valid range. */
    if ((day_of_month < RTC_W_B_FIRST_DAY_OF_A_MONTH) || (day_of_month > *p_num_days_month))
    {
        return FSP_ERR_INVALID_ARGUMENT;
    }

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * RTC Callback ISR for alarm, periodic and event controller interrupt.
 **********************************************************************************************************************/
void rtc_w_b_event_isr (void)
{
    /* Save context if RTOS is used. */
    FSP_CONTEXT_SAVE;

    /* Get current IRQn & control structure. */
    IRQn_Type                 irq    = R_FSP_CurrentIrqGet();
    rtc_w_b_instance_ctrl_t * p_ctrl = (rtc_w_b_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    R_BSP_IrqStatusClear(irq);

    /* Call the callback routine if one is available. */
    if (NULL != p_ctrl->p_callback)
    {
        /* Check if we have an alarm, time unit roll-over or capture event. */
        rtc_w_b_extended_cfg_t const * p_extend = p_ctrl->p_cfg->p_extend;

        if (irq == p_extend->capture_irq)
        {
            r_rtc_w_b_call_callback(p_ctrl, RTC_EVENT_CAPTURE_IRQ);
        }
        else
        {
            uint32_t event_flag_reg_val = RTC->RTC_EVENT_FLAGS_REG;
            uint32_t irq_mask_reg       = RTC->RTC_INTERRUPT_MASK_REG;
            uint8_t  event_flags        = (uint8_t) (event_flag_reg_val & ~irq_mask_reg);
            uint8_t  cb_event           = 0;

            if (event_flags & RTC_W_B_ALARM_INT_MASK)
            {
                cb_event = RTC_EVENT_ALARM_IRQ;
            }

            if (event_flags & RTC_W_B_PERIOD_INT_MASK)
            {
                cb_event |= (event_flags & RTC_W_B_PERIOD_INT_MASK) | RTC_EVENT_PERIODIC_IRQ;
            }

            r_rtc_w_b_call_callback(p_ctrl, (rtc_event_t) cb_event);
        }
    }

    /* Restore context if RTOS is used. */
    FSP_CONTEXT_RESTORE;
}
