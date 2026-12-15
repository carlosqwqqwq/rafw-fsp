/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "rm_wifi.h"
#include "FreeRTOSConfig.h"

#if configUSE_IDLE_HOOK

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @brief Application idle task hook for Wi-Fi
 **********************************************************************************************************************/
void vApplicationIdleHookSub(void)
{
 #if WATCHDOG_SERVICE_W_CFG_ENABLE
    watchdog_service_w_instance_ctrl_t * p_ctrl =
                                        (watchdog_service_w_instance_ctrl_t *) gp_watchdog_service_ins->p_ctrl;
    if (WATCHDOG_SERVICE_W_NOT_REGISTERED_ID != p_ctrl->idle_task_id)
    {
        gp_watchdog_service_ins->p_api->notifyFromIdle(gp_watchdog_service_ins->p_ctrl,
                                                       gp_watchdog_service_ins->p_cfg);
    }
 #endif
}

#endif
