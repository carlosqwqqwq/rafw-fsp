/*
 *
 *    Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

#include "RnPsModeObserver.h"

#include "rm_matter_wifi_cfg.h"

#if USE_MATTER_PMGR_SLEEP4 && CHIP_CONFIG_ENABLE_ICD_SERVER

#include <app/icd/server/ICDStateObserver.h>
#include <app/server/Server.h>
#include <lib/support/logging/CHIPLogging.h>

#include "rm_pmgr_w_dpm_internal.h"
#include "rm_wifi.h"
#include "rnCoreWrapAPIs.h"

namespace chip {
namespace DeviceLayer {
namespace Renesas {
namespace {

class PsModeIcdStateObserver : public chip::app::ICDStateObserver
{
public:
    void OnEnterActiveMode() override
    {
        if (Server::GetInstance().GetFabricTable().FabricCount() > 0)
        {
            // Undo the power-save actions taken in OnEnterIdleMode() so the device can
            // service traffic from the controller/app while it is in active mode.
            if (WIFI_SetPsMode(false) != eWiFiSuccess)
            {
                ChipLogError(AppServer, "WIFI_SetPsMode(false) failed while entering active mode");
            }

            if (RM_PMGR_W_remove_sleep_constraint(RM_PMGR_W_get_ctrl(), PMGR_CONSTRAINT_POWER_RAM) != FSP_SUCCESS)
            {
                RENES_LOG("[%s:%d] RM_PMGR_W_remove_sleep_constraint(POWER_RAM): Failure", __func__, __LINE__);
            }

            // Restore the single SLEEP_PROHIBITED reference removed in OnEnterIdleMode().
            if (RM_PMGR_W_add_sleep_constraint(RM_PMGR_W_get_ctrl(), PMGR_CONSTRAINT_SLEEP_PROHIBITED) != FSP_SUCCESS)
            {
                RENES_LOG("[%s:%d] RM_PMGR_W_add_sleep_constraint(SLEEP_PROHIBITED): Failure", __func__, __LINE__);
            }
        }
    }

    void OnEnterIdleMode() override
    {
        uint8_t fabricCount = Server::GetInstance().GetFabricTable().FabricCount();
        RENES_LOG("[%s:%d] [DBG] entry, FabricCount=%u", __func__, __LINE__, fabricCount);
        // Use the fabric table (restored from persistent storage on boot) as the
        // source of truth for commissioning state so the device resumes sleeping
        // after a reboot without needing to be re-commissioned.
        if (fabricCount > 0)
        {
            if (eWiFiSuccess != WIFI_SetListenInterval(MATTER_PMGR_LISTEN_INTERVAL))
            {
                RENES_LOG("ERROR: WIFI_SetListenInterval failed\n");
            }
            RENES_LOG(YEL_COL "Enabling PS Mode\n" CLR_COL);
            if (WIFI_SetPsMode(true) != eWiFiSuccess)
            {
                ChipLogError(AppServer, "WIFI_SetPsMode(true) failed while entering PS mode");
            }

            if (RM_PMGR_W_add_sleep_constraint(RM_PMGR_W_get_ctrl(), PMGR_CONSTRAINT_POWER_RAM) != FSP_SUCCESS)
            {
                RENES_LOG("[%s:%d] RM_PMGR_W_add_sleep_constraint(POWER_RAM): Failure", __func__, __LINE__);
            }

            // Remove a single SLEEP_PROHIBITED reference so PMGR can select SLEEP4.
            // Restored once on the next active transition; other holders are untouched.
            if (RM_PMGR_W_remove_sleep_constraint(RM_PMGR_W_get_ctrl(), PMGR_CONSTRAINT_SLEEP_PROHIBITED) != FSP_SUCCESS)
            {
                RENES_LOG("[%s:%d] RM_PMGR_W_remove_sleep_constraint(SLEEP_PROHIBITED): Failure", __func__, __LINE__);
            }
        }
        else
        {
            RENES_LOG("[%s:%d] PS Mode skipped: device not commissioned (FabricCount=0)", __func__, __LINE__);
        }
    }

    void OnTransitionToIdle() override {}
    void OnICDModeChange() override {}
};

PsModeIcdStateObserver gPsModeIcdStateObserver;

} // namespace

void RegisterPsModeIcdStateObserver()
{
    if (Server::GetInstance().GetICDManager().RegisterObserver(&gPsModeIcdStateObserver) == nullptr)
    {
        RENES_LOG("[%s:%d] RegisterObserver(gPsModeIcdStateObserver) FAILED - increase "
                  "CHIP_CONFIG_ICD_OBSERVERS_POOL_SIZE (PS mode/sleep4 will not work)",
                  __func__, __LINE__);
    }
    else
    {
        RENES_LOG("[%s:%d] PS-mode/sleep4 ICD observer registered", __func__, __LINE__);
    }
}

} // namespace Renesas
} // namespace DeviceLayer
} // namespace chip

#else // USE_MATTER_PMGR_SLEEP4 && CHIP_CONFIG_ENABLE_ICD_SERVER

namespace chip {
namespace DeviceLayer {
namespace Renesas {

void RegisterPsModeIcdStateObserver() {}

} // namespace Renesas
} // namespace DeviceLayer
} // namespace chip

#endif // USE_MATTER_PMGR_SLEEP4 && CHIP_CONFIG_ENABLE_ICD_SERVER
