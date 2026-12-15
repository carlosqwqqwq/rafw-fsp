/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef SYS_TIMER_H_
#define SYS_TIMER_H_

#if BSP_CFG_USE_SYS_TIMER

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
 #include "r_tim_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global variables (to be accessed by other files)
 ***********************************************************************************************************************/

/**********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

/* System Timer Callback. */
void sys_timer_callback(timer_callback_args_t * p_args);

/**
 * \brief Start the OS timer.
 *
 */
void sys_timer_start(void);

/**
 * \brief Stop the OS timer.
 *
 */
void sys_timer_stop(void);

/**
 * \brief Set OS timer trigger
 *
 * \param[in] trigger The new timer trigger
 */
void sys_timer_set_trigger(uint32_t trigger);

/**
 * \brief Get the current count of the OS timer
 *
 * \return The current count of the OS timer
 */
uint32_t sys_timer_get_count(void);

 #if configUSE_TICKLESS_IDLE

/**
 * \brief Calculate how many ticks have passed since the time the system entered sleep or idle
 *        mode and update OS
 *
 * \return The number of ticks spent while sleeping
 */
uint32_t sys_timer_update_slept_time(void);

/**
 * \brief Clear the interrupt triggered by the OS timer.
 *
 */
void sys_timer_irq_clear(void);

 #endif
#endif

#endif                                 /* SYS_TIMER_H_ */
