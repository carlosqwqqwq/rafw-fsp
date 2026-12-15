/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef BSP_RAIL_VOLTAGE_H
#define BSP_RAIL_VOLTAGE_H

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include "bsp_api.h"

#if BSP_MCU_GROUP_RA6B1
 #include "../ra6b1/bsp_rail_voltage.h"
#elif BSP_MCU_GROUP_RA6U1
 #include "../ra6u1/bsp_rail_voltage.h"
#endif

#endif                                 /* BSP_RAIL_VOLTAGE_H */
