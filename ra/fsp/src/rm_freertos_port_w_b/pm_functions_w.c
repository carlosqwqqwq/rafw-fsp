/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
#include "pm_functions_w.h"
#include "sys_timer_w.h"

#if configUSE_TICKLESS_IDLE && BSP_CFG_USE_SYS_TIMER
 #include "r_pm.h"
#endif

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/
#if configUSE_TICKLESS_IDLE
 #if BSP_CFG_USE_SYS_TIMER
static void pm_refresh_wdog(void);

 #endif
#endif

/***********************************************************************************************************************
 * Macro Definitions
 **********************************************************************************************************************/
#if configUSE_TICKLESS_IDLE
 #define PM_NUM_OF_WAKEUP_SOURCES         (2U)
 #define WDOG_W_MAX_RELOAD_VAL            (WDTSYS_WDTSYS_REG_WDTSYS_VAL_Msk >> WDTSYS_WDTSYS_REG_WDTSYS_VAL_Pos)
 #define WDOG_W_WRITE_BUSY_FIELD          (WDTSYS->WDTSYS_CTRL_REG_b.WDTSYS_WRITE_BUSY)
 #define TIM_W_INTERNAL_SYNC_LP_CLOCKS    (3U)

/*
 * Measured wake-up latency from sleep entry to software execution
 * is 221.25 us.
 * Since the system timer uses the 32 kHz RCX clock, this corresponds
 * to 7 LPC cycles, which must be deducted from
 * each sleep period calculation.
 */
 #define PM_WAKEUP_TIME                   (7U)
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct st_pm_sys_clk_info
{
    uint32_t    amba_reg;
    uint8_t     sys_clk_sel;
} pm_sys_clk_info_t;

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
#if BSP_CFG_USE_SYS_TIMER
volatile uint32_t ulTimeSpentSleepingInTicks;
#endif

#if configUSE_TICKLESS_IDLE
 #if BSP_CFG_USE_SYS_TIMER
extern void R_BSP_WarmStart(bsp_warm_start_event_t event);

extern timer_cfg_t const * const  gp_rtos_timw_cfg;
extern pm_instance_ctrl_t * const gp_rtos_pm_ctrl;
extern uint32_t lp_last_trigger;

static void      rm_get_sys_clock(pm_sys_clk_info_t * p_sys_clk_info);
static fsp_err_t rm_restore_sys_clock(const pm_sys_clk_info_t * p_sys_clk_info);

fsp_err_t pm_sleep_enter (uint32_t lp_clock_periods)
{
    fsp_err_t          err           = FSP_SUCCESS;
    uint32_t           counter_value = sys_timer_get_count();
    uint32_t           sleep_period;
    pm_sys_clk_info_t  sys_clk_info;

    pm_refresh_wdog();

    sleep_period = lp_clock_periods + lp_last_trigger - PM_WAKEUP_TIME;

    sys_timer_set_trigger(sleep_period);

    /* The timer module requires 3 LP clock cycles to internally sync the values written to its registers.
     * Therefore, if the timer count is sufficiently close to the previous trigger point, there is not
     * enough time to prevent the interrupt by updating the trigger. Therefore, we need to delay sleep until
     * the interrupt occurs, otherwise sleep may be blocked. If the counter value is already greater than the
     * last trigger, then the interrupt has already occurred, and we can clear it without any delays.
     */
    if ((counter_value > lp_last_trigger) || (lp_last_trigger - counter_value <= TIM_W_INTERNAL_SYNC_LP_CLOCKS))
    {
        sys_timer_irq_clear();
    }

    /* Pre-Sleep hook for application. */
    R_BSP_WarmStart(BSP_WARM_PM_SLEEP);

    /* Backup current sys_clock configuration. */
    rm_get_sys_clock(&sys_clk_info);

    /** Enter sleep mode. */
    err = R_PM_ModeEnter(gp_rtos_pm_ctrl);

    /* Restore sys_clock according to the backup information. */
    rm_restore_sys_clock(&sys_clk_info);

    /* Sleep mode will reset the wdt freeze state, so we need to freeze it again after wakeup. */
    R_BSP_PeripheralFreeze(BSP_FREEZE_PERIPHERAL_SYS_WDOG);
    pm_refresh_wdog();

    ulTimeSpentSleepingInTicks = sys_timer_update_slept_time();
    sys_timer_irq_clear();

    __enable_irq();

    /* Post-Sleep hook for application. */
    R_BSP_WarmStart(BSP_WARM_PM_WOKENUP);

    return err;
}

bool pm_debugger_attached (void)
{
    uint32_t            idx;
    uint32_t            pending;
    bsp_pd_ctrl_entry_t entry =
    {
        BSP_PD_CTRL_TRIG_SELECT_PERIPHERAL,
        BSP_PD_CTRL_PERIPH_TRIG_DBG,
        (bsp_pd_ctrl_options_t) BSP_PD_CTRL_FILTER_DONT_CARE,
        BSP_PD_CTRL_MASTER_SYSCPU,
    };

    if (BSP_PD_CTRL_SUCCESS == bsp_pd_ctrl_entry_find(entry, 0, &idx))
    {
        bsp_pd_ctrl_pending_get(&pending);
        if (pending & (1 << idx))
        {
            uint8_t timeout = UINT8_MAX;
            while (!(CRG_TOP->SYS_STAT_REG & CRG_TOP_SYS_STAT_REG_DBG_IS_ACTIVE_Msk) && timeout--)
            {
                ;
            }

            return timeout ? true : false;
        }
    }

    return false;
}

static void pm_refresh_wdog (void)
{
    uint16_t timeout;

    /* Check the wdt write busy bit and max the counter. */
    for (timeout = UINT16_MAX; WDOG_W_WRITE_BUSY_FIELD && timeout; timeout--)
    {
        /* Wait */
    }

    /* Reload watchdog. */
    WDTSYS->WDTSYS_REG_b.WDTSYS_VAL = WDOG_W_MAX_RELOAD_VAL;
}

static void rm_get_sys_clock (pm_sys_clk_info_t * p_sys_clk_info)
{
    p_sys_clk_info->sys_clk_sel = CRG_TOP->CLK_CTRL_REG_b.SYS_CLK_SEL;
    p_sys_clk_info->amba_reg    = CRG_TOP->CLK_AMBA_REG;
}

static fsp_err_t rm_restore_sys_clock (const pm_sys_clk_info_t * p_sys_clk_info)
{
    fsp_priv_source_clock_t sys_clk_source;

    if (BSP_CLOCKS_SOURCE_CLOCK_RCLP <= p_sys_clk_info->sys_clk_sel)
    {
        return FSP_ERR_UNSUPPORTED;
    }

    if (BSP_CLOCKS_SOURCE_CLOCK_RCHS == p_sys_clk_info->sys_clk_sel)
    {
        /* RCHS mode will not be cleared during sleep (CLK_RCHS_REG[RCHS_SPEED] lies in PD_SLP which remains on during sleep). */
        sys_clk_source = FSP_PRIV_CLOCK_RCHS;
    }
  #if BSP_CLOCK_CFG_MAIN_OSC_POPULATED
    else
    {
        /* Workaround for a HW limitation.
        * Manual activation of XTAL32M to address the issue.
        */
        FSP_HARDWARE_REGISTER_WAIT(XTAL32M->XTAL32M_STATUS_REG_b.XTAL_OSC_OK, 1);

        XTAL32M->XTAL32M_SET_ENABLE_REG = XTAL32M_XTAL32M_ENABLE_REG_LDOXTAL_EN_Msk |
                                        XTAL32M_XTAL32M_ENABLE_REG_EN_XTAL_BIAS_Msk |
                                        XTAL32M_XTAL32M_ENABLE_REG_EN_XTAL_OSC_Msk;

        if (BSP_CLOCKS_SOURCE_CLOCK_XTALM == p_sys_clk_info->sys_clk_sel)
        {
            /* The system clock source is atomically switched to XTAL32M
               when the current system clock source is RCHS. */
            CRG_TOP->CLK_SWITCH2XTAL_REG = 1;
            FSP_HARDWARE_REGISTER_WAIT(CRG_TOP->CLK_CTRL_REG_b.RUNNING_AT_RCHS, 0);

            sys_clk_source = FSP_PRIV_CLOCK_XTALM;
        }
   #if BSP_FEATURE_CGC_HAS_XTALM_DBLR
        else if (BSP_CLOCKS_SOURCE_CLOCK_XTALM_DBLR == p_sys_clk_info->sys_clk_sel)
        {
            /* Enable the 64MHz output to Dcore. */
            XTAL32M->XTAL32M_SET_ENABLE_REG = XTAL32M_XTAL32M_ENABLE_REG_EN_XTAL_CLK_64MHZ_Msk;

            /* The system clock source is atomically switched to XTAL64M
               when the current system clock source is RCHS. */
            CRG_TOP->CLK_SWITCH2XTAL64M_REG = 1;
            FSP_HARDWARE_REGISTER_WAIT(CRG_TOP->CLK_CTRL_REG_b.RUNNING_AT_RCHS, 0);

            sys_clk_source = FSP_PRIV_CLOCK_XTALM_DBLR;
        }
   #endif
   #if BSP_PRV_PLL_SUPPORTED
        else // if (BSP_CLOCKS_SOURCE_CLOCK_PLL == p_sys_clk_info->sys_clk_sel)
        {
            /* The system clock source is atomically switched to XTAL32M
               when the current system clock source is RCHS. */
            CRG_TOP->CLK_SWITCH2XTAL_REG = 1;
            FSP_HARDWARE_REGISTER_WAIT(CRG_TOP->CLK_CTRL_REG_b.RUNNING_AT_RCHS, 0);

            /* Enable PLL. */
            bsp_clock_pll_enable(true);

            while (!bsp_clock_pll_is_locked())
            {
                /* Wait. */
            }

            sys_clk_source = FSP_PRIV_CLOCK_PLL;
        }
   #endif
    }
  #endif

    /* Set sys_clk_source as the system clock because CMAC could have set another source. */
    bsp_clock_set(sys_clk_source, p_sys_clk_info->amba_reg);

    return FSP_SUCCESS;
}

 #endif
#endif

/*******************************************************************************************************************//**
 * @} (end defgroup RM_FREERTOS_PORT_TESTS)
 **********************************************************************************************************************/
