/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
#include "bsp_api.h"

#ifndef OS_TICK_PERIOD
 #define OS_TICK_PERIOD    (configSYSTICK_CLOCK_HZ / configTICK_RATE_HZ)
#endif

#if BSP_CFG_USE_SYS_TIMER
 #include "FreeRTOS.h"
 #include "task.h"
 #include "sys_timer_w.h"
 #include "sys_timer_w_internal.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* The new timer reload value cannot be written to the timer until the previous reload value has been
 * synchronized. The synchronization may take up to 2 clock cycles, so a margin of one additional timer value
 * must be allowed.
 */
 #define TICK_GUARD_PRESC_LIM           (3)
 #if BSP_MCU_GROUP_RA6B2
  #define TIMER_ADDRESS_OFFSET_RA6B2    ((TIMER3_BASE - TIMER2_BASE) - (TIMER2_BASE - TIMER_BASE))
 #endif

/* DEVICE_FAMILY */

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static uint32_t sys_timer_advance_time_compute(uint32_t * trigger);
static void     sys_timer_advance_time_apply(uint32_t trigger);
static uint32_t sys_timer_advance_time(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
extern timer_cfg_t const * const     gp_rtos_timw_cfg;
extern tim_w_instance_ctrl_t * const gp_rtos_timw_ctrl;

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/
uint32_t                 lp_last_trigger;         // counts in prescaled LP cycles
static bool              first_tick_trigger = 1U; // First tick interrupt flag
static volatile uint32_t last_tick_count_register;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void sys_timer_start (void)
{
    lp_last_trigger = LP_CNT_NATIVE_MASK;

    /*
     * Initialize system timer
     */
    R_TIM_W_Open(gp_rtos_timw_ctrl, gp_rtos_timw_cfg);
    R_TIM_W_PeriodSet_light(gp_rtos_timw_ctrl, OS_TICK_PERIOD);
    R_TIM_W_Start(gp_rtos_timw_ctrl);
}

void sys_timer_stop (void)
{
    R_TIM_W_Close(gp_rtos_timw_ctrl);
    first_tick_trigger = 1U;
}

void sys_timer_callback (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    uint32_t ulPreviousMask;
    uint32_t elapsed_ticks;
    uint32_t timer_value = sys_timer_get_count();

    /* First tick interrupt is triggered just to set initial timer threshold value. */
    if (first_tick_trigger == 0U)
    {
        /* If the time elapsed since the last trigger is too small (<= 3 LP clock cycles),
         * the timer update occurred too close to the current threshold and may generate
         * false interrupt. Skip handling to avoid a false tick.
         */
        if (((timer_value - lp_last_trigger) & LP_CNT_NATIVE_MASK) <= TICK_GUARD_PRESC_LIM)
        {
            return;
        }
    }
    else
    {
        first_tick_trigger = 0U;
    }

    ulPreviousMask = portSET_INTERRUPT_MASK_FROM_ISR();

    // if (pm_get_system_sleep_state() == sys_active) //TODO: requires power manager port
    // {
    elapsed_ticks = sys_timer_advance_time();

    /* Assign last tick count registration to a global variable for debugging purposes */
    last_tick_count_register = elapsed_ticks;

    while (elapsed_ticks)
    {
        // xTaskIncrementTick();
        if (xTaskIncrementTick() != pdFALSE)
        {
            /* A context switch is required.  Context switching is performed in
             * the PendSV interrupt.  Pend the PendSV interrupt. */
            SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
        }

        elapsed_ticks--;
    }

    // }

    portCLEAR_INTERRUPT_MASK_FROM_ISR(ulPreviousMask);
}

void sys_timer_set_trigger (uint32_t trigger)
{
    // TODO: Create warning assertion
    // assert(TIMER_MAX_RELOAD_VAL >= trigger);

    R_TIM_W_PeriodSet_light(gp_rtos_timw_ctrl, trigger);
}

uint32_t sys_timer_get_count (void)
{
    timer_status_t status;
    R_TIM_W_StatusGet(gp_rtos_timw_ctrl, &status);

    return status.counter;
}

 #if configUSE_TICKLESS_IDLE
uint32_t sys_timer_update_slept_time (void)
{
    uint32_t trigger;
    uint32_t elapsed_ticks;

    // Calculate time spent sleeping in ticks and the offset in this tick period.
    elapsed_ticks = sys_timer_advance_time_compute(&trigger);

    /* Assign last tick count registration to a global variable for debugging purposes */
    last_tick_count_register = elapsed_ticks;

    // Advance time
    if (elapsed_ticks > 0)
    {
        xTaskIncrementTick();
        vTaskStepTick(elapsed_ticks - 1);
    }

    sys_timer_advance_time_apply(trigger);

    return elapsed_ticks;
}

void sys_timer_irq_clear (void)
{
    uint32_t base_offset = 0U;
  #if (BSP_MCU_GROUP_RA6B2)
    if (gp_rtos_timw_cfg->channel > 1U)
    {
        /*
         * On devices where the timer register blocks from TIMER3 onward use a different
         * base-address offset than TIMER and TIMER2, apply the offset adjustment when the
         * configured system timer channel is greater than 1.
         */
        base_offset = TIMER_ADDRESS_OFFSET_RA6B2;
    }
  #endif

    TIMER_Type * p_reg =
        (TIMER_Type *) (TIMER_BASE + base_offset + (gp_rtos_timw_cfg->channel * (TIMER2_BASE - TIMER_BASE)));
    p_reg->TIMER_CLEAR_REG = TIMER_TIMER_CLEAR_REG_TIM_CLEAR_IRQ_STATUS_Msk;
    R_BSP_IrqClearPending(gp_rtos_timw_cfg->cycle_end_irq);
}

 #endif

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/**
 * \brief Advances time from the previous tick that hit.
 *
 * \details Calculate how many ticks have passed since the last tick.
 *
 * \return uint32_t The number of ticks passed.
 *
 */
static uint32_t sys_timer_advance_time (void)
{
    uint32_t trigger;
    uint32_t elapsed_ticks;

    /*
     * Update OS tick period based on the low power clock frequency (Hz).
     * The low power clock frequency must be updated prior to calling
     * this function by using R_BSP_LPClockUpdate().
     */
    elapsed_ticks = sys_timer_advance_time_compute(&trigger);
    sys_timer_advance_time_apply(trigger);

    return elapsed_ticks;
}

static uint32_t sys_timer_advance_time_compute (uint32_t * trigger)
{
    uint32_t elapsed_time;
    uint32_t tick_offset;
    uint32_t elapsed_ticks;

    uint32_t os_tick_period = OS_TICK_PERIOD;
    uint32_t timer_value    = sys_timer_get_count();

    elapsed_time = (timer_value - lp_last_trigger) & LP_CNT_NATIVE_MASK;

    /* When in Idle mode, the elapsed time period cannot be equal to LP_CNT_NATIVE_MASK!
     * If this happens then it is a "fake" system timer interrupt caused by the 1 LP cycle propagation
     * delay of the internal interrupt of system timer. This interrupt must be ignored!!!
     */                                // if (pm_get_system_sleep_state() != sys_powered_down) { //TODO: requires power manager port
    if (elapsed_time >= (LP_CNT_NATIVE_MASK - 1))
    {
        *trigger = (lp_last_trigger + os_tick_period) & LP_CNT_NATIVE_MASK;

        return 0;
    }

    /* We know that we can be within 1 tick period "earlier" than the system time since we may
     * have to intentionally advance the system time by 1 tick during the trigger programming.
     */                                // TODO: If awaken before the first programmed tick elapses
    if (elapsed_time >= LP_CNT_NATIVE_MASK - os_tick_period)
    {
        *trigger = (lp_last_trigger + os_tick_period) & LP_CNT_NATIVE_MASK;

        return 0;
    }

    elapsed_ticks = elapsed_time / os_tick_period;
    tick_offset   = elapsed_time - (elapsed_ticks * os_tick_period); // Offset in current tick (in prescaled LP cycles).

    // Compute next trigger.
    *trigger = lp_last_trigger + (elapsed_ticks + 1) * os_tick_period;
    if (TICK_GUARD_PRESC_LIM >=
        (os_tick_period - tick_offset)) // Too close in time
    {
        *trigger += os_tick_period;     // Set trigger at the next tick
        elapsed_ticks++;                // Report 1 more tick spent sleeping
    }

    *trigger &= LP_CNT_NATIVE_MASK;     // Make sure it's within limits...

    lp_last_trigger = (*trigger - os_tick_period) & LP_CNT_NATIVE_MASK;

    return elapsed_ticks;
}

static void sys_timer_advance_time_apply (uint32_t trigger)
{
    uint32_t timer_current_value;
    uint32_t diff;
    uint32_t cs = 0;

    /* Disable irqs until the HW timer is programmed with the calculated reload value.
     * In this way, the execution of any higher priority irqs does not delay the current
     * execution context, while the HW timer is running in the background, leading to
     * a lost OS tick situation.
     */
    if ((SCB->ICSR & SCB_ICSR_VECTACTIVE_Msk) != 0)
    {
        cs = portSET_INTERRUPT_MASK_FROM_ISR();
    }
    else
    {
        vPortEnterCritical();
    }

    /* Trigger value must be greater than the current timer value, so a margin of one timer value must be allowed.
     * The value of the timer peripheral may change after reading TIMER_TIMER_VAL_REG and before setting the
     * new reload value when calling sys_timer_set_trigger(), so a margin of a slightly higher timer value must be
     * allowed.
     */
    timer_current_value = (sys_timer_get_count() + TICK_GUARD_PRESC_LIM) & LP_CNT_NATIVE_MASK;
    diff                = (timer_current_value - trigger) & LP_CNT_NATIVE_MASK;

    while (diff <= LP_CNT_NATIVE_MASK / 2)
    {
        uint32_t os_tick_period = OS_TICK_PERIOD;
        trigger += os_tick_period;     // Set trigger at the next tick
        trigger &= LP_CNT_NATIVE_MASK; // Make sure it's within limits...

        timer_current_value = (sys_timer_get_count() + TICK_GUARD_PRESC_LIM) & LP_CNT_NATIVE_MASK;
        diff                = (timer_current_value - trigger) & LP_CNT_NATIVE_MASK;
    }

    sys_timer_set_trigger(trigger);

    /* The timer value may have changed. Check again that the trigger is greater than the current timer value.
     * If it is not, the timer event will not be generated when expected.
     */

    // FSP_ASSERT(trigger != sys_timer_get_count());//TODO: create warning assertion

    if ((SCB->ICSR & SCB_ICSR_VECTACTIVE_Msk) != 0)
    {
        portCLEAR_INTERRUPT_MASK_FROM_ISR(cs);
    }
    else
    {
        vPortExitCritical();
    }
}

#endif                                 /* BSP_CFG_USE_SYS_TIMER */
