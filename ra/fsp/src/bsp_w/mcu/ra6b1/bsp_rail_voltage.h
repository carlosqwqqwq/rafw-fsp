/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef BSP_RAIL_VOLTAGE_RA6B1_H
#define BSP_RAIL_VOLTAGE_RA6B1_H

/**********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include "bsp_api.h"

/** Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 *********************************************************************************************************************/

/**
 * Hardware power rails.
 */
typedef enum e_bsp_rail_voltage_power_rails
{
    BSP_RAIL_VOLTAGE_POWER_RAIL_VDD     = 0x0, /**< VDD power rail */
    BSP_RAIL_VOLTAGE_POWER_RAIL_V10     = 0x1, /**< V10 power rail */
    BSP_RAIL_VOLTAGE_POWER_RAIL_V18     = 0x2, /**< V18 power rail */
    BSP_RAIL_VOLTAGE_POWER_RAIL_V18_EXT = 0x3, /**< V18_EXT power rail */
    BSP_RAIL_VOLTAGE_POWER_RAIL_MAX,
} bsp_rail_voltage_power_rails_t;

/**
 * Voltage level options (V10).
 */
typedef enum e_bsp_rail_voltage_1v0
{
    BSP_RAIL_VOLTAGE_1V0_VOLTAGE_0V80 = 0, /**< 0.80V */
    BSP_RAIL_VOLTAGE_1V0_VOLTAGE_0V90 = 1, /**< 0.90V */
    BSP_RAIL_VOLTAGE_1V0_VOLTAGE_0V95 = 2, /**< 0.95V */
    BSP_RAIL_VOLTAGE_1V0_VOLTAGE_1V00 = 3, /**< 1.00V */
    BSP_RAIL_VOLTAGE_1V0_VOLTAGE_MAX,
} bsp_rail_voltage_1v0_t;

/**
 * Voltage level options (VDD).
 */
typedef enum e_bsp_rail_voltage_vdd
{
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V500 = 0,  /**< 0.500V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V525 = 1,  /**< 0.525V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V550 = 2,  /**< 0.550V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V575 = 3,  /**< 0.575V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V600 = 4,  /**< 0.600V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V625 = 5,  /**< 0.625V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V650 = 6,  /**< 0.650V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V675 = 7,  /**< 0.675V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V700 = 8,  /**< 0.700V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V725 = 9,  /**< 0.725V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V750 = 10, /**< 0.750V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V775 = 11, /**< 0.775V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V800 = 12, /**< 0.800V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_0V825 = 13, /**< 0.825V */
    BSP_RAIL_VOLTAGE_VDD_VOLTAGE_MAX,        /**< End of VDD voltage level options */
} bsp_rail_voltage_vdd_voltage_t;

/**
 * Voltage level options (DCDC).
 */
typedef enum e_bsp_rail_voltage_vbat_low_level
{
    BSP_RAIL_VOLTAGE_DCDC_VBAT_LOW_LEVEL_2V50 = 0, /**< 2.50V */
    BSP_RAIL_VOLTAGE_DCDC_VBAT_LOW_LEVEL_2V45 = 1, /**< 2.45V */
    BSP_RAIL_VOLTAGE_DCDC_VBAT_LOW_LEVEL_2V40 = 2, /**< 2.40V */
    BSP_RAIL_VOLTAGE_DCDC_VBAT_LOW_LEVEL_2V35 = 3, /**< 2.35V */
    BSP_RAIL_VOLTAGE_DCDC_VBAT_LOW_LEVEL_MAX,      /**< End of DCDC VBAT voltage low level options */
} bsp_rail_voltage_vbat_low_level_t;

/**
 *  VDD power states.
 */
typedef enum e_bsp_rail_voltage_vdd_power_mode
{
    BSP_RAIL_VOLTAGE_VDD_POWER_MODE_ACTIVE = 0x0, /**< VDD voltage level for active power state */
    BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SLEEP  = 0x1, /**< VDD voltage level for sleep power state */
    BSP_RAIL_VOLTAGE_VDD_POWER_MODE_SNR    = 0x2  /**< VDD voltage level for sense-and-react power state */
} bsp_rail_voltage_vdd_power_mode_t;

/**
 * Power rail supply state.
 */
typedef enum e_bsp_rail_voltage_rail_state
{
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF   = 0x0,                               /**< Power rail is OFF */
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_AUTO  = 0x1,                               /**< Power rail is controlled automatically */
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_BUCK  = 0x2,                               /**< Power rail is forced to BUCK mode */
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_BOOST = 0x3,                               /**< Power rail is forced to BOOST mode */
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_MAX,                                       /**< End of rail supply state options */
    BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_ON = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_AUTO, /**< Compatibility alias for ON state */
} bsp_rail_voltage_pwr_rail_state_t;

/**
 * VDD voltage levels for each power mode.
 */
typedef struct st_bsp_rail_voltage_vdd_power_state_levels
{
    bsp_rail_voltage_vdd_voltage_t active; /**< VDD voltage level for active power state */
    bsp_rail_voltage_vdd_voltage_t sleep;  /**< VDD voltage level for sleep power state */
    bsp_rail_voltage_vdd_voltage_t snr;    /**< VDD voltage level for sense-and-react power state */
} bsp_rail_voltage_vdd_voltages_per_mode_t;

/** Rail configuration structure. */
typedef struct st_bsp_rail_voltage_rail_cfg
{
    bsp_rail_voltage_pwr_rail_state_t state; /**< Rail supply state (common to all rails) */
    union
    {
        struct
        {
            bool discharge_enable;     /**< V18_EXT discharge control */
        } v18_ext;

        struct
        {
            bsp_rail_voltage_1v0_t voltage; /**< V10 voltage level */
        } v10;

        struct
        {
            bsp_rail_voltage_vdd_voltages_per_mode_t voltages; /**< VDD voltage levels for each power mode */
        } vdd;
    } specific;                                                /**< Rail-specific parameters (unused for V18) */
} bsp_rail_voltage_rail_cfg_t;

/** Rail status structure. */
typedef bsp_rail_voltage_rail_cfg_t bsp_rail_voltage_rail_status_t;

/***********************************************************************************************************************
 * Exported global functions (to be accessed by other files)
 **********************************************************************************************************************/

/**
 * Wrapper functions of PMU_ANA[POWER_CTRL_REG] register operations.
 */

/*******************************************************************************************************************//**
 * Disable the VDD power rail.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vdd_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.VDD_ENABLE = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF;
}

/*******************************************************************************************************************//**
 * Enable the VDD power rail in the specified supply mode.
 *
 * @param[in] mode  Power rail supply mode.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vdd_enable (bsp_rail_voltage_pwr_rail_state_t mode)
{
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF != mode)
    {
        PMU_ANA->POWER_CTRL_REG_b.VDD_ENABLE = mode;
    }
}

/*******************************************************************************************************************//**
 * Get the current VDD power rail supply state.
 *
 * @return bsp_rail_voltage_pwr_rail_state_t  Current VDD power rail supply state.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_pwr_rail_state_t bsp_rail_voltage_vdd_supply_state_get (void)
{
    return (bsp_rail_voltage_pwr_rail_state_t) PMU_ANA->POWER_CTRL_REG_b.VDD_ENABLE;
}

/*******************************************************************************************************************//**
 * Disable the V10 power rail.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v0_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.V10_ENABLE = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF;
}

/*******************************************************************************************************************//**
 * Enable the V10 power rail in the specified supply mode.
 *
 * @param[in] mode  Power rail supply mode.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v0_enable (bsp_rail_voltage_pwr_rail_state_t mode)
{
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF != mode)
    {
        PMU_ANA->POWER_CTRL_REG_b.V10_ENABLE = mode;
    }
}

/*******************************************************************************************************************//**
 * Get the current V10 power rail supply state.
 *
 * @return bsp_rail_voltage_pwr_rail_state_t  Current V10 power rail supply state.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_pwr_rail_state_t bsp_rail_voltage_1v0_supply_state_get (void)
{
    return (bsp_rail_voltage_pwr_rail_state_t) PMU_ANA->POWER_CTRL_REG_b.V10_ENABLE;
}

/*******************************************************************************************************************//**
 * Disable the V18 power rail.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.V18_ENABLE = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF;
}

/*******************************************************************************************************************//**
 * Enable the V18 power rail in the specified supply mode.
 *
 * @param[in] mode  Power rail supply mode.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_enable (bsp_rail_voltage_pwr_rail_state_t mode)
{
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF != mode)
    {
        PMU_ANA->POWER_CTRL_REG_b.V18_ENABLE = mode;
    }
}

/*******************************************************************************************************************//**
 * Get the current V18 power rail supply state.
 *
 * @return bsp_rail_voltage_pwr_rail_state_t  Current V18 power rail supply state.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_pwr_rail_state_t bsp_rail_voltage_1v8_supply_state_get (void)
{
    return (bsp_rail_voltage_pwr_rail_state_t) PMU_ANA->POWER_CTRL_REG_b.V18_ENABLE;
}

/*******************************************************************************************************************//**
 * Disable the V18_EXT power rail.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_ext_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.V18EXT_ENABLE = BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF;
}

/*******************************************************************************************************************//**
 * Enable the V18_EXT power rail in the specified supply mode.
 *
 * @param[in] mode  Power rail supply mode.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_ext_enable (bsp_rail_voltage_pwr_rail_state_t mode)
{
    if (BSP_RAIL_VOLTAGE_PWR_RAIL_STATE_OFF != mode)
    {
        PMU_ANA->POWER_CTRL_REG_b.V18EXT_ENABLE = mode;
    }
}

/*******************************************************************************************************************//**
 * Get the current V18_EXT power rail supply state.
 *
 * @return bsp_rail_voltage_pwr_rail_state_t  Current V18_EXT power rail supply state.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_pwr_rail_state_t bsp_rail_voltage_1v8_ext_supply_state_get (void)
{
    return (bsp_rail_voltage_pwr_rail_state_t) PMU_ANA->POWER_CTRL_REG_b.V18EXT_ENABLE;
}

/*******************************************************************************************************************//**
 * Disable the analog LDO.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_ldo_ana_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.LDO_ANA_ENABLE = 0U;
}

/*******************************************************************************************************************//**
 * Enable the analog LDO.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_ldo_ana_enable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.LDO_ANA_ENABLE = 1U;
}

/*******************************************************************************************************************//**
 * Check whether the analog LDO is enabled.
 *
 * @return bool  Indicates whether the analog LDO is enabled.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bool bsp_rail_voltage_ldo_ana_is_enabled (void)
{
    return 1U == PMU_ANA->POWER_CTRL_REG_b.LDO_ANA_ENABLE;
}

/*******************************************************************************************************************//**
 * Disable the VDD 1V8 switch.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_sw_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.VDD_1V8_SW_DISABLE = 1U;
}

/*******************************************************************************************************************//**
 * Enable the VDD 1V8 switch.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_sw_enable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.VDD_1V8_SW_DISABLE = 0U;
}

/*******************************************************************************************************************//**
 * Check whether the VDD 1V8 switch is enabled.
 *
 * @return bool  Indicates whether the VDD 1V8 switch is enabled.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bool bsp_rail_voltage_1v8_sw_is_enabled (void)
{
    return 0U == PMU_ANA->POWER_CTRL_REG_b.VDD_1V8_SW_DISABLE;
}

/*******************************************************************************************************************//**
 * Disable the low quiescent-current 0.95V LDO.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_ldo_low_iq_0v95_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.LDO_LOWIQ_0V95 = 0U;
}

/*******************************************************************************************************************//**
 * Enable the low quiescent-current 0.95V LDO.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_ldo_low_iq_0v95_enable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.LDO_LOWIQ_0V95 = 1U;
}

/*******************************************************************************************************************//**
 * Check whether the low quiescent-current 0.95V LDO is enabled.
 *
 * @return bool  Indicates whether the low quiescent-current 0.95V LDO is enabled.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bool bsp_rail_voltage_ldo_low_iq_0v95_is_enabled (void)
{
    return 1U == PMU_ANA->POWER_CTRL_REG_b.LDO_LOWIQ_0V95;
}

/*******************************************************************************************************************//**
 * Set the DCDC VBAT low-level threshold.
 *
 * @param[in] level  DCDC VBAT low-level threshold.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vbat_low_level_set (bsp_rail_voltage_vbat_low_level_t level)
{
    PMU_ANA->POWER_CTRL_REG_b.DCDC_VBAT_LOW_LVL = level;
}

/*******************************************************************************************************************//**
 * Get the DCDC VBAT low-level threshold.
 *
 * @return bsp_rail_voltage_vbat_low_level_t  Current DCDC VBAT low-level threshold.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_vbat_low_level_t bsp_rail_voltage_vbat_low_level_get (void)
{
    return (bsp_rail_voltage_vbat_low_level_t) PMU_ANA->POWER_CTRL_REG_b.DCDC_VBAT_LOW_LVL;
}

/*******************************************************************************************************************//**
 * Enable the V18_EXT discharge load.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_ext_discharge_enable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.VDD_1V8EXT_RAIL_DISCHARGE = 1U;
}

/*******************************************************************************************************************//**
 * Disable the V18_EXT discharge load.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v8_ext_discharge_disable (void)
{
    PMU_ANA->POWER_CTRL_REG_b.VDD_1V8EXT_RAIL_DISCHARGE = 0U;
}

/*******************************************************************************************************************//**
 * Check whether the V18_EXT discharge load is enabled.
 *
 * @return bool  Indicates whether the V18_EXT discharge load is enabled.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bool bsp_rail_voltage_is_1v8_ext_discharge_enabled (void)
{
    return PMU_ANA->POWER_CTRL_REG_b.VDD_1V8EXT_RAIL_DISCHARGE;
}

/**
 * Wrapper functions of PMU_ANA[POWER_LEVEL_REG] register operations.
 */

/*******************************************************************************************************************//**
 * Set the V10 voltage level.
 *
 * @param[in] voltage  V10 voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_1v0_level_set (bsp_rail_voltage_1v0_t voltage)
{
    PMU_ANA->POWER_LEVEL_REG_b.V10_LEVEL = voltage;
}

/*******************************************************************************************************************//**
 * Get the V10 voltage level.
 *
 * @return bsp_rail_voltage_1v0_t  Current V10 voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_1v0_t bsp_rail_voltage_1v0_level_get (void)
{
    return (bsp_rail_voltage_1v0_t) PMU_ANA->POWER_LEVEL_REG_b.V10_LEVEL;
}

/*******************************************************************************************************************//**
 * Set the VDD active-mode voltage level.
 *
 * @param[in] voltage  VDD active-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vdd_active_voltage_level_set (bsp_rail_voltage_vdd_voltage_t voltage)
{
    PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_ACTIVE = voltage;
}

/*******************************************************************************************************************//**
 * Get the VDD active-mode voltage level.
 *
 * @return bsp_rail_voltage_vdd_voltage_t  Current VDD active-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_vdd_voltage_t bsp_rail_voltage_vdd_active_voltage_level_get (void)
{
    return (bsp_rail_voltage_vdd_voltage_t) PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_ACTIVE;
}

/*******************************************************************************************************************//**
 * Set the VDD sleep-mode voltage level.
 *
 * @param[in] voltage  VDD sleep-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vdd_sleep_voltage_level_set (bsp_rail_voltage_vdd_voltage_t voltage)
{
    PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_SLEEP = voltage;
}

/*******************************************************************************************************************//**
 * Get the VDD sleep-mode voltage level.
 *
 * @return bsp_rail_voltage_vdd_voltage_t  Current VDD sleep-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_vdd_voltage_t bsp_rail_voltage_vdd_sleep_voltage_level_get (void)
{
    return (bsp_rail_voltage_vdd_voltage_t) PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_SLEEP;
}

/*******************************************************************************************************************//**
 * Set the VDD sense-and-react-mode voltage level.
 *
 * @param[in] voltage  VDD sense-and-react-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE void bsp_rail_voltage_vdd_snr_voltage_level_set (bsp_rail_voltage_vdd_voltage_t voltage)
{
    PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_SNR = voltage;
}

/*******************************************************************************************************************//**
 * Get the VDD sense-and-react-mode voltage level.
 *
 * @return bsp_rail_voltage_vdd_voltage_t  Current VDD sense-and-react-mode voltage level.
 **********************************************************************************************************************/
__STATIC_FORCEINLINE bsp_rail_voltage_vdd_voltage_t bsp_rail_voltage_vdd_snr_voltage_level_get (void)
{
    return (bsp_rail_voltage_vdd_voltage_t) PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_SNR;
}

/**
 * Exported helper functions.
 */
fsp_err_t bsp_rail_voltage_1v0_configure(bsp_rail_voltage_1v0_t voltage_level);
fsp_err_t bsp_rail_voltage_vdd_configure(bsp_rail_voltage_vdd_voltages_per_mode_t const * const p_voltages);
void      bsp_rail_voltage_1v8_ext_configure(bool discharge_enable);
void      bsp_rail_voltage_rail_supply_enable(bsp_rail_voltage_power_rails_t    rail,
                                              bsp_rail_voltage_pwr_rail_state_t supply_mode);
void bsp_rail_voltage_rail_supply_disable(bsp_rail_voltage_power_rails_t rail);
void bsp_rail_voltage_rail_supply_get(bsp_rail_voltage_power_rails_t      rail,
                                      bsp_rail_voltage_pwr_rail_state_t * p_supply_state);
fsp_err_t bsp_rail_voltage_vdd_level_set(bsp_rail_voltage_vdd_power_mode_t power_state,
                                         bsp_rail_voltage_vdd_voltage_t    voltage_level);
void      bsp_rail_voltage_vdd_levels_get(bsp_rail_voltage_vdd_voltages_per_mode_t * const p_voltages);
fsp_err_t bsp_rail_voltage_1v8_ext_discharge_set(bool enable);
fsp_err_t bsp_rail_voltage_rail_configure(bsp_rail_voltage_power_rails_t            rail,
                                          bsp_rail_voltage_rail_cfg_t const * const p_rail_cfg);
void bsp_rail_voltage_rail_status_get(bsp_rail_voltage_power_rails_t         rail,
                                      bsp_rail_voltage_rail_status_t * const p_rail_status);
void bsp_rail_voltage_1v8_ext_discharge_cfg_save(bool enable);
bool bsp_rail_voltage_1v8_ext_discharge_cfg_get(void);
bool bsp_rail_voltage_is_valid_rail_supply_state(bsp_rail_voltage_pwr_rail_state_t supply_state);

/**********************************************************************************************************************
 * @addtogroup BSP_MCU
 * @{
 *********************************************************************************************************************/

/** @} (end addtogroup BSP_MCU) */

/** Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // BSP_RAIL_VOLTAGE_RA6B1_H
