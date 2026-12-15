/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef RM_FREERTOS_PORT_TESTS_PM_FUNCTIONS_H
#define RM_FREERTOS_PORT_TESTS_PM_FUNCTIONS_H

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
#include "FreeRTOS.h"

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
#if BSP_CFG_USE_SYS_TIMER
extern volatile uint32_t ulTimeSpentSleepingInTicks;
#endif

/***********************************************************************************************************************
 * Function prototypes
 ***********************************************************************************************************************/
#if configUSE_TICKLESS_IDLE
fsp_err_t pm_sleep_enter(uint32_t lp_clock_periods);
bool      pm_debugger_attached(void);

#endif
#endif                                 /* RM_FREERTOS_PORT_TESTS_PM_FUNCTIONS_H */
