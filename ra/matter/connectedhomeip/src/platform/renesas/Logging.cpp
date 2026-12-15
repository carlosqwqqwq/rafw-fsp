/* See Project CHIP LICENSE file for licensing information. */
/*	 Copyright (c) 2023 Modified by Renesas Electronics Corporation
*/
#include <platform/logging/LogV.h>

#include <lib/core/CHIPConfig.h>
#include <lib/support/logging/Constants.h>
#include <platform/CHIPDeviceConfig.h>

#include <lib/support/SafeString.h>
#include <lib/support/logging/CHIPLogging.h>
#include <lib/support/CHIPMem.h>
#include <system/SystemClock.h>

#include "AppConfig.h"
#include <FreeRTOS.h>
#include <queue.h>
#include <stdio.h>
#include <string.h>
#include <task.h>

//matterwork[[::
#include "rnCoreWrapAPIs.h"
extern "C" int ra6w1_vsnprintf(char *buf, size_t n, int linefeed, const char *fmt, va_list args);
//]]matterwork

#define LOG_ERROR       "[E]"
#define LOG_PROGRESS    "[P]"
#define LOG_DETAIL      "[D]"
#define LOG_AUTOMATION  "[A]"

namespace chip {
namespace Logging {
namespace Platform {

/**
 * CHIP log output functions.
 */

void LogV(const char * module, uint8_t category, const char * msg, va_list args)
{
    char szBuf[CHIP_CONFIG_LOG_MESSAGE_MAX_SIZE];

    if (!IsCategoryEnabled(category))
    {
        return;
    }

#if __SUPPORT_MATTER_FSP_MODULE__
    vsnprintf(szBuf, CHIP_CONFIG_LOG_MESSAGE_MAX_SIZE, (const char *)msg, args);
#else
    ra6w1_vsnprintf(szBuf, CHIP_CONFIG_LOG_MESSAGE_MAX_SIZE, 0, (const char *)msg, args);
#endif
    szBuf[CHIP_CONFIG_LOG_MESSAGE_MAX_SIZE - 1] = '\0';

    switch (category)
    {
    case kLogCategory_Error:
        CHIP_LOG("%s %s: %s", LOG_ERROR, module, szBuf);
        break;
    case kLogCategory_Detail:
        CHIP_LOG("%s %s: %s", LOG_DETAIL, module, szBuf);
        break;
    case kLogCategory_Automation:
        CHIP_LOG("%s %s: %s", LOG_AUTOMATION, module, szBuf);
        break;
    case kLogCategory_Progress:
    default:
        CHIP_LOG("%s %s: %s", LOG_PROGRESS, module, szBuf);
    }
}

} // namespace Platform
} // namespace Logging
} // namespace chip

