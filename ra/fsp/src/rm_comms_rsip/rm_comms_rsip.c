/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rm_comms_rsip.h"
#include "../rm_comms_lock/rm_comms_lock.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define RM_COMMS_RSIP_OPEN    (0x52534950UL) /* ASCII "RSIP" */

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
rm_comms_rsip_api_t const g_comms_on_comms_rsip =
{
    .open    = RM_COMMS_RSIP_Open,
    .close   = RM_COMMS_RSIP_Close,
    .acquire = RM_COMMS_RSIP_Acquire,
    .release = RM_COMMS_RSIP_Release,
};

/*******************************************************************************************************************//**
 * @addtogroup RM_COMMS_RSIP
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @brief Open the rm_comms_rsip module and initialise the recursive mutex.
 *        The underlying RSIP instance (p_cfg->p_rsip) must already have been
 *        opened by the application before calling this function.
 *
 * @retval FSP_SUCCESS              Module opened successfully.
 * @retval FSP_ERR_ASSERTION        NULL pointer passed as a parameter.
 * @retval FSP_ERR_ALREADY_OPEN     Module is already open.
 **********************************************************************************************************************/
fsp_err_t RM_COMMS_RSIP_Open (rm_comms_rsip_ctrl_t * const p_api_ctrl, rm_comms_rsip_cfg_t const * const p_cfg)
{
    rm_comms_rsip_instance_ctrl_t * p_ctrl = (rm_comms_rsip_instance_ctrl_t *) p_api_ctrl;

#if RM_COMMS_RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_rsip);
    FSP_ERROR_RETURN(RM_COMMS_RSIP_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    p_ctrl->p_cfg = p_cfg;

#if BSP_CFG_RTOS
    if (NULL != p_cfg->p_mutex)
    {
        fsp_err_t err = rm_comms_recursive_mutex_initialize((rm_comms_mutex_t *) p_cfg->p_mutex);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
#endif

    p_ctrl->open = RM_COMMS_RSIP_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief Close the rm_comms_rsip module.  The underlying RSIP instance is NOT
 *        closed here — the application owns its lifetime.
 *
 * @retval FSP_SUCCESS              Successfully closed.
 * @retval FSP_ERR_ASSERTION        NULL pointer passed as a parameter.
 * @retval FSP_ERR_NOT_OPEN         Module is not open.
 **********************************************************************************************************************/
fsp_err_t RM_COMMS_RSIP_Close (rm_comms_rsip_ctrl_t * const p_api_ctrl)
{
    rm_comms_rsip_instance_ctrl_t * p_ctrl = (rm_comms_rsip_instance_ctrl_t *) p_api_ctrl;

#if RM_COMMS_RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(RM_COMMS_RSIP_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_CFG_RTOS
    if (NULL != p_ctrl->p_cfg->p_mutex)
    {
        fsp_err_t err = rm_comms_recursive_mutex_destroy((rm_comms_mutex_t *) p_ctrl->p_cfg->p_mutex);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
#endif

    p_ctrl->open = 0;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief Acquire exclusive access to the RSIP hardware block.
 *        Blocks until the recursive mutex is obtained or the configured
 *        timeout (p_cfg->mutex_timeout) expires.
 *
 *        On success *pp_rsip is set to the underlying rsip_instance_t so the
 *        caller can drive the RSIP API directly without any additional lookup.
 *
 * @param[in]  p_api_ctrl  Pointer to control block
 * @param[out] pp_rsip     Receives a pointer to the underlying rsip_instance_t
 *
 * @retval FSP_SUCCESS              Mutex acquired; *pp_rsip is valid.
 * @retval FSP_ERR_ASSERTION        NULL pointer passed as a parameter.
 * @retval FSP_ERR_NOT_OPEN         Module is not open.
 * @retval FSP_ERR_TIMEOUT          Mutex acquire timed out.
 * @retval FSP_ERR_INTERNAL         RTOS internal error.
 **********************************************************************************************************************/
fsp_err_t RM_COMMS_RSIP_Acquire (rm_comms_rsip_ctrl_t * const p_api_ctrl, rsip_instance_t const ** pp_rsip)
{
    rm_comms_rsip_instance_ctrl_t * p_ctrl = (rm_comms_rsip_instance_ctrl_t *) p_api_ctrl;

#if RM_COMMS_RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != pp_rsip);
    FSP_ERROR_RETURN(RM_COMMS_RSIP_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_CFG_RTOS
    if (NULL != p_ctrl->p_cfg->p_mutex)
    {
        fsp_err_t err = rm_comms_recursive_mutex_acquire((rm_comms_mutex_t *) p_ctrl->p_cfg->p_mutex,
                                                         p_ctrl->p_cfg->mutex_timeout);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
#endif

    *pp_rsip = p_ctrl->p_cfg->p_rsip;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @brief Release exclusive access to the RSIP hardware block.
 *        Must be called after every successful RM_COMMS_RSIP_Acquire().
 *
 * @retval FSP_SUCCESS              Mutex released.
 * @retval FSP_ERR_ASSERTION        NULL pointer passed as a parameter.
 * @retval FSP_ERR_NOT_OPEN         Module is not open.
 * @retval FSP_ERR_INTERNAL         RTOS internal error (mutex not owned by caller).
 **********************************************************************************************************************/
fsp_err_t RM_COMMS_RSIP_Release (rm_comms_rsip_ctrl_t * const p_api_ctrl)
{
    rm_comms_rsip_instance_ctrl_t * p_ctrl = (rm_comms_rsip_instance_ctrl_t *) p_api_ctrl;

#if !RM_COMMS_RSIP_CFG_PARAM_CHECKING_ENABLE && !BSP_CFG_RTOS
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

#if RM_COMMS_RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(RM_COMMS_RSIP_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_CFG_RTOS
    if (NULL != p_ctrl->p_cfg->p_mutex)
    {
        fsp_err_t err = rm_comms_recursive_mutex_release((rm_comms_mutex_t *) p_ctrl->p_cfg->p_mutex);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }
#endif

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup RM_COMMS_RSIP)
 **********************************************************************************************************************/

