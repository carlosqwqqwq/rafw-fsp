/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup PM
 * @{
 **********************************************************************************************************************/

#ifndef R_PM_H
#define R_PM_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pm_cfg.h"
#include "r_pm_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Flash operating mode select. */
typedef enum e_pm_flash_mode
{
    PM_FLASH_MODE_NON_BLOCKING = 0U,   ///< Wake-up performed regardless of flash status.
    PM_FLASH_MODE_BLOCKING     = 1U,   ///< Wake-up is stalled until flash is ready.
} pm_flash_mode_t;

/** Speed mode of wake-up from sleep. */
typedef enum e_pm_wake_mode
{
    PM_WAKE_MODE_NORMAL = 0U,          ///< Normal Wake-up Sequence
    PM_WAKE_MODE_FAST   = 1U,          ///< Fast Wake-up Sequence.
} pm_wake_mode_t;

/** State of SYSCPU during sense and react. */
typedef enum e_pm_sense_react_sys_state
{
    PM_SENSE_REACT_SYSCPU_DISABLED = 0, ///< SYSCPU is disabled during Sense and React
    PM_SENSE_REACT_SYSCPU_ENABLED  = 1, ///< SYSCPU is enabled during Sense and React
} pm_sense_react_sys_state_t;

typedef struct st_pm_sense_react_cfg
{
    pm_sense_react_sys_state_t sys_state; ///< State of SYSCPU during sense and react
    void (* p_sense_react_work)(void *);  ///< Work function to be executed during active Sense and React mode
    void   * p_sense_react_work_args;     ///< User defined data passed to the Sense and React work function
    uint8_t  sense_react_threshold;       ///< Number of DTC transactions blocking transition to sleep mode
    uint64_t irq_map;                     ///< Bitmap of IRQs that can remain enabled during sense and react mode
} pm_sense_react_cfg_t;

/** PM configuration extension. */
typedef struct st_pm_extended_cfg
{
    pm_sense_react_cfg_t const * p_sense_react_cfg; ///< Pointer to sense and react configuration structure
    pm_flash_mode_t              flash_mode;        ///< Blocking or non-blocking operation of flash during wakeup
    pm_wake_mode_t               wakeup_mode;       ///< Normal or Fast Wake-up Sequence

    IRQn_Type irq;
    uint8_t   ipl;
} pm_extended_cfg_t;

/** PM private control block. DO NOT MODIFY. Initialization occurs when R_PM_Open() is called. */
typedef struct st_pm_instance_ctrl
{
    uint32_t         open;             ///< Indicates whether the open() API has been successfully called.
    pm_cfg_t const * p_cfg;            ///< Pointer to initial configurations

    /** User defined function to be called by SYSCPU in Active Sense and React mode.
     * This function MUST be placed in SRAM since access to the flash is prohibited in Sense and React mode.
     */
    void (* p_sense_react_work)(void *);
    void * p_sense_react_work_args;
} pm_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const pm_api_t g_pm_on_pm;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_PM_Open(pm_ctrl_t * const p_api_ctrl, pm_cfg_t const * const p_cfg);
fsp_err_t R_PM_Close(pm_ctrl_t * const p_api_ctrl);
fsp_err_t R_PM_Reconfigure(pm_ctrl_t * const p_api_ctrl, pm_cfg_t const * const p_cfg);
fsp_err_t R_PM_ModeEnter(pm_ctrl_t * const p_api_ctrl);

/***********************************************************************************************************************
 * Extended APIs
 **********************************************************************************************************************/
fsp_err_t R_PM_ActiveForce(pm_ctrl_t * const p_api_ctrl);
fsp_err_t R_PM_SleepForce(pm_ctrl_t * const p_api_ctrl);

/***********************************************************************************************************************
 * Extended APIs
 **********************************************************************************************************************/

/**
 * Set a PDC entry to pending to trigger either SYSCPU or CMACCPU.
 *
 * @retval FSP_SUCCESS              Event generated successfully.
 * @retval FSP_ERR_ASSERTION        Null control pointer.
 * @retval FSP_ERR_NOT_OPEN         PM instance is not open.
 * @retval FSP_ERR_INVALID_ARGUMENT Invalid PDC entry index or entry configuration.
 */
fsp_err_t R_PM_SoftwareEventGenerate(pm_ctrl_t * const p_api_ctrl, uint32_t wake_source_idx);

/** Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end defgroup PM)
 **********************************************************************************************************************/
