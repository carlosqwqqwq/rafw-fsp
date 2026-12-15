/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup PMU_W
 * @{
 **********************************************************************************************************************/

#ifndef R_PMU_W_H
#define R_PMU_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pmu_api.h"
#include "r_pmu_w_cfg.h"

/** Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Extended PMU interface configuration. */
typedef struct st_pmu_w_extended_cfg
{
    pmu_rail_cfg_t const * p_rails[BSP_RAIL_VOLTAGE_POWER_RAIL_MAX];
} pmu_w_extended_cfg_t;

/** PMU instance control block. DO NOT INITIALIZE.  Initialization occurs when @ref pmu_api_t::open is called. */
typedef struct st_pmu_w_instance_ctrl
{
    uint32_t          open;            ///< Indicates whether the open() API has been successfully called.
    pmu_cfg_t const * p_cfg;           ///< Pointer to the configuration structure.

    /** Power rail state configuration used when r_pmu_w driver enabling the power rail. */
    bsp_rail_voltage_pwr_rail_state_t states[BSP_RAIL_VOLTAGE_POWER_RAIL_MAX];
} pmu_w_instance_ctrl_t;

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const pmu_api_t g_pmu_on_pmu_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Open(pmu_ctrl_t * const p_ctrl, pmu_cfg_t const * const p_cfg);
fsp_err_t R_PMU_W_Reconfigure(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_cfg_t const * const p_rail_cfg);
fsp_err_t R_PMU_W_Enable(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail);
fsp_err_t R_PMU_W_Disable(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail);
fsp_err_t R_PMU_W_StatusGet(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_status_t * const p_rail_status);
fsp_err_t R_PMU_W_Close(pmu_ctrl_t * const p_ctrl);

/** Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end addtogroup PMU_W)
 **********************************************************************************************************************/
