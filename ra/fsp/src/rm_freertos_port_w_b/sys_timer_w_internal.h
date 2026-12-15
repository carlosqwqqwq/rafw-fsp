/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef SYS_TIMER_INTERNAL_H_
#define SYS_TIMER_INTERNAL_H_

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
#include "bsp_api.h"

#if BSP_CFG_USE_SYS_TIMER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
 #if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1

  #define TIMER_MAX_RELOAD_VAL    TIMER7_TIMER7_THRESHOLD_REG_TIM_RELOAD_Msk
  #define LP_CNT_NATIVE_MASK      (TIMER7_TIMER7_TIMER_VAL_REG_TIM_TIMER_VALUE_Msk >> \
                                   TIMER7_TIMER7_TIMER_VAL_REG_TIM_TIMER_VALUE_Pos)
 #elif BSP_MCU_GROUP_RA6B2

  #define TIMER_MAX_RELOAD_VAL    TIMER6_TIMER6_THRESHOLD_REG_TIM_RELOAD_Msk
  #define LP_CNT_NATIVE_MASK      (TIMER6_TIMER6_TIMER_VAL_REG_TIM_TIMER_VALUE_Msk >> \
                                   TIMER6_TIMER6_TIMER_VAL_REG_TIM_TIMER_VALUE_Pos)
 #endif

#endif                                 /* BSP_CFG_USE_SYS_TIMER */

#endif                                 /* SYS_TIMER_INTERNAL_H_ */
