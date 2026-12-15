/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup RM_COMMS_RSIP
 * @{
 **********************************************************************************************************************/

#ifndef RM_COMMS_RSIP_H
#define RM_COMMS_RSIP_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rm_comms_api.h"
#include "rm_comms_rsip_cfg.h"

typedef struct st_rsip_instance rsip_instance_t;

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Opaque control block type — allocate via rm_comms_rsip_instance_ctrl_t */
typedef void rm_comms_rsip_ctrl_t;

#if BSP_CFG_RTOS
#endif                                 /* BSP_CFG_RTOS */

/** rm_comms_rsip module configuration */
typedef struct st_rm_comms_rsip_cfg
{
    uint32_t                  mutex_timeout;  ///< Mutex acquire timeout in RTOS ticks
    rsip_instance_t const   * p_rsip;         ///< Underlying RSIP driver instance (must already be Open'd)
#if BSP_CFG_RTOS
    void * const             p_mutex;    ///< Pointer to rm_comms_mutex_t for thread-safe access
#endif
    void const * p_extend;                    ///< Reserved for future hardware-specific extension
} rm_comms_rsip_cfg_t;

/** rm_comms_rsip instance control block — allocate one per usage context */
typedef struct st_rm_comms_rsip_instance_ctrl
{
    uint32_t                    open;   ///< Open flag (RM_COMMS_RSIP_OPEN when initialised)
    rm_comms_rsip_cfg_t const * p_cfg;  ///< Pointer to immutable configuration
} rm_comms_rsip_instance_ctrl_t;

/** rm_comms_rsip API — function pointer table */
typedef struct st_rm_comms_rsip_api
{
    /** Open the module and initialise the mutex.
     * @param[in] p_ctrl  Pointer to control block
     * @param[in] p_cfg   Pointer to configuration
     */
    fsp_err_t (* open)(rm_comms_rsip_ctrl_t * const p_ctrl, rm_comms_rsip_cfg_t const * const p_cfg);

    /** Close the module.
     * @param[in] p_ctrl  Pointer to control block
     */
    fsp_err_t (* close)(rm_comms_rsip_ctrl_t * const p_ctrl);

    /** Acquire exclusive access to RSIP.  Blocks until the mutex is obtained or
     *  the configured timeout expires.  On success *pp_rsip is set to the
     *  underlying RSIP instance so the caller can drive it directly.
     *
     * @param[in]  p_ctrl   Pointer to control block
     * @param[out] pp_rsip  Set to the underlying rsip_instance_t on success
     */
    fsp_err_t (* acquire)(rm_comms_rsip_ctrl_t * const p_ctrl, rsip_instance_t const ** pp_rsip);

    /** Release exclusive access to RSIP.
     * @param[in] p_ctrl  Pointer to control block
     */
    fsp_err_t (* release)(rm_comms_rsip_ctrl_t * const p_ctrl);
} rm_comms_rsip_api_t;

/** rm_comms_rsip public instance — pass this around at application level */
typedef struct st_rm_comms_rsip_instance
{
    rm_comms_rsip_ctrl_t      * p_ctrl; ///< Pointer to control block
    rm_comms_rsip_cfg_t const * p_cfg;  ///< Pointer to configuration
    rm_comms_rsip_api_t const * p_api;  ///< Pointer to API
} rm_comms_rsip_instance_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
extern rm_comms_rsip_api_t const g_comms_on_comms_rsip;

/** @endcond */

/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
fsp_err_t RM_COMMS_RSIP_Open(rm_comms_rsip_ctrl_t * const p_ctrl, rm_comms_rsip_cfg_t const * const p_cfg);
fsp_err_t RM_COMMS_RSIP_Close(rm_comms_rsip_ctrl_t * const p_ctrl);
fsp_err_t RM_COMMS_RSIP_Acquire(rm_comms_rsip_ctrl_t * const p_ctrl, rsip_instance_t const ** pp_rsip);
fsp_err_t RM_COMMS_RSIP_Release(rm_comms_rsip_ctrl_t * const p_ctrl);

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_FOOTER

#endif                                 /* RM_COMMS_RSIP_H */

/*******************************************************************************************************************//**
 * @} (end addtogroup RM_COMMS_RSIP)
 **********************************************************************************************************************/
