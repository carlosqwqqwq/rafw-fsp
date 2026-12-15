/*
 *  Copyright (c) 2025, The OpenThread Authors.
 *  All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions are met:
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *  3. Neither the name of the copyright holder nor the
 *     names of its contributors may be used to endorse or promote products
 *     derived from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 *  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 *  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 *  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 *  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 *  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 *  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 *  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 *  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 *  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *  POSSIBILITY OF SUCH DAMAGE.
 */

/* Copyright (C) 2026 Modified by Renesas Electronics Corporation and/or its affiliates */

#include "platform-ra.h"
#include "openthread/tasklet.h"
#include "openthread/platform/alarm-milli.h"
#include "openthread/platform/radio.h"
#include "openthread/platform/time.h"
#include "openthread/logging.h"
#include "r_timer_api.h"
#include "openthread-system.h"

#define RM_OT_USEC_PER_MSEC    (1000U)      /* Microseconds per millisecond, for timer conversions */

#define RM_OT_USEC_PER_SEC     (1000000ULL) /* Microseconds per second, for timer conversions */

void ot_port_hw_timer_callback(timer_callback_args_t * callback_args);

static volatile uint32_t timer_overflows = 0;

/* Millisecond alarms use a FreeRTOS software timer. The RTOS tick runs on the LP clock, so with tickless idle the
 * sleep duration is bounded by the next alarm and the tick timer wakes the CPU when the alarm is due. */
static TimerHandle_t s_milli_alarm_timer = NULL;

static void milliAlarmTimerCallback (TimerHandle_t xTimer)
{
    OT_UNUSED_VARIABLE(xTimer);

    if (isOtPlatMilliAlarmEnabled() == true)
    {
        otPlatMilliAlarmTrigger();
        otPlatMilliAlarmDisable();
        otSysEventSignalPending();
    }
}

void ot_port_hw_timer_callback (timer_callback_args_t * callback_args)
{
    switch (callback_args->event)
    {
#if OPENTHREAD_CONFIG_PLATFORM_USEC_TIMER_ENABLE
        case TIMER_EVENT_CYCLE_END:
        {
            if (isOtPlatMicroAlarmEnabled() == true)
            {
                otPlatMicroAlarmTrigger();
                otPlatMicroAlarmDisable();
                otSysEventSignalPending();
            }

            break;
        }
#endif

        case TIMER_EVENT_OVERFLOW:
        {
            timer_overflows = timer_overflows + 1;
            break;
        }

        default:
        {
            break;
        }
    }
}

/* OpenThread time base is a free-running 32 bit counter on the LP clock, so it keeps counting in sleep.
 * Counter ticks are converted to microseconds with the clock frequency reported by the timer driver. */
static uint32_t timer_clock_hz = 0;

static void otSysTimerInit (void)
{
    timer_info_t info;

    s_milli_alarm_timer = xTimerCreate("otMilliAlarm", 1, pdFALSE, NULL, milliAlarmTimerCallback);
    OT_ASSERT(NULL != s_milli_alarm_timer);

    gp_openthread_port_timer_instance->p_api->open(gp_openthread_port_timer_instance->p_ctrl,
                                                   gp_openthread_port_timer_instance->p_cfg);
    gp_openthread_port_timer_instance->p_api->enable(gp_openthread_port_timer_instance->p_ctrl);
    gp_openthread_port_timer_instance->p_api->infoGet(gp_openthread_port_timer_instance->p_ctrl, &info);
    timer_clock_hz = info.clock_frequency;
    OT_ASSERT(timer_clock_hz != 0);
    gp_openthread_port_timer_instance->p_api->start(gp_openthread_port_timer_instance->p_ctrl);
}

/* Reads the 64 bit tick count. The overflow count is re-read to be consistent with the overflow ISR. */
static uint64_t otSysTicksGet (uint32_t * p_counter)
{
    timer_status_t status;
    uint32_t       overflows;

    do
    {
        overflows      = timer_overflows;
        status.counter = 0;
        (void) gp_openthread_port_timer_instance->p_api->statusGet(gp_openthread_port_timer_instance->p_ctrl, &status);
    } while (overflows != timer_overflows);

    if (NULL != p_counter)
    {
        *p_counter = status.counter;
    }

    return ((uint64_t) overflows << 32) + status.counter;
}

/* Split the conversion so that ticks * 1000000 can't overflow 64 bit. */
static uint64_t otSysTicksToUs (uint64_t ticks)
{
    return ((ticks / timer_clock_hz) * RM_OT_USEC_PER_SEC) +
           (((ticks % timer_clock_hz) * RM_OT_USEC_PER_SEC) / timer_clock_hz);
}

uint64_t otPlatTimeGet (void)
{
    return otSysTicksToUs(otSysTicksGet(NULL));
}

/* Arms the millisecond alarm to expire at alarm_timestamp (absolute ms, 32 bit wrap-around safe).
 * Returns true if the alarm was armed. Returns false if nothing was armed because the timestamp has already been
 * reached or the timer command queue is full; the caller must then treat the alarm as expired. */
bool otSysTimerSetMilliAlarm (uint32_t alarm_timestamp)
{
    int32_t delta_ms = (int32_t) (alarm_timestamp - (uint32_t) (otPlatTimeGet() / RM_OT_USEC_PER_MSEC));

    if (delta_ms <= 0)
    {
        return false;
    }

    /* One tick is added so that the alarm is never early: the timer expires between ticks - 1 and ticks tick
     * periods from now. */
    TickType_t ticks = (TickType_t) (((uint32_t) delta_ms / portTICK_PERIOD_MS) + 1U);

    /* Returns false if the timer command queue is full. An early alarm is harmless, OpenThread re-arms it. */
    return pdPASS == xTimerChangePeriod(s_milli_alarm_timer, ticks, 0);
}

void otSysTimerStopMilliAlarm (void)
{
    if (NULL != s_milli_alarm_timer)
    {
        (void) xTimerStop(s_milli_alarm_timer, 0);
    }
}

/* Arms the microsecond alarm to expire at alarm_us_timestamp (absolute us, 32 bit wrap-around safe).
 * Returns true if the alarm was armed. Returns false if the timestamp has already been reached, or was reached while
 * the threshold was being written; the caller must then treat the alarm as expired. */
bool otSysTimerSetMicroAlarm (uint32_t alarm_us_timestamp)
{
    uint32_t counter;
    uint32_t now_us   = (uint32_t) otSysTicksToUs(otSysTicksGet(&counter));
    int32_t  delta_us = (int32_t) (alarm_us_timestamp - now_us);

    if (delta_us <= 0)
    {
        return false;
    }

    /* Round up so that the alarm never fires early. */
    uint32_t delta_ticks =
        (uint32_t) ((((uint64_t) delta_us * timer_clock_hz) + RM_OT_USEC_PER_SEC - 1U) / RM_OT_USEC_PER_SEC);
    uint32_t target = counter + delta_ticks;

    fsp_err_t err = gp_openthread_port_timer_instance->p_api->periodSet(gp_openthread_port_timer_instance->p_ctrl,
                                                                        target);
    OT_ASSERT(FSP_SUCCESS == err);

    /* Writing the threshold of an LP clock timer blocks for a few LP clock cycles. If the target has been reached
     * meanwhile, the threshold would only match after a full counter wrap, so report it as expired. */
    uint32_t counter_after;
    (void) otSysTicksGet(&counter_after);

    return ((int32_t) (target - counter_after)) > 0;
}

void otSysInit (int aArgCount, char * aArgVector[])
{
    OT_UNUSED_VARIABLE(aArgCount);
    OT_UNUSED_VARIABLE(aArgVector);

    otSysTimerInit();
    otLogInfoPlat("App started");

    otPlatRadioInit();
    otPlatAlarmInit(0);
}

bool otSysPseudoResetWasRequested (void)
{
    return false;
}

void otSysDeinit (void)
{
}

void otSysProcessDrivers (otInstance * aInstance)
{
    otPlatISRAssertsProcess();
    otPlatRadioProcessHighPriority(aInstance);
    otPlatAlarmProcess(aInstance);
    otPlatRadioProcess(aInstance);
    otPlatUartProcess();
}
