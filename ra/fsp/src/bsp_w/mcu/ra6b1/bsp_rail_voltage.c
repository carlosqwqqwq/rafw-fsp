/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "bsp_rail_voltage.h"
#include "bsp_common.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * @addtogroup BSP_MCU
 * @{
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

/** Indicates whether the configuration of the V18_EXT discharge load is enabled. */
static bool g_bsp_rail_voltage_1v8_ext_discharge_cfg_enable = false;

static bool bsp_rail_voltage_is_valid_1v0_level(bsp_rail_voltage_1v0_t voltage_level);
static bool bsp_rail_voltage_is_valid_vdd_level(bsp_rail_voltage_vdd_voltage_t voltage_level);
static bool bsp_rail_voltage_vdd_levels_are_valid(bsp_rail_voltage_vdd_voltages_per_mode_t const * p_voltages);

/*******************************************************************************************************************//**
 * Enable the selected power rail supply with supply_mode.
 *
 * @param[in] rail                  Power rail.
 * @param[in] supply_mode           Power rail supply mode (AUTO, BUCK, BOOST).
 **********************************************************************************************************************/
void bsp_rail_voltage_rail_supply_enable (bsp_rail_voltage_power_rails_t    rail,
                                          bsp_rail_voltage_pwr_rail_state_t supply_mode)
{
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF == supply_mode)
    {
        return;
    }

    switch (rail)
    {
        case BSP_RAIL_VOLTAGE_POWER_RAIL_VDD:
        {
            bsp_rail_voltage_vdd_enable(supply_mode);
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V10:
        {
            bsp_rail_voltage_1v0_enable(supply_mode);
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18:
        {
            bsp_rail_voltage_1v8_enable(supply_mode);
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT:
        {
            /* Discharge must be disabled before enabling V18_EXT. */
            bsp_rail_voltage_1v8_ext_discharge_disable();

            bsp_rail_voltage_1v8_ext_enable(supply_mode);
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Disable the selected power rail supply.
 *
 * @param[in] rail                  Power rail.
 **********************************************************************************************************************/
void bsp_rail_voltage_rail_supply_disable (bsp_rail_voltage_power_rails_t rail)
{
    switch (rail)
    {
        case BSP_RAIL_VOLTAGE_POWER_RAIL_VDD:
        {
            bsp_rail_voltage_vdd_disable();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V10:
        {
            bsp_rail_voltage_1v0_disable();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18:
        {
            bsp_rail_voltage_1v8_disable();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT:
        {
            bsp_rail_voltage_1v8_ext_disable();

            /* Set discharge according to the configuration. Discharge can be enabled while the rail is OFF. */
            (void) bsp_rail_voltage_1v8_ext_discharge_set(bsp_rail_voltage_1v8_ext_discharge_cfg_get());
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Get the current power rail supply state.
 *
 * @param[in]  rail                 Selected power rail.
 * @param[out] p_supply_state       Pointer to current rail supply state (OFF, AUTO, BUCK, BOOST).
 **********************************************************************************************************************/
void bsp_rail_voltage_rail_supply_get (bsp_rail_voltage_power_rails_t      rail,
                                       bsp_rail_voltage_pwr_rail_state_t * p_supply_state)
{
    if (NULL == p_supply_state)
    {
        return;
    }

    switch (rail)
    {
        case BSP_RAIL_VOLTAGE_POWER_RAIL_VDD:
        {
            *p_supply_state = bsp_rail_voltage_vdd_supply_state_get();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V10:
        {
            *p_supply_state = bsp_rail_voltage_1v0_supply_state_get();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18:
        {
            *p_supply_state = bsp_rail_voltage_1v8_supply_state_get();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT:
        {
            *p_supply_state = bsp_rail_voltage_1v8_ext_supply_state_get();
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Configure the V10 rail-specific parameters (voltage level).
 *
 * @param[in] voltage_level         V10 voltage level.
 *
 * @retval FSP_SUCCESS               V10 level was configured.
 * @retval FSP_ERR_INVALID_ARGUMENT  voltage_level is invalid.
 **********************************************************************************************************************/
fsp_err_t bsp_rail_voltage_1v0_configure (bsp_rail_voltage_1v0_t voltage_level)
{
    bool valid = bsp_rail_voltage_is_valid_1v0_level(voltage_level);
    FSP_ERROR_RETURN(valid, FSP_ERR_INVALID_ARGUMENT);

    bsp_rail_voltage_1v0_level_set(voltage_level);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the voltage level of VDD rail for a specific power mode.
 *
 * @param[in] power_state           VDD power mode (ACTIVE, SLEEP, or SNR).
 * @param[in] voltage_level         VDD voltage level.
 *
 * @retval FSP_SUCCESS               VDD level was set.
 * @retval FSP_ERR_INVALID_ARGUMENT  power_state or voltage_level is invalid.
 **********************************************************************************************************************/
fsp_err_t bsp_rail_voltage_vdd_level_set (bsp_rail_voltage_vdd_power_mode_t power_state,
                                          bsp_rail_voltage_vdd_voltage_t    voltage_level)
{
    bool valid = bsp_rail_voltage_is_valid_vdd_level(voltage_level);
    FSP_ERROR_RETURN(valid, FSP_ERR_INVALID_ARGUMENT);

    fsp_err_t err = FSP_SUCCESS;

    switch (power_state)
    {
        case BSP_RAIL_VOLTAGE_VDD_POWER_MODE_ACTIVE:
        {
            bsp_rail_voltage_vdd_active_voltage_level_set(voltage_level);
            break;
        }

        case BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SLEEP:
        {
            bsp_rail_voltage_vdd_sleep_voltage_level_set(voltage_level);
            break;
        }

        case BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SNR:
        {
            bsp_rail_voltage_vdd_snr_voltage_level_set(voltage_level);
            break;
        }

        default:
        {
            err = FSP_ERR_INVALID_ARGUMENT;
        }
    }

    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Configure the VDD rail-specific parameters (voltage levels for all power modes).
 *
 * @param[in] p_voltages            VDD voltage levels for all power modes.
 *
 * @retval FSP_SUCCESS               VDD levels were set.
 * @retval FSP_ERR_INVALID_ARGUMENT  p_voltages is NULL or a voltage level is invalid.
 **********************************************************************************************************************/
fsp_err_t bsp_rail_voltage_vdd_configure (bsp_rail_voltage_vdd_voltages_per_mode_t const * const p_voltages)
{
    FSP_ERROR_RETURN(NULL != p_voltages, FSP_ERR_INVALID_ARGUMENT);

    bool valid = bsp_rail_voltage_vdd_levels_are_valid(p_voltages);
    FSP_ERROR_RETURN(valid, FSP_ERR_INVALID_ARGUMENT);

    fsp_err_t err = bsp_rail_voltage_vdd_level_set(BSP_RAIL_VOLTAGE_VDD_POWER_MODE_ACTIVE, p_voltages->active);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    err = bsp_rail_voltage_vdd_level_set(BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SLEEP, p_voltages->sleep);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    err = bsp_rail_voltage_vdd_level_set(BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SNR, p_voltages->snr);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the voltage levels of VDD rail for all VDD power modes.
 *
 * @param[out] p_voltages            VDD voltage levels for all power modes.
 **********************************************************************************************************************/
void bsp_rail_voltage_vdd_levels_get (bsp_rail_voltage_vdd_voltages_per_mode_t * const p_voltages)
{
    if (NULL == p_voltages)
    {
        return;
    }

    p_voltages->active = bsp_rail_voltage_vdd_active_voltage_level_get();
    p_voltages->sleep  = bsp_rail_voltage_vdd_sleep_voltage_level_get();
    p_voltages->snr    = bsp_rail_voltage_vdd_snr_voltage_level_get();
}

/*******************************************************************************************************************//**
 * Configure the V18_EXT rail-specific parameters (discharge enable).
 *
 * @note The new configuration is not applied immediately if this function is called while the V18_EXT power rail
 *       is active. It takes effect when the power rail is disabled.
 *
 * @param[in] discharge_enable  enable or disable the V18_EXT discharge load.
 **********************************************************************************************************************/
void bsp_rail_voltage_1v8_ext_configure (bool discharge_enable)
{
    bsp_rail_voltage_1v8_ext_discharge_cfg_save(discharge_enable);

    (void) bsp_rail_voltage_1v8_ext_discharge_set(discharge_enable);
}

/*******************************************************************************************************************//**
 * Enable or disable the V18_EXT discharge load.
 *
 * @param[in] enable                True to enable discharge, false to disable discharge.
 *
 * @retval FSP_SUCCESS                   Discharge setting was updated.
 * @retval FSP_ERR_INVALID_HW_CONDITION  V18_EXT rail is not disabled.
 **********************************************************************************************************************/
fsp_err_t bsp_rail_voltage_1v8_ext_discharge_set (bool enable)
{
    if (enable)
    {
        FSP_ERROR_RETURN(BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF == bsp_rail_voltage_1v8_ext_supply_state_get(),
                         FSP_ERR_INVALID_HW_CONDITION);

        bsp_rail_voltage_1v8_ext_discharge_enable();
    }
    else
    {
        bsp_rail_voltage_1v8_ext_discharge_disable();
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Save the configuration of V18_EXT discharge load.
 *
 * @param[in] enable  True to enable discharge, false to disable discharge.
 **********************************************************************************************************************/
void bsp_rail_voltage_1v8_ext_discharge_cfg_save (bool enable)
{
    g_bsp_rail_voltage_1v8_ext_discharge_cfg_enable = enable;
}

/*******************************************************************************************************************//**
 * Get the configuration of V18_EXT discharge load.
 *
 * @return bool       Indicates whether discharge is enabled.
 **********************************************************************************************************************/
bool bsp_rail_voltage_1v8_ext_discharge_cfg_get (void)
{
    return g_bsp_rail_voltage_1v8_ext_discharge_cfg_enable;
}

/*******************************************************************************************************************//**
 * Configure a power rail using the generic per-rail configuration structure.
 *
 * @param[in] rail        Power rail to configure.
 * @param[in] p_rail_cfg  Per-rail configuration (supply state + rail-specific parameters).
 *
 * @retval FSP_SUCCESS               Rail was configured.
 * @retval FSP_ERR_INVALID_ARGUMENT  p_rail_cfg is NULL, rail is invalid, or a parameter is out of range.
 **********************************************************************************************************************/
fsp_err_t bsp_rail_voltage_rail_configure (bsp_rail_voltage_power_rails_t            rail,
                                           bsp_rail_voltage_rail_cfg_t const * const p_rail_cfg)
{
    FSP_ERROR_RETURN(NULL != p_rail_cfg, FSP_ERR_INVALID_ARGUMENT);

    fsp_err_t err = FSP_SUCCESS;

    switch (rail)
    {
        case BSP_RAIL_VOLTAGE_POWER_RAIL_VDD:
        {
            err = bsp_rail_voltage_vdd_configure(&p_rail_cfg->specific.vdd.voltages);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V10:
        {
            err = bsp_rail_voltage_1v0_configure(p_rail_cfg->specific.v10.voltage);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18:
        {
            /* V18 has no rail-specific configuration. */
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT:
        {
            bsp_rail_voltage_1v8_ext_configure(p_rail_cfg->specific.v18_ext.discharge_enable);
            break;
        }

        default:
        {
            err = FSP_ERR_INVALID_ARGUMENT;
        }
    }

    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Read back the current hardware state and rail-specific parameters for a power rail.
 *
 * @param[in]  rail           Power rail to query.
 * @param[out] p_rail_status  Filled with supply state and rail-specific parameters.
 **********************************************************************************************************************/
void bsp_rail_voltage_rail_status_get (bsp_rail_voltage_power_rails_t         rail,
                                       bsp_rail_voltage_rail_status_t * const p_rail_status)
{
    if (NULL == p_rail_status)
    {
        return;
    }

    bsp_rail_voltage_rail_supply_get(rail, &p_rail_status->state);

    switch (rail)
    {
        case BSP_RAIL_VOLTAGE_POWER_RAIL_VDD:
        {
            p_rail_status->specific.vdd.voltages.active = bsp_rail_voltage_vdd_active_voltage_level_get();
            p_rail_status->specific.vdd.voltages.sleep  = bsp_rail_voltage_vdd_sleep_voltage_level_get();
            p_rail_status->specific.vdd.voltages.snr    = bsp_rail_voltage_vdd_snr_voltage_level_get();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V10:
        {
            p_rail_status->specific.v10.voltage = bsp_rail_voltage_1v0_level_get();
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18:
        {
            /* V18 has no rail-specific configuration. */
            break;
        }

        case BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT:
        {
            p_rail_status->specific.v18_ext.discharge_enable = bsp_rail_voltage_is_1v8_ext_discharge_enabled();
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Check whether the power rail supply state is within the valid range.
 *
 * @param[in] supply_state  Power rail supply state.
 *
 * @return bool   Indicates whether the specified power rail supply state (supply_state) is within the valid range.
 **********************************************************************************************************************/
bool bsp_rail_voltage_is_valid_rail_supply_state (bsp_rail_voltage_pwr_rail_state_t supply_state)
{
    return (uint32_t) supply_state < (uint32_t) BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_MAX;
}

/*******************************************************************************************************************//**
 * Check whether the 1V0 power rail voltage level is within the valid range.
 *
 * @param[in] voltage_level  The 1V0 power rail voltage level.
 *
 * @return bool  Indicates whether the specified 1V0 power rail voltage level is within the valid range.
 **********************************************************************************************************************/
static bool bsp_rail_voltage_is_valid_1v0_level (bsp_rail_voltage_1v0_t voltage_level)
{
    return (uint32_t) voltage_level < (uint32_t) BSP_RAIL_VOLTAGE_1V0_VOLTAGE_MAX;
}

/*******************************************************************************************************************//**
 * Check whether the VDD power rail voltage level is within the valid range.
 *
 * @param[in] voltage_level  The VDD power rail voltage level.
 *
 * @return bool  Indicates whether the specified VDD power rail voltage level is within the valid range.
 **********************************************************************************************************************/
static bool bsp_rail_voltage_is_valid_vdd_level (bsp_rail_voltage_vdd_voltage_t voltage_level)
{
    return (uint32_t) voltage_level < (uint32_t) BSP_RAIL_VOLTAGE_VDD_VOLTAGE_MAX;
}

/*******************************************************************************************************************//**
 * Check whether the VDD power rail voltage levels for all modes are within the valid range.
 *
 * @param[in] p_voltages  Pointer to the VDD power rail voltage levels in Active, Sleep, and Sense-and-React
 *                        power states.
 *
 * @retval true   All specified VDD power rail voltage levels are within the valid range.
 * @retval false  One or more specified VDD power rail voltage levels are outside the valid range.
 **********************************************************************************************************************/
static bool bsp_rail_voltage_vdd_levels_are_valid (bsp_rail_voltage_vdd_voltages_per_mode_t const * p_voltages)
{
    return bsp_rail_voltage_is_valid_vdd_level(p_voltages->active) &&
           bsp_rail_voltage_is_valid_vdd_level(p_voltages->sleep) &&
           bsp_rail_voltage_is_valid_vdd_level(p_voltages->snr);
}

/** @} (end addtogroup BSP_MCU) */
