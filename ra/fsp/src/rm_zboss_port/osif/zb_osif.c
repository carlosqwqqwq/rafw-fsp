/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif common functions.
 */

#define ZB_TRACE_FILE_ID    21490

#include "zb_common.h"
#include "zb_osif.h"
#include "zb_osif_app_callbacks.h"
#include "r_ioport_api.h"

void zb_renesas_main(void);

#ifdef ZB_USE_SLEEP
static EventGroupHandle_t g_zb_event_group_handle = NULL;
#endif

static zb_bool_t g_osif_initialized = ZB_FALSE;

void zb_osif_init (void)
{
    if (g_osif_initialized)
    {
        return;
    }

    g_osif_initialized = ZB_TRUE;

    zb_osif_timer_init();

    ZB_SET_TRAF_DUMP_ON();
#ifdef ZB_USE_SLEEP
    g_zb_event_group_handle = xEventGroupCreate();
#endif
    zb_osif_crypto_init();

    /* ZBOSS stack initialization procedure assumes access
     * to some radio functionality before the MAC initialization.
     * So we have to initialize the FTDF API control block here.
     */
    zb_osif_radio_api_init();
}

zb_uint32_t zb_random_seed (void)
{
    return zb_osif_random_hw();
}

void zb_reset (zb_uint8_t param)
{
    zb_app_reset(param);
}

__STATIC_INLINE fsp_err_t fsp_assert_wrapper (void)
{
    /* Depending on the compile-time configuration, FSP_ASSERT may not "return error_code;" */
    FSP_ASSERT(0);

    /* return code explicitly */
    return FSP_ERR_ASSERTION;
}

ZB_NORETURN void zb_osif_abort (void)
{
    TRACE_MSG(TRACE_ERROR, ">> zb_osif_abort", (FMT__0));

#if defined ZB_TRACE_LEVEL || defined ZB_TRAFFIC_DUMP_ON

    /* Flush all remaining logs, including reason of abort. */
    zb_osif_trace_flush_until_empty();
#endif                                 /* ZB_TRACE_LEVEL || defined ZB_TRAFFIC_DUMP_ON */
    (void) fsp_assert_wrapper();
    while (1)
    {
    }
}

zb_bool_t zb_osif_is_inside_isr (void)
{
    return xPortIsInsideInterrupt();
}

ZB_NORETURN void zb_osif_abort_with_param (zb_uint8_t param)
{
    ZVUNUSED(param);
    ZB_ABORT();
}

void zb_osif_go_idle (void)
{
}

#ifdef ZB_MAC_TESTING_MODE
void osif_sleep_using_transc_timer (zb_time_t timeout)
{
    zb_time_t start = osif_transceiver_time_get();

    while ((osif_transceiver_time_get() - start) < timeout)
    {
    }
}
#endif

#ifdef ZB_USE_SLEEP
void zb_set_bits_within_group_from_isr (zb_uint32_t bitmask)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (NULL == g_zb_event_group_handle)
    {
        return;
    }

    xEventGroupSetBitsFromISR(g_zb_event_group_handle, bitmask, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

zb_uint32_t zb_osif_sleep (zb_uint32_t sleep_tmo)
{
    zb_uint32_t base_ms = zb_osif_timer_get();

    xEventGroupWaitBits(g_zb_event_group_handle,
                        TASK_WAKE_BIT | DATA_WAKE_BIT | ERROR_WAKE_BIT,
                        pdTRUE,
                        pdFALSE,
                        pdMS_TO_TICKS(sleep_tmo));

    return zb_osif_timer_get() - base_ms;
}

void zb_osif_wake_up (void)
{
}

#endif

void zb_osif_global_lock (void)
{
    taskENTER_CRITICAL();
}

void zb_osif_global_unlock (void)
{
    taskEXIT_CRITICAL();
}

zb_uint8_t zb_get_reset_source (void)
{
    return ZB_RESET_SRC_SW_RESET;
}

ZB_WEAK_PRE void ZB_WEAK zb_app_reset(zb_uint8_t param)
{
    ZVUNUSED(param);
    NVIC_SystemReset();
}