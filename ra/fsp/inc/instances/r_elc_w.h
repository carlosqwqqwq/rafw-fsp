/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup ELC_W
 * @{
 **********************************************************************************************************************/

#ifndef R_ELC_W_H
#define R_ELC_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_elc_w_cfg.h"
#include "r_elc_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define ELC_W_ELSR_ADDR(index)    ((&ELC->ELC_ELSR0_REG) + (uintptr_t) index)
#define ELC_W_ELGRP_NUM                (5)
#define ELC_W_GROUP_HIGH_PART_INPUT    ELC_ELC_ELGRP1_AB_REG_ELC_ELGRP_B_Pos
#define ELC_W_GROUP_LOW_PART_INPUT     ELC_ELC_ELGRP1_AB_REG_ELC_ELGRP_A_Pos

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** ELC_W group configuration */
typedef struct st_elc_w_group_cfg
{
    uint32_t elc_elgrp_ab;             ///< Event Link Select for the input A and B of a GROUP
    uint32_t elc_elgrp_cd;             ///< Event Link Select for the input C and D of a GROUP
} elc_w_group_cfg_t;

/** ELC_W extended configuration */
typedef struct st_elc_w_extended_cfg
{
    elc_w_group_cfg_t group[ELC_W_ELGRP_NUM]; ///< Array with the event Link Select for group configuration
} elc_w_extended_cfg_t;

/** ELC_W private control block. DO NOT MODIFY. Initialization occurs when R_ELC_W_Open() is called. */
typedef struct st_elc_w_instance_ctrl
{
    uint32_t     open;
    void const * p_context;
} elc_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const elc_api_t g_elc_on_elc_w;

/** @endcond */

/**********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_ELC_W_Open(elc_ctrl_t * const p_ctrl, elc_cfg_t const * const p_cfg);
fsp_err_t R_ELC_W_Close(elc_ctrl_t * const p_ctrl);
fsp_err_t R_ELC_W_SoftwareEventGenerate(elc_ctrl_t * const p_ctrl, elc_software_event_t event_number);
fsp_err_t R_ELC_W_LinkSet(elc_ctrl_t * const p_ctrl, elc_peripheral_t peripheral, elc_event_t signal);
fsp_err_t R_ELC_W_LinkBreak(elc_ctrl_t * const p_ctrl, elc_peripheral_t peripheral);
fsp_err_t R_ELC_W_Enable(elc_ctrl_t * const p_ctrl);
fsp_err_t R_ELC_W_Disable(elc_ctrl_t * const p_ctrl);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_ELC_W_H

/*******************************************************************************************************************//**
 * @} (end defgroup ELC_W)
 **********************************************************************************************************************/
