/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_PMU_API_H
#define R_PMU_API_H

/*******************************************************************************************************************//**
 * @ingroup RENESAS_POWER_INTERFACES
 * @defgroup PMU_API PMU Interface
 * @brief Interface for the Power Management Unit rails.
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"

FSP_HEADER

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Power rails type. */
typedef bsp_rail_voltage_power_rails_t pmu_rails_t;

/** Rail configuration structure. */
typedef bsp_rail_voltage_rail_cfg_t pmu_rail_cfg_t;

/** Rail status structure. */
typedef bsp_rail_voltage_rail_status_t pmu_rail_status_t;

/** PMU interface configuration. */
typedef struct st_pmu_cfg
{
    void const * p_extend;             ///< Device hardware dependent configuration
} pmu_cfg_t;

/** PMU control block. Allocate an instance specific control block to pass into the PMU API calls.
 */
typedef void pmu_ctrl_t;

/** Shared Interface definition for PMU. */
typedef struct st_pmu_api
{
    /** Initialize the PMU driver and apply the initial rail configuration.
     *
     * @param[in]  p_ctrl  Pointer to the PMU control block.
     * @param[in]  p_cfg   Pointer to the PMU configuration structure.
     */
    fsp_err_t (* open)(pmu_ctrl_t * const p_ctrl, pmu_cfg_t const * const p_cfg);

    /** Re-configure a specific power rail at run-time.
     *
     * @param[in]  p_ctrl      Pointer to the PMU control block.
     * @param[in]  rail        Power rail to configure.
     * @param[in]  p_rail_cfg  Pointer to the power rail configuration structure.
     */
    fsp_err_t (* reconfigure)(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_cfg_t const * const p_rail_cfg);

    /** Enable a specific power rail.
     *
     * @param[in]  p_ctrl  Pointer to the PMU control block.
     * @param[in]  rail    Power rail to enable.
     */
    fsp_err_t (* enable)(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail);

    /** Disable a specific power rail.
     *
     * @param[in]  p_ctrl  Pointer to the PMU control block.
     * @param[in]  rail    Power rail to disable.
     */
    fsp_err_t (* disable)(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail);

    /** Get the current status of a specific power rail.
     *
     * @param[in]  p_ctrl      Pointer to the PMU control block.
     * @param[in]  rail        Power rail for which to get the status.
     * @param[out] p_status    Pointer to the power rail status structure.
     */
    fsp_err_t (* statusGet)(pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_status_t * const p_rail_status);

    /** Close the PMU driver.
     *
     * @param[in]  p_ctrl  Pointer to the PMU control block.
     */
    fsp_err_t (* close)(pmu_ctrl_t * const p_ctrl);
} pmu_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_pmu_instance
{
    pmu_ctrl_t      * p_ctrl;          ///< Pointer to the control structure for this instance
    pmu_cfg_t const * p_cfg;           ///< Pointer to the configuration structure for this instance
    pmu_api_t const * p_api;           ///< Pointer to the API structure for this instance
} pmu_instance_t;

FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end defgroup PMU_API)
 **********************************************************************************************************************/
