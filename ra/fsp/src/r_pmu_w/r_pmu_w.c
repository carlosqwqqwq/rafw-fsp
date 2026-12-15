/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pmu_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** "PMU" in ASCII, used to determine if the channel is open. */
#define PMU_W_OPENED    (0x504D55U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function declarations
 **********************************************************************************************************************/

static fsp_err_t r_pmu_w_configure_rail(pmu_w_instance_ctrl_t * const p_instance_ctrl,
                                        pmu_rails_t                   rail,
                                        pmu_rail_cfg_t const * const  p_rail_cfg);
static fsp_err_t r_pmu_w_configure_rails(pmu_w_instance_ctrl_t * const      p_instance_ctrl,
                                         pmu_w_extended_cfg_t const * const p_extend);
static void r_pmu_w_rail_state_reset(pmu_w_instance_ctrl_t * const p_instance_ctrl);
static void r_pmu_w_rail_state_save(pmu_w_instance_ctrl_t * const     p_instance_ctrl,
                                    pmu_rails_t                       rail,
                                    bsp_rail_voltage_pwr_rail_state_t state);
static void r_pmu_w_rail_state_get(pmu_w_instance_ctrl_t const * const p_instance_ctrl,
                                   pmu_rails_t                         rail,
                                   bsp_rail_voltage_pwr_rail_state_t * p_state);
static void r_pmu_w_enable_rail(pmu_w_instance_ctrl_t * const p_instance_ctrl, pmu_rails_t rail);

/***********************************************************************************************************************
 * ISR prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* PMU implementation of PMU interface. */
const pmu_api_t g_pmu_on_pmu_w =
{
    .open        = R_PMU_W_Open,
    .reconfigure = R_PMU_W_Reconfigure,
    .enable      = R_PMU_W_Enable,
    .disable     = R_PMU_W_Disable,
    .statusGet   = R_PMU_W_StatusGet,
    .close       = R_PMU_W_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup PMU_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize the PMU driver and apply the initial rail configuration.
 *
 * Initial rail-specific configuration is applied, but rail states are
 * not changed by this function. Call R_PMU_W_Enable() or R_PMU_W_Disable()
 * to change a rail state explicitly.
 *
 * Implements @ref pmu_api_t::open.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_Open
 *
 * @retval FSP_SUCCESS               PMU driver initialised successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl, p_cfg, or p_cfg->p_extend is NULL.
 * @retval FSP_ERR_ALREADY_OPEN      Driver is already open.
 * @retval FSP_ERR_INVALID_ARGUMENT  A rail configuration parameter is out of range.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Open (pmu_ctrl_t * const p_ctrl, pmu_cfg_t const * const p_cfg)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(PMU_W_OPENED != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    p_instance_ctrl->p_cfg = p_cfg;

    /* Clear the rail states saved in the driver instance */
    r_pmu_w_rail_state_reset(p_instance_ctrl);

    /* Configure all power rails that have been defined in the extended configuration */
    fsp_err_t err = r_pmu_w_configure_rails(p_instance_ctrl, p_cfg->p_extend);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Mark driver as open. */
    p_instance_ctrl->open = PMU_W_OPENED;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Re-configure a specific rail at run-time.
 *
 * This function applies the rail-specific attributes contained in p_rail_cfg.
 *
 * Applications should use R_PMU_W_Enable() and R_PMU_W_Disable() to request
 * changes to the current rail state. On devices that support multiple
 * enabled rail states, a non-OFF state in p_rail_cfg can be retained by the HAL
 * and used by a later R_PMU_W_Enable().
 *
 * Implements @ref pmu_api_t::reconfigure.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_Reconfigure
 *
 * @retval FSP_SUCCESS               Rail configured successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl or p_rail_cfg is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT  Rail identifier or configuration is invalid.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Reconfigure (pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_cfg_t const * const p_rail_cfg)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_rail_cfg);
    FSP_ERROR_RETURN(bsp_rail_voltage_is_valid_rail_supply_state(p_rail_cfg->state), FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(PMU_W_OPENED == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((uint32_t) rail < (uint32_t) BSP_RAIL_VOLTAGE_POWER_RAIL_MAX, FSP_ERR_INVALID_ARGUMENT);
#endif

    /* Configure the specified rail */
    fsp_err_t err = r_pmu_w_configure_rail(p_instance_ctrl, rail, p_rail_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable a specific power rail.
 *
 * Implements @ref pmu_api_t::enable.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_Enable
 *
 * @retval FSP_SUCCESS               Rail enabled successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT  Rail identifier is out of range.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Enable (pmu_ctrl_t * const p_ctrl, pmu_rails_t rail)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(PMU_W_OPENED == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((uint32_t) rail < (uint32_t) BSP_RAIL_VOLTAGE_POWER_RAIL_MAX, FSP_ERR_INVALID_ARGUMENT);
#endif

    /* Enable the specified rail */
    r_pmu_w_enable_rail(p_instance_ctrl, rail);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable a specific power rail.
 *
 * Implements @ref pmu_api_t::disable.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_Disable
 *
 * @retval FSP_SUCCESS               Rail disabled successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT  Rail identifier is out of range.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Disable (pmu_ctrl_t * const p_ctrl, pmu_rails_t rail)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(PMU_W_OPENED == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((uint32_t) rail < (uint32_t) BSP_RAIL_VOLTAGE_POWER_RAIL_MAX, FSP_ERR_INVALID_ARGUMENT);
#endif

    FSP_PARAMETER_NOT_USED(p_instance_ctrl);

    bsp_rail_voltage_rail_supply_disable(rail);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current status of a specific power rail.
 *
 * Implements @ref pmu_api_t::statusGet.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_StatusGet
 *
 * @retval FSP_SUCCESS               Status retrieved successfully.
 * @retval FSP_ERR_ASSERTION         p_ctrl or p_rail_status is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT  Rail identifier is out of range.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_StatusGet (pmu_ctrl_t * const p_ctrl, pmu_rails_t rail, pmu_rail_status_t * const p_rail_status)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ASSERT(NULL != p_rail_status);
    FSP_ERROR_RETURN(PMU_W_OPENED == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((uint32_t) rail < (uint32_t) BSP_RAIL_VOLTAGE_POWER_RAIL_MAX, FSP_ERR_INVALID_ARGUMENT);
#endif

    FSP_PARAMETER_NOT_USED(p_instance_ctrl);

    bsp_rail_voltage_rail_status_get(rail, p_rail_status);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Close the PMU driver.
 *
 * Implements @ref pmu_api_t::close.
 *
 * Example:
 * @snippet r_pmu_w_example.c R_PMU_W_Close
 *
 * @retval FSP_SUCCESS               PMU driver closed.
 * @retval FSP_ERR_ASSERTION         p_ctrl is NULL.
 * @retval FSP_ERR_NOT_OPEN          Driver is not open.
 **********************************************************************************************************************/
fsp_err_t R_PMU_W_Close (pmu_ctrl_t * const p_ctrl)
{
    pmu_w_instance_ctrl_t * p_instance_ctrl = (pmu_w_instance_ctrl_t *) p_ctrl;

#if PMU_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(PMU_W_OPENED == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_instance_ctrl->open = 0U;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end defgroup PMU_W)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Enable the specified power rail.
 *
 * @param[in] p_instance_ctrl  Pointer to the PMU instance control block.
 * @param[in] rail             Power rail to enable.
 **********************************************************************************************************************/
static void r_pmu_w_enable_rail (pmu_w_instance_ctrl_t * const p_instance_ctrl, pmu_rails_t rail)
{
    bsp_rail_voltage_pwr_rail_state_t state;

    /* Load the enable mode stored by configure (defaults to AUTO after reset). */
    r_pmu_w_rail_state_get(p_instance_ctrl, rail, &state);

    /* Enable the specified rail with the stored mode. */
    bsp_rail_voltage_rail_supply_enable(rail, state);
}

/*******************************************************************************************************************//**
 * Configure the specified power rail.
 *
 * @param[in] p_instance_ctrl  Pointer to the PMU instance control block.
 * @param[in] rail             Power rail to configure.
 * @param[in] p_rail_cfg       Pointer to the power rail configuration.
 *
 * @retval FSP_SUCCESS                   Rail configured successfully.
 * @retval FSP_ERR_INVALID_ARGUMENT      Rail identifier or configuration is invalid.
 * @retval FSP_ERR_INVALID_HW_CONDITION  Rail configuration could not be applied.
 **********************************************************************************************************************/
static fsp_err_t r_pmu_w_configure_rail (pmu_w_instance_ctrl_t * const p_instance_ctrl,
                                         pmu_rails_t                   rail,
                                         pmu_rail_cfg_t const * const  p_rail_cfg)
{
    fsp_err_t err = bsp_rail_voltage_rail_configure(rail, p_rail_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    /* Save the enable mode only when state is not OFF (OFF is not a valid enable mode). */
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF != p_rail_cfg->state)
    {
        r_pmu_w_rail_state_save(p_instance_ctrl, rail, p_rail_cfg->state);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Configure all power rails that have been defined in the extended configuration.
 *
 * @param[in] p_instance_ctrl  Pointer to the PMU instance control block.
 * @param[in] p_extend         Pointer to the PMU extended configuration.
 *
 * @retval FSP_SUCCESS                   All configured rails were applied successfully.
 * @retval FSP_ERR_INVALID_ARGUMENT      A rail identifier or configuration is invalid.
 * @retval FSP_ERR_INVALID_HW_CONDITION  A rail configuration could not be applied.
 **********************************************************************************************************************/
static fsp_err_t r_pmu_w_configure_rails (pmu_w_instance_ctrl_t * const      p_instance_ctrl,
                                          pmu_w_extended_cfg_t const * const p_extend)
{
    for (uint32_t i = 0U; i < BSP_RAIL_VOLTAGE_POWER_RAIL_MAX; i++)
    {
        bsp_rail_voltage_power_rails_t rail = (bsp_rail_voltage_power_rails_t) i;

        if (NULL != p_extend->p_rails[rail])
        {
            fsp_err_t err = r_pmu_w_configure_rail(p_instance_ctrl, (pmu_rails_t) rail, p_extend->p_rails[rail]);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
        }
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Clear the rail states in p_instance_ctrl to the default state (AUTO).
 *
 * @param[in,out] p_instance_ctrl  Pointer to the PMU instance control block.
 **********************************************************************************************************************/
static void r_pmu_w_rail_state_reset (pmu_w_instance_ctrl_t * const p_instance_ctrl)
{
    for (uint32_t i = 0U; i < BSP_RAIL_VOLTAGE_POWER_RAIL_MAX; i++)
    {
        bsp_rail_voltage_power_rails_t rail = (bsp_rail_voltage_power_rails_t) i;

        p_instance_ctrl->states[rail] = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_AUTO;
    }
}

/*******************************************************************************************************************//**
 * Get the stored rail state from p_instance_ctrl.
 *
 * @param[in]  p_instance_ctrl  Pointer to the PMU instance control block.
 * @param[in]  rail             Power rail for which to get the state.
 * @param[out] p_state          Pointer to receive the stored rail state.
 **********************************************************************************************************************/
static void r_pmu_w_rail_state_get (pmu_w_instance_ctrl_t const * const p_instance_ctrl,
                                    pmu_rails_t                         rail,
                                    bsp_rail_voltage_pwr_rail_state_t * p_state)
{
    *p_state = p_instance_ctrl->states[rail];
}

/*******************************************************************************************************************//**
 * Save a rail state in p_instance_ctrl.
 *
 * @param[in,out] p_instance_ctrl  Pointer to the PMU instance control block.
 * @param[in]     rail             Power rail for which to save the state.
 * @param[in]     state            Rail state to save.
 **********************************************************************************************************************/
static void r_pmu_w_rail_state_save (pmu_w_instance_ctrl_t * const     p_instance_ctrl,
                                     pmu_rails_t                       rail,
                                     bsp_rail_voltage_pwr_rail_state_t state)
{
    p_instance_ctrl->states[rail] = state;
}
