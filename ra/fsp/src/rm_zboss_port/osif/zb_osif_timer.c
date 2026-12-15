/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif timer functions.
 */

#define ZB_TRACE_FILE_ID    21492

#include "zb_common.h"
#include "zb_osif.h"
#include "r_timer_api.h"
#include "common_data.h"

static void osif_update_timer(void);
static void timer_cb(timer_callback_args_t * p_args);

static void timer_cb (timer_callback_args_t * p_args)
{
    if (TIMER_EVENT_CYCLE_END == p_args->event)
    {
        osif_update_timer();
    }
}

zb_uint32_t zb_get_utc_time (void)
{
    uint32_t time_us;
    gp_zboss_port_ftdf_instance->p_api->timeUsNow32BitGet(gp_zboss_port_ftdf_instance->p_ctrl, &time_us);

    return (zb_uint32_t) time_us / 1000000U;
}

void zb_osif_busy_loop_delay (zb_uint32_t count)
{
    vTaskDelay(count);
}

void zb_osif_timer_init (void)
{
    ZB_ASSERT(FSP_SUCCESS ==
              gp_zboss_port_timer_instance->p_api->open(gp_zboss_port_timer_instance->p_ctrl,
                                                        gp_zboss_port_timer_instance->p_cfg));
    ZB_ASSERT(FSP_SUCCESS ==
              gp_zboss_port_timer_instance->p_api->periodSet(gp_zboss_port_timer_instance->p_ctrl,
                                                             ZB_BEACON_INTERVAL_USEC));
    ZB_ASSERT(FSP_SUCCESS ==
              gp_zboss_port_timer_instance->p_api->callbackSet(gp_zboss_port_timer_instance->p_ctrl, timer_cb, NULL,
                                                               NULL));
}

void zb_osif_timer_stop (void)
{
    ZB_ASSERT(FSP_SUCCESS == gp_zboss_port_timer_instance->p_api->stop(gp_zboss_port_timer_instance->p_ctrl));
}

void zb_osif_timer_start (void)
{
    ZB_ASSERT(FSP_SUCCESS == gp_zboss_port_timer_instance->p_api->start(gp_zboss_port_timer_instance->p_ctrl));
}

zb_bool_t zb_osif_timer_is_on (void)
{
    timer_status_t status;

    ZB_ASSERT(FSP_SUCCESS ==
              gp_zboss_port_timer_instance->p_api->statusGet(gp_zboss_port_timer_instance->p_ctrl, &status));

    return !(status.state == TIMER_STATE_STOPPED);
}

zb_uint32_t zb_osif_timer_get (void)
{
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}

void zb_osif_delay (zb_uint32_t delay)
{
    vTaskDelay(delay);
}

static void osif_update_timer (void)
{
    zb_time_t timer;
    zb_time_t timer_stop;

    ZB_TIMER_CTX().timer++;

    timer      = ZB_TIMER_CTX().timer;
    timer_stop = ZB_TIMER_CTX().timer_stop;

    /* Stop timer if it expired or not running. */
    if (ZB_TIMER_CTX().canstop &&
        (!ZB_TIMER_CTX().started || ZB_TIME_GE(timer, timer_stop)))
    {
        ZB_STOP_HW_TIMER();
        ZB_TIMER_CTX().timer_stop = ZB_TIMER_CTX().timer;
        ZB_TIMER_CTX().started    = ZB_FALSE;
    }
}
