/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "r_cgc_w.h"
#include "r_cgc_api.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#if BSP_TZ_NONSECURE_BUILD
 #if defined(BSP_CFG_CLOCKS_SECURE) && BSP_CFG_CLOCKS_SECURE
  #error "The CGC registers are only accessible in the TrustZone Secure Project."
 #endif
#endif

/* "CGC" in ASCII, used to determine if the module is open. */
#define CGC_W_OPEN               (0x00434743U)

#if BSP_PRV_PLL_SUPPORTED
 #define CGC_W_PRV_NUM_CLOCKS    ((uint8_t) CGC_CLOCK_PLL + 1U)
#else
 #define CGC_W_PRV_NUM_CLOCKS    ((uint8_t) CGC_CLOCK_DIGITAL + 1U)
#endif

/***********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************/

/* Private enumeration used to tell if a clock is running or not. */
typedef enum e_cgc_w_prv_clock_state
{
    CGC_W_PRV_CLOCK_STATE_STOPPED = 0,
    CGC_W_PRV_CLOCK_STATE_RUNNING = 1,
} cgc_w_prv_clock_state_t;

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * cgc_w_prv_ns_callback)(cgc_w_osc_ok_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile cgc_w_prv_ns_callback)(cgc_w_osc_ok_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

static void r_cgc_w_clock_change(cgc_clock_t clock, cgc_clock_change_t state);
static bool r_cgc_w_clock_stabilization_check(cgc_clock_t clock);
static void r_cgc_w_open_irq_cfg(cgc_w_instance_ctrl_t * const p_instance_ctrl,
                                 cgc_w_extended_cfg_t * const  p_extend);
static void                    r_cgc_w_close_irq_cfg(cgc_w_extended_cfg_t * const p_extend);
static cgc_clock_t             r_cgc_w_get_lp_clk_source(void);
static cgc_clock_t             r_cgc_w_get_sys_clock_source(void);
static fsp_err_t               r_cgc_w_clock_check(cgc_clock_t const clock_source);
static cgc_w_prv_clock_state_t r_cgc_w_clock_run_state_get(cgc_clock_t clock);

#if CGC_W_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_cgc_w_common_parameter_checking(cgc_w_instance_ctrl_t * p_instance_ctrl);

#endif

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/
void cgc_w_xtalm_ok_isr(void);
void cgc_w_pllsys_ok_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* How long of a software delay is required after starting each clock before it is stable and can
 * safely be used. */
static const uint32_t g_cgc_w_software_wait_us[CGC_W_PRV_NUM_CLOCKS] =
{
    [CGC_CLOCK_RCHS] = BSP_FEATURE_CGC_RCHS_STABILIZATION_MAX_US,
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
    [CGC_CLOCK_RCHS_64M] = BSP_FEATURE_CGC_RCHS_STABILIZATION_MAX_US,
#endif
    [CGC_CLOCK_RCLP] = BSP_FEATURE_CGC_RCLP_STABILIZATION_MAX_US,
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
    [CGC_CLOCK_RCLP_512K] = BSP_FEATURE_CGC_RCLP_STABILIZATION_MAX_US,
#endif
    [CGC_CLOCK_RCX] = BSP_FEATURE_CGC_RCX_STABILIZATION_MAX_US,
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    [CGC_CLOCK_XTALM] = BSP_CLOCK_CFG_XTAL32M_STABILIZATION_USEC,
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
    [CGC_CLOCK_XTALM_64M] = BSP_CLOCK_CFG_XTAL32M_STABILIZATION_USEC,
 #endif
#endif
#if BSP_FEATURE_CGC_HAS_SOSC
 #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
    [CGC_CLOCK_XTALK] = BSP_CLOCK_CFG_SUBCLOCK_STABILIZATION_MS * 1000,
 #endif
#endif
    [CGC_CLOCK_DIGITAL] = BSP_FEATURE_CGC_DIGITAL_STABILIZATION_MAX_US,
#if BSP_PRV_PLL_SUPPORTED
    [CGC_CLOCK_PLL] = BSP_FEATURE_CGC_PLL_STABILIZATION_MAX_US,
#endif
};

static const uint32_t cgc_clock_to_fsp_priv_source_clock[CGC_W_PRV_NUM_CLOCKS] =
{
    [CGC_CLOCK_RCHS] = FSP_PRIV_CLOCK_RCHS,
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
    [CGC_CLOCK_RCHS_64M] = FSP_PRIV_CLOCK_RCHS,
#endif
    [CGC_CLOCK_RCLP] = FSP_PRIV_CLOCK_RCLP,
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
    [CGC_CLOCK_RCLP_512K] = FSP_PRIV_CLOCK_RCLP,
#endif

    [CGC_CLOCK_RCX] = FSP_PRIV_CLOCK_RCX,
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    [CGC_CLOCK_XTALM] = FSP_PRIV_CLOCK_XTALM,
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
    [CGC_CLOCK_XTALM_64M] = FSP_PRIV_CLOCK_XTALM_DBLR,
 #endif
#endif
#if BSP_FEATURE_CGC_HAS_SOSC
 #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
    [CGC_CLOCK_XTALK] = FSP_PRIV_CLOCK_XTALK,
 #endif
#endif
    [CGC_CLOCK_DIGITAL] = FSP_PRIV_CLOCK_DIGITAL,
#if BSP_PRV_PLL_SUPPORTED
    [CGC_CLOCK_PLL] = FSP_PRIV_CLOCK_PLL,
#endif
};

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

const cgc_api_t g_cgc_on_cgc_w =
{
    .open                 = R_CGC_W_Open,
    .clocksCfg            = R_CGC_W_ClocksCfg,
    .clockStart           = R_CGC_W_ClockStart,
    .clockStop            = R_CGC_W_ClockStop,
    .clockCheck           = R_CGC_W_ClockCheck,
    .systemClockSet       = R_CGC_W_SystemClockSet,
    .systemClockGet       = R_CGC_W_SystemClockGet,
    .oscStopDetectEnable  = R_CGC_W_OscStopDetectEnable,
    .oscStopDetectDisable = R_CGC_W_OscStopDetectDisable,
    .oscStopStatusClear   = R_CGC_W_OscStopStatusClear,
    .callbackSet          = R_CGC_W_CallbackSet,
    .close                = R_CGC_W_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup CGC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Public Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize the CGC API. Implements @ref cgc_api_t::open.
 *
 * Example:
 * @snippet r_cgc_w_example.c R_CGC_W_Open
 *
 * @retval FSP_SUCCESS              CGC successfully initialized.
 * @retval FSP_ERR_ASSERTION        Invalid input argument.
 * @retval FSP_ERR_ALREADY_OPEN     Module is already open.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_Open (cgc_ctrl_t * const p_ctrl, cgc_cfg_t const * const p_cfg)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);

    FSP_ERROR_RETURN(CGC_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    p_instance_ctrl->p_context = p_cfg->p_context;
    p_instance_ctrl->p_extend  = p_cfg->p_extend;

    if (NULL != p_instance_ctrl->p_extend)
    {
        r_cgc_w_open_irq_cfg(p_instance_ctrl, (cgc_w_extended_cfg_t *) p_instance_ctrl->p_extend);
    }

    /* Mark the module as open so other APIs can be used. */
    p_instance_ctrl->open = CGC_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Reconfigures all main system clocks.  This API can be used for any of the following purposes:
 *   - start or stop clocks
 *   - change the system clock source
 *   - change the system dividers
 *
 * If the requested system clock source has a stabilization flag, this function blocks waiting for the stabilization
 * flag of the requested system clock source to be set.  If the requested system clock source was just started and it
 * has no stabilization flag, this function blocks for the stabilization time required by the requested system clock
 * source according to the Electrical Characteristics section of the datasheet.  If the requested system clock
 * source has no stabilization flag and it is already running, it is assumed to be stable and this function will not
 * block.
 *
 * If the system clock is the PLL, then the AHB and APB dividers should be 0 (divide by 1), in case of DA1469x.
 *
 * Do not attempt to stop the requested clock source or the source of a PLL if the PLL will be running after this
 * operation completes.
 *
 * /Note: The state of each clock at the p_clock_cfg (e.g. rchs_state), should be initialized, otherwise,
 *        the default value will be 0, i.e. CGC_CLOCK_CHANGE_NONE, depending on cgc_clock_change_t.
 *
 * Implements @ref cgc_api_t::clocksCfg.
 *
 * Example:
 * @snippet r_cgc_w_example.c R_CGC_W_ClocksCfg
 *
 * @retval FSP_SUCCESS                  Clock configuration applied successfully.
 * @retval FSP_ERR_ASSERTION            Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN             Module is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT     Argument has an invalid value.
 * @retval FSP_ERR_IN_USE               Attempt to stop the current system clock or the PLL source clock.
 * @retval FSP_ERR_NOT_STABILIZED       PLL clock source is not stable.
 * @retval FSP_ERR_PLL_SRC_INACTIVE     PLL clock source is not running.
 * @retval FSP_ERR_INVALID_HW_CONDITION Hardware is in invalid condition.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_ClocksCfg (cgc_ctrl_t * const p_ctrl, cgc_clocks_cfg_t const * const p_clock_cfg)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

    fsp_err_t err = FSP_SUCCESS;
    FSP_PARAMETER_NOT_USED(err);
#if CGC_W_CFG_PARAM_CHECKING_ENABLE
    err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    FSP_ASSERT(NULL != p_clock_cfg);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif
    cgc_clock_t        requested_system_clock = p_clock_cfg->system_clock;
    cgc_clock_t        requested_lp_clock     = p_clock_cfg->lp_clock;
    cgc_clock_t        current_system_clock   = r_cgc_w_get_sys_clock_source();
    cgc_clock_t        current_lp_clock       = r_cgc_w_get_lp_clk_source();
    cgc_clock_change_t options[CGC_W_PRV_NUM_CLOCKS];

#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
 #if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Need to store whether the requested mode is high or not, in order to know if we should
     * also check later for whether the respective preconditions are met or not. */
    bool hoco_mode_high = true;
 #endif                                /* CGC_W_CFG_PARAM_CHECKING_ENABLE */
    if (CGC_CLOCK_RCHS == requested_system_clock)
    {
 #if CGC_W_CFG_PARAM_CHECKING_ENABLE
        hoco_mode_high = false;
 #endif                                /* CGC_W_CFG_PARAM_CHECKING_ENABLE */
        options[CGC_CLOCK_RCHS]     = p_clock_cfg->rchs_state;
        options[CGC_CLOCK_RCHS_64M] = CGC_CLOCK_CHANGE_NONE;
    }
    else if (CGC_CLOCK_RCHS_64M == requested_system_clock)
    {
        options[CGC_CLOCK_RCHS]     = CGC_CLOCK_CHANGE_NONE;
        options[CGC_CLOCK_RCHS_64M] = p_clock_cfg->rchs_state;
    }
    else
    {
        if (CRG_TOP->CLK_RCHS_REG_b.RCHS_SPEED == 0)
        {
 #if CGC_W_CFG_PARAM_CHECKING_ENABLE
            hoco_mode_high = false;
 #endif
            options[CGC_CLOCK_RCHS]     = p_clock_cfg->rchs_state;
            options[CGC_CLOCK_RCHS_64M] = CGC_CLOCK_CHANGE_NONE;
        }
        else
        {
            options[CGC_CLOCK_RCHS]     = CGC_CLOCK_CHANGE_NONE;
            options[CGC_CLOCK_RCHS_64M] = p_clock_cfg->rchs_state;
        }
    }

#else
    options[CGC_CLOCK_RCHS]     = p_clock_cfg->rchs_state;
    options[CGC_CLOCK_RCHS_64M] = CGC_CLOCK_CHANGE_NONE;
#endif                                 /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
    if (CGC_CLOCK_RCLP == requested_lp_clock)
    {
        options[CGC_CLOCK_RCLP]      = p_clock_cfg->rclp_state;
        options[CGC_CLOCK_RCLP_512K] = CGC_CLOCK_CHANGE_NONE;
    }
    else if (CGC_CLOCK_RCLP_512K == requested_lp_clock)
    {
        options[CGC_CLOCK_RCLP]      = CGC_CLOCK_CHANGE_NONE;
        options[CGC_CLOCK_RCLP_512K] = p_clock_cfg->rclp_state;
    }
    else
    {
        if (CRG_TOP->CLK_RCLP_REG_b.RCLP_LOW_SPEED_FORCE == 1)
        {
            options[CGC_CLOCK_RCLP]      = p_clock_cfg->rclp_state;
            options[CGC_CLOCK_RCLP_512K] = CGC_CLOCK_CHANGE_NONE;
        }
        else
        {
            options[CGC_CLOCK_RCLP]      = CGC_CLOCK_CHANGE_NONE;
            options[CGC_CLOCK_RCLP_512K] = p_clock_cfg->rclp_state;
        }
    }

#else
    options[CGC_CLOCK_RCLP]      = p_clock_cfg->rclp_state;
    options[CGC_CLOCK_RCLP_512K] = CGC_CLOCK_CHANGE_NONE;
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
    options[CGC_CLOCK_RCX] = p_clock_cfg->rcx_state;
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
    if (CGC_CLOCK_XTALM == requested_system_clock)
    {
        options[CGC_CLOCK_XTALM]     = p_clock_cfg->xtalm_state;
        options[CGC_CLOCK_XTALM_64M] = CGC_CLOCK_CHANGE_NONE;
    }
    else if (CGC_CLOCK_XTALM_64M == requested_system_clock)
    {
        options[CGC_CLOCK_XTALM]     = CGC_CLOCK_CHANGE_NONE;
        options[CGC_CLOCK_XTALM_64M] = p_clock_cfg->xtalm_state;
    }
    else
    {
        if (bsp_clock_xtalm_64m_output_is_enabled())
        {
            options[CGC_CLOCK_XTALM]     = CGC_CLOCK_CHANGE_NONE;
            options[CGC_CLOCK_XTALM_64M] = p_clock_cfg->xtalm_state;
        }
        else
        {
            options[CGC_CLOCK_XTALM]     = p_clock_cfg->xtalm_state;
            options[CGC_CLOCK_XTALM_64M] = CGC_CLOCK_CHANGE_NONE;
        }
    }

 #else
    options[CGC_CLOCK_XTALM]     = p_clock_cfg->xtalm_state;
    options[CGC_CLOCK_XTALM_64M] = CGC_CLOCK_CHANGE_NONE;
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
#else
    options[CGC_CLOCK_XTALM]     = CGC_CLOCK_CHANGE_NONE;
    options[CGC_CLOCK_XTALM_64M] = CGC_CLOCK_CHANGE_NONE;
#endif
#if BSP_FEATURE_CGC_HAS_SOSC && BSP_CLOCK_CFG_SUBCLOCK_POPULATED
    options[CGC_CLOCK_XTALK] = p_clock_cfg->xtalk_state;
#else
    options[CGC_CLOCK_XTALK] = CGC_CLOCK_CHANGE_NONE;
#endif
    options[CGC_CLOCK_DIGITAL] = p_clock_cfg->digital_state;
#if BSP_PRV_PLL_SUPPORTED
    options[CGC_CLOCK_PLL] = p_clock_cfg->pll_state;
#endif                                 /* BSP_PRV_PLL_SUPPORTED */

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Do not attempt to stop the new system clock or the new lp clock. */
    FSP_ERROR_RETURN((CGC_CLOCK_CHANGE_STOP != options[requested_system_clock]) &&
                     (CGC_CLOCK_CHANGE_STOP != options[requested_lp_clock]),
                     FSP_ERR_IN_USE);

    /* If the state of the new system clock is unchanged, verify that it is running. */
    if (CGC_CLOCK_CHANGE_NONE == options[requested_system_clock])
    {
 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
        if ((CGC_CLOCK_RCHS == requested_system_clock) ||
            (CGC_CLOCK_RCHS_64M == requested_system_clock))
        {
            FSP_ERROR_RETURN(bsp_clock_rchs_is_enabled(), FSP_ERR_INVALID_ARGUMENT);
        }
        else
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
        {
            FSP_ERROR_RETURN(CGC_W_PRV_CLOCK_STATE_RUNNING == r_cgc_w_clock_run_state_get(requested_system_clock),
                             FSP_ERR_INVALID_ARGUMENT);
        }
    }

    /* If the state of the new lp clock is unchanged, verify that it is running. */
    if (CGC_CLOCK_CHANGE_NONE == options[requested_lp_clock])
    {
 #if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
        if ((CGC_CLOCK_RCLP == requested_lp_clock) ||
            (CGC_CLOCK_RCLP_512K == requested_lp_clock))
        {
            FSP_ERROR_RETURN(bsp_clock_rclp_is_enabled(), FSP_ERR_INVALID_ARGUMENT);
        }
        else
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
        {
            FSP_ERROR_RETURN(CGC_W_PRV_CLOCK_STATE_RUNNING == r_cgc_w_clock_run_state_get(requested_lp_clock),
                             FSP_ERR_INVALID_ARGUMENT);
        }
    }

    /* Only certain clocks can be sys_clk. */
 #if BSP_FEATURE_CGC_ANY_LP_CLK_CAN_BE_SYS_CLK

    /* Having lp_clk as sys_clk is not supported */
 #else

    /* Havine RCLP as sys_clk is not supported */
 #endif
    FSP_ERROR_RETURN((CGC_CLOCK_RCHS == requested_system_clock)
 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
                     || (CGC_CLOCK_RCHS_64M == requested_system_clock)
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
 #if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
                     || (CGC_CLOCK_XTALM == requested_system_clock)
  #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
                     || (CGC_CLOCK_XTALM_64M == requested_system_clock)
  #endif                               /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
 #endif
 #if BSP_PRV_PLL_SUPPORTED
                     || (CGC_CLOCK_PLL == requested_system_clock)
 #endif                                /* BSP_PRV_PLL_SUPPORTED */
                     ,
                     FSP_ERR_INVALID_ARGUMENT);

    /* Only certain clocks can be lp_clk. */
    FSP_ERROR_RETURN((CGC_CLOCK_RCLP == requested_lp_clock) ||
 #if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
                     (CGC_CLOCK_RCLP_512K == requested_lp_clock) ||
 #endif                                /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
 #if BSP_FEATURE_CGC_HAS_SOSC
  #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
                     (CGC_CLOCK_XTALK == requested_lp_clock) ||
  #endif
 #endif
                     (CGC_CLOCK_RCX == requested_lp_clock) ||
                     (CGC_CLOCK_DIGITAL == requested_lp_clock)
                     ,
                     FSP_ERR_INVALID_ARGUMENT);

    /* Check clock preconditions */
 #if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    if ((CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_XTALM])
  #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        || (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_XTALM_64M])
  #endif
        )
    {
        err = bsp_clock_xtalm_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
 #endif

 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
    if (hoco_mode_high)
    {
        err = bsp_clock_rchs_high_speed_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */

 #if BSP_PRV_PLL_SUPPORTED
    if (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_PLL])
    {
        err = bsp_clock_pll_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
 #endif                                /* BSP_PRV_PLL_SUPPORTED */
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

#if BSP_PRV_PLL_SUPPORTED
    bool pll_active = (CGC_W_PRV_CLOCK_STATE_RUNNING == r_cgc_w_clock_run_state_get(CGC_CLOCK_PLL));

 #if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Do not attempt to stop the source of the PLL if the PLL will be running after this operation completes. */
    if ((CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_PLL]) ||
        (pll_active && (CGC_CLOCK_CHANGE_NONE == options[CGC_CLOCK_PLL])))
    {
        FSP_ERROR_RETURN(CGC_CLOCK_CHANGE_STOP != options[CGC_CLOCK_XTALM],
                         FSP_ERR_IN_USE);
    }

    if (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_PLL])
    {
        if ((CGC_CLOCK_CHANGE_START != options[CGC_CLOCK_XTALM])
  #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
            && (CGC_CLOCK_CHANGE_START != options[CGC_CLOCK_XTALM_64M])
  #endif
            )
        {
            /* Due to the previous check, it should necessarily be
             * CGC_CLOCK_CHANGE_NONE == options[CGC_CLOCK_XTALM]. */

            /* XTAL32M should be stable before starting the PLL. */
            err = r_cgc_w_clock_check(CGC_CLOCK_XTALM);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, FSP_ERR_PLL_SRC_INACTIVE);
        }

        FSP_ERROR_RETURN(r_cgc_w_clock_stabilization_check(CGC_CLOCK_XTALM), FSP_ERR_NOT_STABILIZED);
    }
 #endif                                /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    /* If XTAL32M is to be started, start it now, before starting PLL (this is because the for-loop
     * later that starts and stops clocks, begins with the PLL). */
    if (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_PLL])
    {
        if (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_XTALM])
        {
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
            cgc_clock_t clock =
                (CGC_CLOCK_CHANGE_START == options[CGC_CLOCK_XTALM_64M]) ? CGC_CLOCK_XTALM_64M : CGC_CLOCK_XTALM;
 #else
            cgc_clock_t clock = CGC_CLOCK_XTALM;
 #endif

            /* Need to start PLL source clock and let it stabilize before starting PLL. */
            r_cgc_w_clock_change(clock, CGC_CLOCK_CHANGE_START);

            while (r_cgc_w_clock_check(clock) != FSP_SUCCESS)
            {
            }
        }
    }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */

    /* If the new system clock is one of the clocks that have different modes, and its new state is
     * NOCHANGE, then change the state to START, so that the RCHS/RCLP mode is updated later (in the for-loop). */
    if ((CGC_CLOCK_CHANGE_NONE == options[requested_system_clock]) && (
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
            (CGC_CLOCK_RCHS == requested_system_clock) ||
            (CGC_CLOCK_RCHS_64M == requested_system_clock) ||
#endif                                 /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
            (CGC_CLOCK_RCLP == requested_system_clock) ||
            (CGC_CLOCK_RCLP_512K == requested_system_clock) ||
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
            (CGC_CLOCK_XTALM == requested_system_clock) ||
            (CGC_CLOCK_XTALM_64M == requested_system_clock) ||
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
#endif
            false))
    {
        options[requested_system_clock] = CGC_CLOCK_CHANGE_START;
    }

    /* If the new lp clock is one of the clocks that have different modes, and its new state is
     * NOCHANGE, then change the state to START, so that the RCHS/RCLP mode is updated later (in the for-loop). */
    if ((CGC_CLOCK_CHANGE_NONE == options[requested_lp_clock]) && (
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
            (CGC_CLOCK_RCLP == requested_lp_clock) ||
            (CGC_CLOCK_RCLP_512K == requested_lp_clock) ||
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
            false))
    {
        options[requested_lp_clock] = CGC_CLOCK_CHANGE_START;
    }

    /* Start or stop clocks based on the input configuration.
     * Start with PLL clock, so it can be stopped before trying to stop the PLL source clock. */
    for (int32_t i = (CGC_W_PRV_NUM_CLOCKS - 1); i >= 0; i--)
    {
        cgc_clock_change_t clock_state     = options[i];
        cgc_clock_t        clock_to_change = (cgc_clock_t) i;
        if (CGC_CLOCK_CHANGE_STOP == clock_state)
        {
            /* Current system clock and current PLL source will be stopped after changing the system clock. */
            /* Respectively, current lp clock source will be stopped after changing the lp clock. */
            if ((current_system_clock != clock_to_change) &&
                (current_lp_clock != clock_to_change)
#if BSP_PRV_PLL_SUPPORTED
 #if !CGC_W_CFG_PARAM_CHECKING_ENABLE
                && ((!pll_active) || (CGC_CLOCK_XTALM != clock_to_change))
 #endif                                /* CGC_W_CFG_PARAM_CHECKING_ENABLE */
#endif                                 /* BSP_PRV_PLL_SUPPORTED */
                )
            {
                r_cgc_w_clock_change(clock_to_change, CGC_CLOCK_CHANGE_STOP);
            }
        }

        if ((CGC_CLOCK_CHANGE_START == clock_state)
#if BSP_PRV_PLL_SUPPORTED

                                       // In case both XtalM and PLL are to be started, we have already started XtalM earlier (before the for-loop).
            && ((CGC_CLOCK_CHANGE_START != options[CGC_CLOCK_PLL]) ||
                ((CGC_CLOCK_XTALM != clock_to_change)
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
                 && (CGC_CLOCK_XTALM_64M != clock_to_change)
 #endif
                ))
#endif                                 /* BSP_PRV_PLL_SUPPORTED */
            )
        {
            r_cgc_w_clock_change(clock_to_change, CGC_CLOCK_CHANGE_START);
        }
    }

    /* Wait till the requested system clock is stable (if not already) if it has a stabilization flag. */

    while (r_cgc_w_clock_check(requested_system_clock) != FSP_SUCCESS)
    {
    }

    /* If the requested clock was just started and it has no stabilization flag, wait
     * for the required stabilization time in software. */
    if (g_cgc_w_software_wait_us[requested_system_clock] > 0U)
    {
        if (options[requested_system_clock] == CGC_CLOCK_CHANGE_START)
        {
            R_BSP_SoftwareDelay(g_cgc_w_software_wait_us[requested_system_clock], BSP_DELAY_UNITS_MICROSECONDS);
        }
    }

    /* Set which clock to use for system clock and dividers for all system clocks. */
    cgc_divider_cfg_t clock_div;

    clock_div.clk_amba_reg_div = p_clock_cfg->divider_cfg.clk_amba_reg_div;

    bsp_clock_set((fsp_priv_source_clock_t) cgc_clock_to_fsp_priv_source_clock[requested_system_clock],
                  clock_div.clk_amba_reg_div);

    /* Wait till the requested lp clock is stable (if not already) if it has a stabilization flag. */

    while (r_cgc_w_clock_check(requested_lp_clock) != FSP_SUCCESS)
    {
    }

    /* If the requested clock was just started and it has no stabilization flag, wait
     * for the required stabilization time in software. */
    if (g_cgc_w_software_wait_us[requested_lp_clock] > 0U)
    {
        if (options[requested_lp_clock] == CGC_CLOCK_CHANGE_START)
        {
            R_BSP_SoftwareDelay(g_cgc_w_software_wait_us[requested_lp_clock], BSP_DELAY_UNITS_MICROSECONDS);
        }
    }

    bsp_clock_lpclk_set((fsp_priv_source_clock_t) cgc_clock_to_fsp_priv_source_clock[requested_lp_clock]);

    /* If the system clock has changed, stop previous system clock if requested. */
    if (requested_system_clock != current_system_clock)
    {
        if (CGC_CLOCK_CHANGE_STOP == options[current_system_clock])
        {
            r_cgc_w_clock_change(current_system_clock, CGC_CLOCK_CHANGE_STOP);
        }
    }

    /* If the lp clock has changed, stop previous lp clock if requested. */
    if (requested_lp_clock != current_lp_clock)
    {
        if (CGC_CLOCK_CHANGE_STOP == options[current_lp_clock])
        {
            r_cgc_w_clock_change(current_lp_clock, CGC_CLOCK_CHANGE_STOP);
        }
    }

#if BSP_PRV_PLL_SUPPORTED

    /* Stop PLL source (in case it was skipped earlier). */
    if (pll_active &&
        ((CGC_CLOCK_CHANGE_STOP == options[CGC_CLOCK_XTALM])
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
         || (CGC_CLOCK_CHANGE_STOP == options[CGC_CLOCK_XTALM_64M])
 #endif
        ))
    {
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        cgc_clock_t clock =
            (CGC_CLOCK_CHANGE_STOP == options[CGC_CLOCK_XTALM_64M]) ? CGC_CLOCK_XTALM_64M : CGC_CLOCK_XTALM;
 #else
        cgc_clock_t clock = CGC_CLOCK_XTALM;
 #endif

        r_cgc_w_clock_change(clock, CGC_CLOCK_CHANGE_STOP);
    }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Start the specified clock if it is not currently active. The PLL configuration cannot be changed while the PLL
 * is running. Implements @ref cgc_api_t::clockStart.
 *
 * The PLL source clock must be operating and stable prior to starting the PLL.
 *
 * The function only starts the specified clock (if not already started) and does not wait for stabilization.
 *
 * Example:
 * @snippet r_cgc_w_example.c R_CGC_W_ClockStart
 *
 * @retval FSP_SUCCESS                  Clock initialized successfully.
 * @retval FSP_ERR_ASSERTION            Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN             Module is not open.
 * @retval FSP_ERR_NOT_STABILIZED       PLL clock source is not stable.
 * @retval FSP_ERR_PLL_SRC_INACTIVE     PLL clock source is not running.
 * @retval FSP_ERR_INVALID_HW_CONDITION Hardware is in invalid condition.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_ClockStart (cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source,
                              cgc_pll_cfg_t const * const p_pll_cfg)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

    fsp_err_t err = FSP_SUCCESS;
    FSP_PARAMETER_NOT_USED(err);
    FSP_PARAMETER_NOT_USED(p_pll_cfg);
#if CGC_W_CFG_PARAM_CHECKING_ENABLE
    err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

 #if BSP_CLOCK_CFG_MAIN_OSC_POPULATED

    /* Check if clock preconditions are met */
    if ((CGC_CLOCK_XTALM == clock_source)
  #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        || (CGC_CLOCK_XTALM_64M == clock_source)
  #endif
        )
    {
        err = bsp_clock_xtalm_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
 #endif

 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
    if ((CGC_CLOCK_RCHS_64M == clock_source))
    {
        err = bsp_clock_rchs_high_speed_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
 #if BSP_PRV_PLL_SUPPORTED
    if (CGC_CLOCK_PLL == clock_source)
    {
        err = bsp_clock_pll_preconditions_check();
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

        err = r_cgc_w_clock_check(CGC_CLOCK_XTALM);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

 #else
    FSP_ASSERT(CGC_CLOCK_PLL != clock_source);
 #endif                                /* BSP_PRV_PLL_SUPPORTED */
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    /* Start the clock. */
    r_cgc_w_clock_change(clock_source, CGC_CLOCK_CHANGE_START);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stop the specified clock if it is active.  Implements @ref cgc_api_t::clockStop.
 *
 * Do not attempt to stop the current system clock source. Do not attempt to stop the source clock of PLL if the
 * PLL is running.
 *
 * Stopping CGC_CLOCK_XTALM_64M disables only the 64 MHz output and leaves XTAL32M running.
 *
 * @retval FSP_SUCCESS                      Clock stopped successfully.
 * @retval FSP_ERR_ASSERTION                Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN                 Module is not open.
 * @retval FSP_ERR_IN_USE                   Attempt to stop the current system clock or the PLL source clock.
 * @retval FSP_ERR_CLOCK_INACTIVE           Clock is not running.
 * @retval FSP_ERR_NOT_STABILIZED           Clock not stabilized after starting.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_ClockStop (cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Verify p_instance_ctrl is not NULL and the module is open. */
    fsp_err_t err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Make sure that the requested clock is valid. */
    FSP_ERROR_RETURN(clock_source < CGC_W_PRV_NUM_CLOCKS, FSP_ERR_ASSERTION);

    /* Cannot stop the current system clock. */
    cgc_clock_t current_sys_clock = r_cgc_w_get_sys_clock_source();
    FSP_ERROR_RETURN(clock_source != current_sys_clock, FSP_ERR_IN_USE);

    /* Cannot stop the current low-power clock. */
    cgc_clock_t current_lp_clock = r_cgc_w_get_lp_clk_source();
    FSP_ERROR_RETURN(clock_source != current_lp_clock, FSP_ERR_IN_USE);

    /* XTAL32M can only be stopped while sys_clk is RCHS (32M/64M). */
    FSP_ERROR_RETURN(!((CGC_CLOCK_XTALM == clock_source) &&
                        (CGC_CLOCK_RCHS != current_sys_clock)
 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
                        && (CGC_CLOCK_RCHS_64M != current_sys_clock)
 #endif
                        ),
                     FSP_ERR_IN_USE);

 #if BSP_PRV_PLL_SUPPORTED

    /* If PLL is operating, the PLL clock source cannot be stopped. */
    FSP_ERROR_RETURN(!((CGC_CLOCK_XTALM == clock_source) &&
                        r_cgc_w_clock_run_state_get(CGC_CLOCK_PLL)),
                     FSP_ERR_IN_USE);
 #endif                                /* BSP_PRV_PLL_SUPPORTED */

    /* Make sure the oscillator is running and stable before stopping it. */
    err = r_cgc_w_clock_check(clock_source);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    /* Stop the clock. */
    r_cgc_w_clock_change(clock_source, CGC_CLOCK_CHANGE_STOP);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the specified clock as the system clock and configure the internal dividers.
 * Implements @ref cgc_api_t::systemClockSet.
 *
 * The requested clock source must be running and stable prior to calling this function.
 * If the system clock is the PLL, then the AHB and APB dividers should be 0 (divide by 1).
 *
 * This function also updates the SystemCoreClock CMSIS global variable.
 *
 * Example:
 * @snippet r_cgc_w_example.c R_CGC_W_SystemClockSet
 *
 * @retval FSP_SUCCESS                  Operation performed successfully.
 * @retval FSP_ERR_ASSERTION            Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN             Module is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT     Argument has an invalid value.
 * @retval FSP_ERR_CLOCK_INACTIVE       The specified clock source is inactive.
 * @retval FSP_ERR_NOT_STABILIZED       The clock source has not stabilized
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_SystemClockSet (cgc_ctrl_t * const              p_ctrl,
                                  cgc_clock_t                     clock_source,
                                  cgc_divider_cfg_t const * const p_divider_cfg)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* lp_clk cannot be sys_clk. */
    FSP_ERROR_RETURN((CGC_CLOCK_RCHS == clock_source)
 #if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
                     || (CGC_CLOCK_RCHS_64M == clock_source)
 #endif                                /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
 #if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
                     || (CGC_CLOCK_XTALM == clock_source)
  #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
                     || (CGC_CLOCK_XTALM_64M == clock_source)
  #endif                               /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
 #endif
 #if BSP_PRV_PLL_SUPPORTED
                     || (CGC_CLOCK_PLL == clock_source)
 #endif                                /* BSP_PRV_PLL_SUPPORTED */
                     ,
                     FSP_ERR_INVALID_ARGUMENT);

    /* Verify p_instance_ctrl is not NULL and the module is open. */
    fsp_err_t err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    FSP_ASSERT(NULL != p_divider_cfg);

    /* Confirm the requested clock is stable. */
    err = r_cgc_w_clock_check(clock_source);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    bsp_clock_set((fsp_priv_source_clock_t) cgc_clock_to_fsp_priv_source_clock[clock_source],
                  (uint32_t) p_divider_cfg->clk_amba_reg_div);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Return the current system clock source and configuration.  Implements @ref cgc_api_t::systemClockGet.
 *
 * @retval FSP_SUCCESS                 Parameters returned successfully.
 * @retval FSP_ERR_ASSERTION           Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN            Module is not open.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_SystemClockGet (cgc_ctrl_t * const        p_ctrl,
                                  cgc_clock_t * const       p_clock_source,
                                  cgc_divider_cfg_t * const p_divider_cfg)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Verify p_instance_ctrl is not NULL and the module is open. */
    fsp_err_t err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    /* Get the system clock source */
    if (NULL != p_clock_source)
    {
        *p_clock_source = r_cgc_w_get_sys_clock_source();
    }

    /* Get current dividers. */
    if (NULL != p_divider_cfg)
    {
        p_divider_cfg->clk_amba_reg_div = CRG_TOP->CLK_AMBA_REG & BSP_PRV_CLK_AMBA_REG_DIV;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the oscillation stop detection for the main clock.  Implements @ref cgc_api_t::oscStopDetectEnable.
 *
 * @retval FSP_ERR_UNSUPPORTED          ! Only supported in specific RA Devices !
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_OscStopDetectEnable (cgc_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Disable the oscillation stop detection for the main clock.  Implements @ref cgc_api_t::oscStopDetectDisable.
 *
 * @retval FSP_ERR_UNSUPPORTED          ! Only supported in specific RA Devices !
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_OscStopDetectDisable (cgc_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Clear the Oscillation Stop Detection Status register.  This register is not cleared automatically if the stopped
 * clock is restarted.  Implements @ref cgc_api_t::oscStopStatusClear.
 *
 * @retval FSP_ERR_UNSUPPORTED          ! Only supported in specific RA Devices !
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_OscStopStatusClear (cgc_ctrl_t * const p_ctrl)
{
    FSP_PARAMETER_NOT_USED(p_ctrl);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 * Implements @ref cgc_api_t::callbackSet
 *
 * @retval FSP_ERR_UNSUPPORTED          ! Only supported in specific RA Devices !
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_CallbackSet (cgc_ctrl_t * const          p_api_ctrl,
                               void (                    * p_callback)(cgc_callback_args_t *),
                               void * const                p_context,
                               cgc_callback_args_t * const p_callback_memory)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(p_callback);
    FSP_PARAMETER_NOT_USED(p_context);
    FSP_PARAMETER_NOT_USED(p_callback_memory);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Check the specified clock for stability.  Implements @ref cgc_api_t::clockCheck.
 *
 * @retval FSP_SUCCESS                 Clock is running and stable.
 * @retval FSP_ERR_ASSERTION           Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN            Module is not open.
 * @retval FSP_ERR_NOT_STABILIZED      Clock not stabilized.
 * @retval FSP_ERR_CLOCK_INACTIVE      Clock not turned on.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_ClockCheck (cgc_ctrl_t * const p_ctrl, cgc_clock_t clock_source)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Verify p_instance_ctrl is not NULL and the module is open. */
    err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    /* Ensure the clock is running and stable. */
    err = r_cgc_w_clock_check(clock_source);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/******************************************************************************************************************//**
 * Closes the CGC module.  Implements @ref cgc_api_t::close.
 *
 * @retval FSP_SUCCESS                 The module is successfully closed.
 * @retval FSP_ERR_ASSERTION           Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN            Module is not open.
 **********************************************************************************************************************/
fsp_err_t R_CGC_W_Close (cgc_ctrl_t * const p_ctrl)
{
    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) p_ctrl;

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

    /* Verify p_instance_ctrl is not NULL and the module is open. */
    fsp_err_t err = r_cgc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

    p_instance_ctrl->open = 0U;

    if (NULL != p_instance_ctrl->p_extend)
    {
        r_cgc_w_close_irq_cfg((cgc_w_extended_cfg_t *) p_instance_ctrl->p_extend);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup CGC_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

#if CGC_W_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Verifies the control structure is not NULL and the module is open. This reduces code size when the error logger is
 * used.
 *
 * @param[in]  p_instance_ctrl          Pointer to instance control structure.
 *
 * @retval FSP_SUCCESS                  No error detected.
 * @retval FSP_ERR_ASSERTION            Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN             Module is not open.
 **********************************************************************************************************************/
static fsp_err_t r_cgc_w_common_parameter_checking (cgc_w_instance_ctrl_t * p_instance_ctrl)
{
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(CGC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);

    return FSP_SUCCESS;
}

#endif                                 /* CGC_W_CFG_PARAM_CHECKING_ENABLE */

/*******************************************************************************************************************//**
 * This function starts or stops the selected clock.  Do not call this subroutine with CGC_CLOCK_CHANGE_NONE.
 *
 * @param[in]  clock   Clock to start or stop
 * @param[in]  state   CGC_CLOCK_CHANGE_NONE    No change to the clock,
 *                     CGC_CLOCK_CHANGE_START   Start the clock,
 *                     CGC_CLOCK_CHANGE_STOP    Stop the clock
 * @note In case of stopping, the caller should have made sure in advance that the PLL is not currently running, in case
 *       the selected clock is Xtal32M and also that the selected clock is not currently used as main system clock
 *       (sys_clk) or lp clock (lp_clk).
 **********************************************************************************************************************/
static void r_cgc_w_clock_change (cgc_clock_t clock, cgc_clock_change_t state)
{
    bool clk_enable = (state == CGC_CLOCK_CHANGE_START) ? 1 : 0;

    switch (clock)
    {
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
        case CGC_CLOCK_RCHS:
        {
            bsp_clock_rchs_speed_set(BSP_CLOCK_RCHS_SPEED_32M);
            bsp_clock_rchs_enable(clk_enable);
            break;
        }

        case CGC_CLOCK_RCHS_64M:
        {
            bsp_clock_rchs_speed_set(BSP_CLOCK_RCHS_SPEED_64M);
            bsp_clock_rchs_enable(clk_enable);
            break;
        }

#else
        case CGC_CLOCK_RCHS:
        {
            bsp_clock_rchs_enable(clk_enable);
            break;
        }
#endif                                 /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
        case CGC_CLOCK_RCLP:
        {
            bsp_clock_rclp_speed_set(BSP_CLOCK_RCLP_SPEED_32K);
            bsp_clock_rclp_enable(clk_enable);
            break;
        }

        case CGC_CLOCK_RCLP_512K:
        {
            bsp_clock_rclp_speed_set(BSP_CLOCK_RCLP_SPEED_512K);
            bsp_clock_rclp_enable(clk_enable);
            break;
        }

#else
        case CGC_CLOCK_RCLP:
        {
            bsp_clock_rclp_enable(clk_enable);
            break;
        }
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
        case CGC_CLOCK_RCX:
        {
#if BSP_FEATURE_CGC_HAS_RCX_CONTROL
            bsp_clock_rcx_enable(clk_enable);
#endif
            break;
        }

#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
        case CGC_CLOCK_XTALM:
        {
            bsp_clock_xtalm_enable(clk_enable);
            break;
        }

 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        case CGC_CLOCK_XTALM_64M:
        {
            if (CGC_CLOCK_CHANGE_START == state)
            {
                bsp_clock_xtalm_enable(true);
            }

            bsp_clock_xtalm_64m_output_enable(clk_enable);
            break;
        }
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
#endif
#if BSP_FEATURE_CGC_HAS_SOSC
 #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
        case CGC_CLOCK_XTALK:
        {
            bsp_clock_xtalk_enable(clk_enable);
            break;
        }
 #endif
#endif
        case CGC_CLOCK_DIGITAL:
        {
            /* Nothing to do for external digital clock */
            break;
        }

#if BSP_PRV_PLL_SUPPORTED
        case CGC_CLOCK_PLL:
        {
            bsp_clock_pll_enable(clk_enable);
            break;
        }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */
        default:
        {
            BSP_CHECK_DEBUG(0);
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * This function returns the run state of the selected clock (enabled or not)
 *
 * @param[in]  clock   Clock to check
 *
 * @return  1 if running, 0 if stopped
 **********************************************************************************************************************/
static cgc_w_prv_clock_state_t r_cgc_w_clock_run_state_get (cgc_clock_t clock)
{
    switch (clock)
    {
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
        case CGC_CLOCK_RCHS:
        {
            return (cgc_w_prv_clock_state_t) (bsp_clock_rchs_is_enabled() &&
                                              (CRG_TOP->CLK_RCHS_REG_b.RCHS_SPEED == 0));
        }

        case CGC_CLOCK_RCHS_64M:
        {
            return (cgc_w_prv_clock_state_t) (bsp_clock_rchs_is_enabled() &&
                                              (CRG_TOP->CLK_RCHS_REG_b.RCHS_SPEED == 1));
        }

#else
        case CGC_CLOCK_RCHS:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_rchs_is_enabled();
        }
#endif                                 /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
        case CGC_CLOCK_RCLP:
        {
            return (cgc_w_prv_clock_state_t) (bsp_clock_rclp_is_enabled() &&
                                              (CRG_TOP->CLK_RCLP_REG_b.RCLP_LOW_SPEED_FORCE == 1));
        }

        case CGC_CLOCK_RCLP_512K:
        {
            return (cgc_w_prv_clock_state_t) (bsp_clock_rclp_is_enabled() &&
                                              (CRG_TOP->CLK_RCLP_REG_b.RCLP_LOW_SPEED_FORCE == 0));
        }

#else
        case CGC_CLOCK_RCLP:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_rclp_is_enabled();
        }
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
        case CGC_CLOCK_RCX:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_rcx_is_enabled();
        }

#if BSP_FEATURE_CGC_HAS_SOSC
 #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
        case CGC_CLOCK_XTALK:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_xtalk_is_enabled();
        }
 #endif
#endif
        case CGC_CLOCK_DIGITAL:
        {

            /* We have no sense or effect on the external oscillator, so we always assume it is stable. */
            return true;
        }

#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
        case CGC_CLOCK_XTALM:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_xtalm_is_enabled();
        }

 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        case CGC_CLOCK_XTALM_64M:
        {
            return (cgc_w_prv_clock_state_t) (bsp_clock_xtalm_is_enabled() &&
                                              bsp_clock_xtalm_64m_output_is_enabled());
        }
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
#endif
#if BSP_PRV_PLL_SUPPORTED
        case CGC_CLOCK_PLL:
        {
            return (cgc_w_prv_clock_state_t) bsp_clock_pll_is_enabled();
        }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */
        default:
        {
            BSP_CHECK_DEBUG(0);
            break;
        }
    }

    return CGC_W_PRV_CLOCK_STATE_STOPPED;
}

/*******************************************************************************************************************//**
 * This function checks the selected clock for stability.
 *
 * @note MAIN_OSC and PLL can only be checked for stabilization, all other clocks can be checked whether enabled or not.
 *
 * @param[in]  clock   Clock to check
 *
 * @return true if stable or the clock has no stability flag, false if not stable
 **********************************************************************************************************************/
static bool r_cgc_w_clock_stabilization_check (cgc_clock_t clock)
{
    switch (clock)
    {
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
        case CGC_CLOCK_XTALM:
 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        case CGC_CLOCK_XTALM_64M:
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
            {
                return bsp_clock_xtalm_is_settled();
            }
#endif

#if BSP_PRV_PLL_SUPPORTED
        case CGC_CLOCK_PLL:
        {
            return bsp_clock_pll_is_locked();
        }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */
        default:
        {
            return true;
        }
    }
}

/*******************************************************************************************************************//**
 * Check if the specified clock is running and stable
 *
 * @param[in]   clock_source           Clock to be verified
 *
 * @retval FSP_SUCCESS                 Clock is running and stable.
 * @retval FSP_ERR_NOT_STABILIZED      Clock not stabilized.
 * @retval FSP_ERR_CLOCK_INACTIVE      Clock not turned on.
 **********************************************************************************************************************/
static fsp_err_t r_cgc_w_clock_check (cgc_clock_t const clock_source)
{
    cgc_w_prv_clock_state_t running = r_cgc_w_clock_run_state_get(clock_source);

    /* Ensure the clock is running. */
    FSP_ERROR_RETURN(CGC_W_PRV_CLOCK_STATE_RUNNING == running, FSP_ERR_CLOCK_INACTIVE);

    /* Ensure the clock is stable if the clock has a stabilization flag. */
    FSP_ERROR_RETURN(r_cgc_w_clock_stabilization_check(clock_source), FSP_ERR_NOT_STABILIZED);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Read low-power clock from the register CLK_CTRL_REG.LP_CLK_SEL
 *
 * @return       Selected Low-power clock
 **********************************************************************************************************************/
static cgc_clock_t r_cgc_w_get_lp_clk_source (void)
{
    uint8_t lp_clock_sel = CRG_TOP->CLK_CTRL_REG_b.LP_CLK_SEL + BSP_CLOCKS_SOURCE_CLOCK_RCLP;
    switch (lp_clock_sel)
    {
        case BSP_CLOCKS_SOURCE_CLOCK_RCLP:
        {
#if BSP_FEATURE_CGC_HAS_RCLP_SPEEDS
            if (CRG_TOP->CLK_RCLP_REG_b.RCLP_LOW_SPEED_FORCE == 1)
            {
                return CGC_CLOCK_RCLP;
            }

            return CGC_CLOCK_RCLP_512K;;
#else

            return CGC_CLOCK_RCLP;
#endif                                 /* BSP_FEATURE_CGC_HAS_RCLP_SPEEDS */
        }

        case BSP_CLOCKS_SOURCE_CLOCK_RCX:
        {
            return CGC_CLOCK_RCX;
        }

#if BSP_FEATURE_CGC_HAS_SOSC
 #if BSP_CLOCK_CFG_SUBCLOCK_POPULATED
        case BSP_CLOCKS_SOURCE_CLOCK_XTALK:
        {
            return CGC_CLOCK_XTALK;
        }
 #endif
#endif
        case BSP_CLOCKS_SOURCE_CLOCK_DIGITAL:
        {
            return CGC_CLOCK_DIGITAL;
        }

        default:
        {
            BSP_CHECK_DEBUG(0);
            break;
        }
    }

    return (cgc_clock_t) CGC_W_PRV_NUM_CLOCKS;
}

/*******************************************************************************************************************//**
 * Read the clock source that is currently used as main system clock
 *
 * @return       Selected system clock source
 **********************************************************************************************************************/
static cgc_clock_t r_cgc_w_get_sys_clock_source (void)
{
    switch (CRG_TOP->CLK_CTRL_REG_b.SYS_CLK_SEL)
    {
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
        case BSP_CLOCKS_SOURCE_CLOCK_XTALM:
        {
            return CGC_CLOCK_XTALM;
        }

 #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        case BSP_CLOCKS_SOURCE_CLOCK_XTALM_DBLR:
        {
            return CGC_CLOCK_XTALM_64M;
        }
 #endif                                /* BSP_FEATURE_CGC_HAS_XTALM_DBLR */
#endif
        case BSP_CLOCKS_SOURCE_CLOCK_RCHS:
        {
#if BSP_FEATURE_CGC_HAS_RCHS_SPEEDS
            if (CRG_TOP->CLK_RCHS_REG_b.RCHS_SPEED == 0)
            {
                return CGC_CLOCK_RCHS;
            }

            return CGC_CLOCK_RCHS_64M;
#else

            return CGC_CLOCK_RCHS;
#endif                                 /* BSP_FEATURE_CGC_HAS_RCHS_SPEEDS */
        }

        case BSP_CLOCKS_SOURCE_CLOCK_RCLP:
        {
#if BSP_FEATURE_CGC_ANY_LP_CLK_CAN_BE_SYS_CLK

            return r_cgc_w_get_lp_clk_source();
#else
            if (CRG_TOP->CLK_RCLP_REG_b.RCLP_LOW_SPEED_FORCE == 1)
            {
                return CGC_CLOCK_RCLP;
            }
            return CGC_CLOCK_RCLP_512K;
#endif
        }

#if BSP_PRV_PLL_SUPPORTED
        case BSP_CLOCKS_SOURCE_CLOCK_PLL:
        {
            return CGC_CLOCK_PLL;
        }
#endif                                 /* BSP_PRV_PLL_SUPPORTED */

        default:
        {
            BSP_CHECK_DEBUG(0);
            break;
        }
    }

    return (cgc_clock_t) CGC_W_PRV_NUM_CLOCKS;
}

/*******************************************************************************************************************//**
 * Configures interrupts and ensures required interrupts are enabled.
 *
 * @param[in]  p_instance_ctrl     Pointer to instance control block
 * @param[in]  p_extend            Pointer to the extended configuration structure
 **********************************************************************************************************************/
static void r_cgc_w_open_irq_cfg (cgc_w_instance_ctrl_t * const p_instance_ctrl, cgc_w_extended_cfg_t * const p_extend)
{
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    if (p_extend->xtalm_ok_irq >= 0)
    {
        R_BSP_IrqCfgEnable(p_extend->xtalm_ok_irq, p_extend->xtalm_ok_ipl, p_instance_ctrl);
    }
#endif

#if BSP_PRV_PLL_SUPPORTED
    if (p_extend->pllsys_ok_irq >= 0)
    {
        R_BSP_IrqCfgEnable(p_extend->pllsys_ok_irq, p_extend->pllsys_ok_ipl, p_instance_ctrl);
    }
#endif
}

/*******************************************************************************************************************//**
 * Disables an interrupt.
 *
 * @param[in]  p_extend     Pointer to the extended configuration structure
 **********************************************************************************************************************/
static void r_cgc_w_close_irq_cfg (cgc_w_extended_cfg_t * const p_extend)
{
#if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    if (p_extend->xtalm_ok_irq >= 0)
    {
        R_BSP_IrqDisable(p_extend->xtalm_ok_irq);
        R_FSP_IsrContextSet(p_extend->xtalm_ok_irq, NULL);
    }
#endif

#if BSP_PRV_PLL_SUPPORTED
    if (p_extend->pllsys_ok_irq >= 0)
    {
        R_BSP_IrqDisable(p_extend->pllsys_ok_irq);
        R_FSP_IsrContextSet(p_extend->pllsys_ok_irq, NULL);
    }
#endif
}

/*******************************************************************************************************************//**
 * Clears interrupt flag and calls a callback to notify application of the event.
 *
 * @param[in]  event                   Event that triggered the ISR
 **********************************************************************************************************************/
static void r_cgc_w_osc_ok_common_isr (cgc_w_osc_ok_event_t event)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    cgc_w_instance_ctrl_t * p_instance_ctrl = (cgc_w_instance_ctrl_t *) R_FSP_IsrContextGet(R_FSP_CurrentIrqGet());

    /* Clear the BSP IRQ Flag     */
    R_BSP_IrqStatusClear(R_FSP_CurrentIrqGet());

    cgc_w_osc_ok_callback_args_t args;

    if ((NULL != p_instance_ctrl) && (NULL != p_instance_ctrl->p_extend))
    {
        args.event     = event;
        args.p_context = p_instance_ctrl->p_context;

        /* If a callback was provided, call it with the argument */
        if (NULL != ((cgc_w_extended_cfg_t *) p_instance_ctrl->p_extend)->p_callback)
        {
            ((cgc_w_extended_cfg_t *) p_instance_ctrl->p_extend)->p_callback(&args);
        }
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * This function implements maskable interrupt handler for XtalM Settling
 *
 **********************************************************************************************************************/
void cgc_w_xtalm_ok_isr (void)
{
    r_cgc_w_osc_ok_common_isr(CGC_W_EVENT_XTALM_OK);
}

/*******************************************************************************************************************//**
 * This function implements maskable interrupt handler for PLLSYS Locking
 *
 **********************************************************************************************************************/
void cgc_w_pllsys_ok_isr (void)
{
    r_cgc_w_osc_ok_common_isr(CGC_W_EVENT_PLLSYS_OK);
}
